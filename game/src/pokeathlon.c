#include "global.h"
#include "bg.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_effect.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "malloc.h"
#include "menu.h"
#include "money.h"
#include "minigame_countdown.h"
#include "overworld.h"
#include "palette.h"
#include "pokeathlon.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "random.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "window.h"
#include "constants/event_objects.h"
#include "constants/pokemon.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

/*
    Two Pokéathlon races after HeartGold/SoulSilver, for the player and two rival teams. Each one
    has a lane at random that scrolls with its own runner, so the three are always in sight. The
    markers on the bar and the place next to each lane tell who is ahead. Each runner has its
    color, on its marker and its shadow.

    Hurdle Dash: one Pokémon per player, A to jump. A jump right before the hurdle gives a boost
    that stacks up to four times and is lost on a crash. Some hurdles are double: one jump has to
    clear both.

    Relay Run: three Pokémon per team, up and down to dodge rocks and mud, A to jump over the mud,
    B to change runner. Running tires, jumping more so, and resting recovers. A change
    on a blue strip gives a boost, and one anywhere else costs a moment.

    Everyone follows the same rules: rivals only decide how well they jump, dodge and change.

    From the stands, the player bets on one of the three and watches: then all of them are rivals,
    and the focus, which is otherwise the player, is whoever the bet is on.
*/

#define RUNNERS       3
#define PLAYER        0
#define TEAM_SIZE     3
#define FP            256 // speeds and positions are Q24.8 pixels

#define MAX_FRAMES    (90 * 60) // whoever is still running stops counting here
#define FINISH_RUN    200 // pixels past the finish line after which a runner is out of sight
#define SKIP_DELAY    20  // frames after finishing before A skips the wait for the rivals

// Hurdle Dash
#define HURDLES_GOAL  6200
#define MAX_JUMPS     25 // single or double hurdles
#define FIRST_HURDLE  300
#define LAST_STRETCH  120 // from the last hurdle, at least
#define DOUBLE_GAP    22  // between the two of a double hurdle

#define MAX_BOOST     4
#define BOOST_STEP    82  // 0.32 px per frame
#define PERFECT_AGE   11  // frames in the air at the hurdle that still count as a perfect jump
#define LANDING       3   // frames before touching the ground that are too low to clear it
#define STUN_FRAMES   36

// Relay Run
#define RELAY_GOAL    7600
#define MAX_OBSTACLES 52
#define FIRST_OBSTACLE 320
#define MUD_DEPTH     3   // pixels that they sink in it
#define MUD_LENGTH    28
#define STRIP_GAP     800 // a strip every so often, but not right before the finish line
#define STRIP_LENGTH  48
#define STRIP_MARGIN  6   // still a good change this far off the strip
#define STRIPS        (RELAY_GOAL / STRIP_GAP - 1)

#define MAX_ENERGY    10000
#define TIRED_ENERGY  2800
#define REST_ENERGY   9   // recovered per frame
#define ENERGY_LEVELS 12
#define RELAY_BOOST   140
#define BOOST_FRAMES  90
#define CONDITION_PER_STAR 60 // of the 255 a condition can reach
#define CONDITION_STARS 3 // over the original base that any Pokémon of the player can reach, even past the original limit
#define HANDOVER      48  // frames at half speed after a change off the strip
#define RELAY_DELAY   16  // frames between two changes
#define RELAY_BUFFER  12  // frames that a button waits for its turn if it comes too early
#define RELAY_JUMP    26  // frames in the air
#define JUMP_ENERGY   400
#define ROW_FRAMES    4   // to move to the other row
#define ROW_HEIGHT    16

#define LANE_TOP      46
#define LANE_HEIGHT   38
#define RUNNER_X      72  // screen x of the runner's centre
#define HIT_X         10  // the hurdle is crossed this far ahead of the centre
#define JUMP_HEIGHT   22
#define TEAM_X        160 // centre of the first icon of the team

#define MIN_ODDS      11  // in tenths, what a winning bet pays per ¥
#define MAX_ODDS      99

#define BAR_LEFT      62
#define BAR_WIDTH     168

enum { TAG_HURDLE = 0x5400, TAG_BUTTON, TAG_POINTER, TAG_PLACE, TAG_MARKER, TAG_WIND, TAG_SHADOW, TAG_SPARK, TAG_FINISH, TAG_OBSTACLE, TAG_STRIP, TAG_ENERGY, TAG_COUNTDOWN, TAG_OBJECTS, TAG_OBSTACLE_PAL };
enum { WIN_CLOCK, WIN_PANEL, WIN_SKIP, WIN_TEAM, WIN_COUNT };
enum { OBSTACLE_NONE, OBSTACLE_ROCK, OBSTACLE_MUD };
enum { PERFORMANCE_SPEED, PERFORMANCE_POWER, PERFORMANCE_SKILL, PERFORMANCE_STAMINA, PERFORMANCE_JUMP, PERFORMANCE_COUNT };
enum { STATE_FADE_IN, STATE_CHOOSE, STATE_READY, STATE_COUNTDOWN, STATE_RACE, STATE_WAIT_RIVALS, STATE_RESULTS, STATE_FADE_OUT };

struct Runner
{
    s32 pos;
    s16 speed;
    u16 finishFrame; // 0 while running
    u8 stats[PERFORMANCE_COUNT]; // stars, 0 to 5
    u8 boost;
    u8 airTotal;     // 0 on the ground
    u8 airAge;
    u8 stun;
    u8 jump;         // next single or double hurdle, or next obstacle
    bool8 second;    // the first of the double one is behind, or the obstacle has begun
    u8 crashes;
    u8 perfects;     // jumps or changes
    u8 lane;
    u8 aiLead;       // rivals: frames before the hurdle at which they jump, 0 = already jumped
    enum Species species;
};

struct Team
{
    enum Species species[TEAM_SIZE];
    u8 stats[TEAM_SIZE][PERFORMANCE_COUNT];
    u16 energy[TEAM_SIZE];
    s32 leftAt;      // where the last one to be relieved stays
    u8 leftSprite;
    u8 active;
    u8 row;          // 0 is the far one
    u8 rowTimer;     // frames left to get there
    u8 boostTimer;
    u8 handover;
    u8 delay;        // until the next change
    u8 strip;        // next strip
    u8 aiRow;        // rivals: the row they will take...
    u8 aiLead;       // ...this far from the obstacle, in pixels
    u8 aiJump;       // pixels before the mud at which they jump, 0 if they do not
    u8 aiRelay;      // and pixels into the strip at which they change
};

struct Race
{
    struct Runner runners[RUNNERS];
    u16 hurdleX[MAX_JUMPS];  // the same for every lane
    u32 doubles;             // one bit per jump
    u32 knocked[RUNNERS][2]; // by lane, for the first and second hurdle of each jump
    u16 obstacleX[MAX_OBSTACLES];
    u8 obstacles[MAX_OBSTACLES][2]; // by row
    u8 broken[MAX_OBSTACLES];       // one bit per lane
    struct Team teams[RUNNERS];
    u16 goal;
    u8 event;
    u8 jumps;                // or obstacles
    u8 picks;                // how many of the player's team are chosen
    u8 slots[TEAM_SIZE];
    u16 frame;
    u8 state;
    u8 level;
    u8 result;
    u8 partySlot;
    bool8 watching;          // nobody is the player's
    bool8 skipping;
    u8 focus;                // PLAYER, or whoever the bet is on
    bool8 staking;           // who the bet is on is chosen, and now how much
    u8 stake;                // index of sStakes
    u8 odds[RUNNERS];        // in tenths
    u8 order[RUNNERS];
    u8 buttonTimer;
    u8 relayBuffer;
    u8 jumpBuffer;
    u8 monSprites[RUNNERS];
    u8 shadowSprites[RUNNERS];
    u8 windSprites[RUNNERS];
    u8 sparkSprites[RUNNERS];
    u8 hurdleSprites[RUNNERS][2][2]; // two jumps fit on screen at once, with two hurdles each
    u8 placeSprites[RUNNERS];
    u8 finishSprites[RUNNERS];
    u8 obstacleSprites[RUNNERS][3][2]; // three obstacles fit on screen at once
    u8 stripSprites[RUNNERS];
    u8 iconSprites[TEAM_SIZE];
    u8 energySprites[TEAM_SIZE + 1];   // the last one goes in the player's lane
    u8 markerSprites[RUNNERS];
    u8 buttonSprite;
    u8 pointerSprite;
    u8 ALIGNED(4) bg0Tilemap[BG_SCREEN_SIZE];
    u8 ALIGNED(4) bg1Tilemap[BG_SCREEN_SIZE];
};
STATIC_ASSERT(MAX_JUMPS <= 32, JumpsMustFitTheMasks);

static EWRAM_DATA struct Race *sRace = NULL;

static void CB2_InitPokeathlon(void);
static void CB2_Pokeathlon(void);
static void Task_Pokeathlon(u8 taskId);

static const u32 sTrack_Gfx[] = INCGFX_U32("graphics/pokeathlon/track.png", ".4bpp.smol");
static const u16 sTrack_Pal[] = INCGFX_U16("graphics/pokeathlon/track.png", ".gbapal");
static const u16 sTrack_Tilemap[] = INCBIN_U16("graphics/pokeathlon/track.bin");
static const u32 sRelayTrack_Gfx[] = INCGFX_U32("graphics/pokeathlon/relay_track.png", ".4bpp.smol");
static const u16 sRelayTrack_Pal[] = INCGFX_U16("graphics/pokeathlon/relay_track.png", ".gbapal");
static const u16 sRelayTrack_Tilemap[] = INCBIN_U16("graphics/pokeathlon/relay_track.bin");
static const u32 sHurdle_Gfx[] = INCGFX_U32("graphics/pokeathlon/hurdle.png", ".4bpp.smol");
static const u32 sButton_Gfx[] = INCGFX_U32("graphics/pokeathlon/button.png", ".4bpp.smol");
static const u32 sPointer_Gfx[] = INCGFX_U32("graphics/pokeathlon/pointer.png", ".4bpp.smol");
static const u32 sPlaces_Gfx[] = INCGFX_U32("graphics/pokeathlon/places.png", ".4bpp.smol");
static const u32 sMarkers_Gfx[] = INCGFX_U32("graphics/pokeathlon/markers.png", ".4bpp.smol");
static const u32 sWind_Gfx[] = INCGFX_U32("graphics/pokeathlon/wind.png", ".4bpp.smol");
static const u32 sShadow_Gfx[] = INCGFX_U32("graphics/pokeathlon/shadow.png", ".4bpp.smol");
static const u32 sSpark_Gfx[] = INCGFX_U32("graphics/pokeathlon/spark.png", ".4bpp.smol");
static const u32 sFinish_Gfx[] = INCGFX_U32("graphics/pokeathlon/finish.png", ".4bpp.smol");
static const u32 sObstacles_Gfx[] = INCGFX_U32("graphics/pokeathlon/obstacles.png", ".4bpp.smol");
static const u16 sObstacles_Pal[] = INCGFX_U16("graphics/pokeathlon/obstacles.png", ".gbapal");
static const u32 sStrip_Gfx[] = INCGFX_U32("graphics/pokeathlon/strip.png", ".4bpp.smol");
static const u32 sEnergy_Gfx[] = INCGFX_U32("graphics/pokeathlon/energy.png", ".4bpp.smol");
static const u16 sObjects_Pal[] = INCGFX_U16("graphics/pokeathlon/hurdle.png", ".gbapal");

static const u16 sText_Pal[16] = {RGB(6, 7, 11), RGB(6, 7, 11), RGB(31, 31, 31), RGB(2, 2, 5), RGB(31, 26, 9), RGB(12, 15, 20), RGB(12, 28, 14), RGB(31, 11, 11), RGB(13, 19, 31), RGB(13, 26, 13)};
static const u8 sColor_White[] = {1, 2, 3};
static const u8 sColor_Yellow[] = {1, 4, 3};
static const u8 sColor_OnTrack[] = {0, 2, 3};

static const u8 sText_Speed[] = _("Speed");
static const u8 sText_Jump[] = _("Jump");
static const u8 sText_Skill[] = _("Skill");
static const u8 sText_Stamina[] = _("Stamina");
static const u8 sText_Power[] = _("Power");
static const u8 *const sText_Stats[PERFORMANCE_COUNT] =
{
    [PERFORMANCE_SPEED] = sText_Speed,
    [PERFORMANCE_POWER] = sText_Power,
    [PERFORMANCE_SKILL] = sText_Skill,
    [PERFORMANCE_STAMINA] = sText_Stamina,
    [PERFORMANCE_JUMP] = sText_Jump,
};
static const u8 sText_Choose[] = _("Who will run?");
static const u8 sText_ChooseTeam[] = _("Choose runner no. {STR_VAR_1}");
static const u8 sText_Ready[] = _("Your team is ready!");
static const u8 sText_Start[] = _("Start the race!");
static const u8 sText_Undo[] = _("Choose again");
static const u8 sText_Dodge[] = _("{UP_ARROW}{DOWN_ARROW}: dodge");
static const u8 sText_JumpOver[] = _("A: jump");
static const u8 sText_Change[] = _("B: change runner");
static const u8 sText_ButtonA[] = _("{A_BUTTON}");
static const u8 sText_ButtonB[] = _("{B_BUTTON}");
static const u8 sText_Results[] = _("Results");
static const u8 sText_Friendship[] = _("Friendship +{STR_VAR_1}");
static const u8 sText_Crashes[] = _("Hurdles hit: {STR_VAR_1}");
static const u8 sText_Perfects[] = _("Perfect jumps: {STR_VAR_1}");
static const u8 sText_RocksHit[] = _("Rocks hit: {STR_VAR_1}");
static const u8 sText_GoodRelays[] = _("Perfect changes: {STR_VAR_1}");
static const u8 sText_Skip[] = _("Skip");
static const u8 sText_TeamYou[] = _("Your team");
static const u8 sText_TeamBlue[] = _("Blue team");
static const u8 sText_TeamGreen[] = _("Green team");
static const u8 *const sText_Teams[RUNNERS] = {sText_TeamYou, sText_TeamBlue, sText_TeamGreen};
static const u8 sText_TeamRed[] = _("Red team");
static const u8 sText_ChooseBet[] = _("Who will win?");
static const u8 sText_Odds[] = _("x{STR_VAR_1}.{STR_VAR_2}");
static const u8 sText_Stake[] = _("Bet: ¥{STR_VAR_1}");
static const u8 sText_ChooseStake[] = _("How much will you bet?");
static const u8 sText_IfWins[] = _("If it wins: ¥{STR_VAR_1}");
static const u8 sText_ChooseKeys[] = _("A: choose  B: exit");
static const u8 sText_StakeKeys[] = _("A: start  B: back");
static const u8 sText_LeftArrow[] = _("{LEFT_ARROW}");
static const u8 sText_RightArrow[] = _("{RIGHT_ARROW}");
static const u8 sText_JustWatch[] = _("Just watch");
static const u8 sText_Money[] = _("Money: ¥{STR_VAR_1}");
static const u8 sText_BetWon[] = _("You win ¥{STR_VAR_1}!");
static const u8 sText_BetLost[] = _("You lose ¥{STR_VAR_1}.");
static const u8 sText_Seconds[] = _("{STR_VAR_1}.{STR_VAR_2}");
static const u8 sText_Place[] = _("{STR_VAR_1}.");

// A level sets the track and the rivals: how many jumps there are and how many of them are double,
// and how often a rival jumps perfectly or too early, out of 100. The rest are plain jumps.
static const struct
{
    u8 jumps;
    u8 doubles;
    u8 perfect;
    u8 early;
    enum Species species[8];
} sLevels[] =
{
    {15, 0, 45, 12, {SPECIES_SLOWPOKE, SPECIES_WOOPER, SPECIES_ODDISH, SPECIES_MARILL, SPECIES_SWINUB, SPECIES_SNUBBULL, SPECIES_TEDDIURSA, SPECIES_MAREEP}},
    {20, 5, 68, 8, {SPECIES_GROWLITHE, SPECIES_PONYTA, SPECIES_EEVEE, SPECIES_DODUO, SPECIES_ELECTRIKE, SPECIES_VULPIX, SPECIES_HOUNDOUR, SPECIES_PHANPY}},
    {25, 11, 83, 5, {SPECIES_ARCANINE, SPECIES_RAPIDASH, SPECIES_JOLTEON, SPECIES_DODRIO, SPECIES_MANECTRIC, SPECIES_HOUNDOOM, SPECIES_TAUROS, SPECIES_LINOONE}},
};

// The same for the relay. Percentages: mud instead of a rock, mud in the other row too, and
// rivals that dodge, that jump over the mud they are left with and that change on the strip.
static const struct
{
    u8 gap;
    u8 mud;
    u8 pairs;
    u8 dodge;
    u8 jump;
    u8 relay;
} sRelayLevels[] =
{
    {230, 45, 12, 60, 35, 25},
    {185, 30, 25, 75, 60, 48},
    {155, 20, 45, 84, 78, 66},
};

static const u16 sStakes[] = {0, 500, 1000, 2000, 5000, 10000};

// How much each star counts towards winning, from thousands of simulated races of rivals. The
// chances of two of them are e to 1 for every 32 points between them.
static const u8 sOddsPoints[][ARRAY_COUNT(sLevels)][PERFORMANCE_COUNT] =
{
    [POKEATHLON_HURDLE_DASH] =
    {
        {[PERFORMANCE_SPEED] = 13, [PERFORMANCE_JUMP] = 1, [PERFORMANCE_SKILL] = 3},
        {[PERFORMANCE_SPEED] = 15, [PERFORMANCE_JUMP] = 1, [PERFORMANCE_SKILL] = 2},
        {[PERFORMANCE_SPEED] = 18, [PERFORMANCE_JUMP] = 1, [PERFORMANCE_SKILL] = 4},
    },
    [POKEATHLON_RELAY_RUN] =
    {
        {[PERFORMANCE_SPEED] = 8, [PERFORMANCE_STAMINA] = 8, [PERFORMANCE_POWER] = 2},
        {[PERFORMANCE_SPEED] = 7, [PERFORMANCE_STAMINA] = 8},
        {[PERFORMANCE_SPEED] = 10, [PERFORMANCE_STAMINA] = 6, [PERFORMANCE_POWER] = 1},
    },
};

#include "data/pokeathlon_performance.h"

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 2, .mapBaseIndex = 31, .priority = 0},
    {.bg = 1, .charBaseIndex = 0, .mapBaseIndex = 30, .priority = 3},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_CLOCK] = {.bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 7, .height = 2, .paletteNum = 15, .baseBlock = 1},
    [WIN_PANEL] = {.bg = 0, .tilemapLeft = 11, .tilemapTop = 6, .width = 19, .height = 14, .paletteNum = 15, .baseBlock = 15},
    [WIN_SKIP] = {.bg = 0, .tilemapLeft = 3, .tilemapTop = 7, .width = 8, .height = 2, .paletteNum = 15, .baseBlock = 281},
    [WIN_TEAM] = {.bg = 0, .tilemapLeft = 18, .tilemapTop = 2, .width = 12, .height = 4, .paletteNum = 15, .baseBlock = 297},
    DUMMY_WIN_TEMPLATE,
};

static const struct CompressedSpriteSheet sSpriteSheets[] =
{
    {sButton_Gfx, 2 * 0x80, TAG_BUTTON},
    {sPointer_Gfx, RUNNERS * 0x20, TAG_POINTER},
    {sPlaces_Gfx, 3 * 0x80, TAG_PLACE},
    {sMarkers_Gfx, 2 * RUNNERS * 0x20, TAG_MARKER},
    {sWind_Gfx, 4 * 0x200, TAG_WIND},
    {sShadow_Gfx, RUNNERS * 0x80, TAG_SHADOW},
    {sSpark_Gfx, 3 * 0x80, TAG_SPARK},
    {sFinish_Gfx, 0x100, TAG_FINISH},
};
static const struct CompressedSpriteSheet sHurdleSheets[] =
{
    {sHurdle_Gfx, 3 * 0x200, TAG_HURDLE},
};
static const struct CompressedSpriteSheet sRelaySheets[] =
{
    {sObstacles_Gfx, 3 * 0x200, TAG_OBSTACLE},
    {sStrip_Gfx, 0x400, TAG_STRIP},
    {sEnergy_Gfx, (ENERGY_LEVELS + 1) * 0x80, TAG_ENERGY},
};
static const struct SpritePalette sSpritePalette = {sObjects_Pal, TAG_OBJECTS};
static const struct SpritePalette sObstaclePalette = {sObstacles_Pal, TAG_OBSTACLE_PAL};

static const struct OamData sOam_32x32 = {.shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 2};
static const struct OamData sOam_64x32 = {.shape = SPRITE_SHAPE(64x32), .size = SPRITE_SIZE(64x32), .priority = 2};
static const struct OamData sOam_16x16 = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 2};
static const struct OamData sOam_16x32 = {.shape = SPRITE_SHAPE(16x32), .size = SPRITE_SIZE(16x32), .priority = 2};
static const struct OamData sOam_32x8 = {.shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .priority = 2};
static const struct OamData sOam_Energy = {.shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .priority = 0};
static const struct OamData sOam_8x8 = {.shape = SPRITE_SHAPE(8x8), .size = SPRITE_SIZE(8x8), .priority = 1};

#define FRAME_ANIM(name, tile) static const union AnimCmd name[] = {ANIMCMD_FRAME(tile, 1), ANIMCMD_END}
FRAME_ANIM(sAnim_Tile0, 0);
FRAME_ANIM(sAnim_Tile1, 1);
FRAME_ANIM(sAnim_Tile2, 2);
FRAME_ANIM(sAnim_Tile3, 3);
FRAME_ANIM(sAnim_Tile4, 4);
FRAME_ANIM(sAnim_Tile5, 5);
FRAME_ANIM(sAnim_Tile8, 8);
FRAME_ANIM(sAnim_Tile12, 12);
FRAME_ANIM(sAnim_Tile16, 16);
FRAME_ANIM(sAnim_Tile20, 20);
FRAME_ANIM(sAnim_Tile24, 24);
FRAME_ANIM(sAnim_Tile28, 28);
FRAME_ANIM(sAnim_Tile32, 32);
FRAME_ANIM(sAnim_Tile36, 36);
FRAME_ANIM(sAnim_Tile40, 40);
FRAME_ANIM(sAnim_Tile44, 44);
FRAME_ANIM(sAnim_Tile48, 48);
static const union AnimCmd sAnim_KnockDown[] = {ANIMCMD_FRAME(16, 5), ANIMCMD_FRAME(32, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Spark[] = {ANIMCMD_FRAME(0, 4), ANIMCMD_FRAME(4, 5), ANIMCMD_FRAME(8, 5), ANIMCMD_END};
static const union AnimCmd *const sAnims_Single[] = {sAnim_Tile0};
static const union AnimCmd *const sAnims_Hurdle[] = {sAnim_Tile0, sAnim_KnockDown};
static const union AnimCmd *const sAnims_Button[] = {sAnim_Tile0, sAnim_Tile4};
static const union AnimCmd *const sAnims_Place[] = {sAnim_Tile0, sAnim_Tile4, sAnim_Tile8};
static const union AnimCmd *const sAnims_Pointer[RUNNERS] = {sAnim_Tile0, sAnim_Tile1, sAnim_Tile2};
static const union AnimCmd *const sAnims_Shadow[RUNNERS] = {sAnim_Tile0, sAnim_Tile4, sAnim_Tile8}; // by runner
static const union AnimCmd *const sAnims_Marker[2 * RUNNERS] = // by runner, and then by runner with the focus
{
    sAnim_Tile0, sAnim_Tile1, sAnim_Tile2, sAnim_Tile3, sAnim_Tile4, sAnim_Tile5,
};
static const union AnimCmd *const sAnims_Wind[] = {sAnim_Tile0, sAnim_Tile16, sAnim_Tile32, sAnim_Tile48};
static const union AnimCmd *const sAnims_Spark[] = {sAnim_Spark};
static const union AnimCmd *const sAnims_Obstacle[] = {sAnim_Tile0, sAnim_Tile16, sAnim_Tile32}; // rock, broken rock, mud
static const union AnimCmd *const sAnims_Energy[ENERGY_LEVELS + 1] =
{
    sAnim_Tile0, sAnim_Tile4, sAnim_Tile8, sAnim_Tile12, sAnim_Tile16, sAnim_Tile20, sAnim_Tile24,
    sAnim_Tile28, sAnim_Tile32, sAnim_Tile36, sAnim_Tile40, sAnim_Tile44, sAnim_Tile48,
};

#define OBJECT_TEMPLATE(name, tag, oamData, animTable) OBJECT_TEMPLATE_PAL(name, tag, TAG_OBJECTS, oamData, animTable)
#define OBJECT_TEMPLATE_PAL(name, tag, palette, oamData, animTable) \
    static const struct SpriteTemplate name = {.tileTag = tag, .paletteTag = palette, .oam = &oamData, \
        .anims = animTable, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy}
OBJECT_TEMPLATE(sHurdleTemplate, TAG_HURDLE, sOam_32x32, sAnims_Hurdle);
OBJECT_TEMPLATE(sButtonTemplate, TAG_BUTTON, sOam_16x16, sAnims_Button);
OBJECT_TEMPLATE(sPointerTemplate, TAG_POINTER, sOam_8x8, sAnims_Pointer);
OBJECT_TEMPLATE(sPlaceTemplate, TAG_PLACE, sOam_16x16, sAnims_Place);
OBJECT_TEMPLATE(sMarkerTemplate, TAG_MARKER, sOam_8x8, sAnims_Marker);
OBJECT_TEMPLATE(sWindTemplate, TAG_WIND, sOam_32x32, sAnims_Wind);
OBJECT_TEMPLATE(sShadowTemplate, TAG_SHADOW, sOam_32x8, sAnims_Shadow);
OBJECT_TEMPLATE(sSparkTemplate, TAG_SPARK, sOam_16x16, sAnims_Spark);
OBJECT_TEMPLATE(sFinishTemplate, TAG_FINISH, sOam_16x32, sAnims_Single);
OBJECT_TEMPLATE_PAL(sObstacleTemplate, TAG_OBSTACLE, TAG_OBSTACLE_PAL, sOam_32x32, sAnims_Obstacle);
OBJECT_TEMPLATE(sStripTemplate, TAG_STRIP, sOam_64x32, sAnims_Single);
OBJECT_TEMPLATE(sEnergyTemplate, TAG_ENERGY, sOam_Energy, sAnims_Energy);

// Entry

static bool32 IsRival(u32 i)
{
    return i != PLAYER || sRace->watching;
}

static bool32 CanRun(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES) && !GetMonData(mon, MON_DATA_IS_EGG);
}

void Pokeathlon_ScrStart(struct ScriptContext *ctx)
{
    CleanupOverworldWindowsAndTilemaps();
    SetMainCallback2(CB2_InitPokeathlon);
}

void Pokeathlon_ScrCountRunners(struct ScriptContext *ctx)
{
    gSpecialVar_Result = 0;
    for (u32 i = 0; i < PARTY_SIZE; i++)
        gSpecialVar_Result += CanRun(&gParties[B_TRAINER_PLAYER][i]);
}

// Picks who runs on the track by the stands and who cheers there, all different.
void Pokeathlon_ScrPickStandsMons(struct ScriptContext *ctx)
{
    u32 count = ARRAY_COUNT(sLevels) * ARRAY_COUNT(sLevels[0].species);
    u32 pick = Random() % count, stride = 1 + 4 * (Random() % 2) + 6 * (Random() % 4); // no factor in common with 24

    for (u32 i = 0; i < 4; i++)
    {
        VarSet(VAR_OBJ_GFX_ID_0 + i, sLevels[pick / ARRAY_COUNT(sLevels[0].species)].species[pick % ARRAY_COUNT(sLevels[0].species)] | OBJ_EVENT_MON);
        pick = (pick + stride) % count;
    }
}

// Out: VAR_RESULT = species of the one that cheers, also in STR_VAR_1.
void Pokeathlon_ScrBufferCheeringMon(struct ScriptContext *ctx)
{
    gSpecialVar_Result = VarGet(VAR_OBJ_GFX_ID_3) & OBJ_EVENT_MON_SPECIES_MASK;
    StringCopy(gStringVar1, GetSpeciesName(gSpecialVar_Result));
}

// Rules

static void ShowRelay(u32 i);

static u32 GetOriginalStars(enum Species species, u32 stat)
{
    return sPerformance[species][stat] & 0xF;
}

// Every species starts with one star less than originally, and its conditions can win it back.
static u32 GetBaseStars(enum Species species, u32 stat)
{
    u32 stars = GetOriginalStars(species, stat);

    return stars != 0 ? stars - 1 : 0;
}

static u32 GetMostStars(enum Species species, u32 stat)
{
    return sPerformance[species][stat] >> 4;
}

// The original limits leave most species with one star to gain or none, so the player gets more.
static u32 GetPlayerMostStars(enum Species species, u32 stat)
{
    return min(5, max(GetMostStars(species, stat), GetOriginalStars(species, stat) + CONDITION_STARS));
}

// Whose data to use: forms without their own go by the species.
static enum Species GetPerformanceSpecies(enum Species species)
{
    if (species < ARRAY_COUNT(sPerformance) && sPerformance[species][0])
        return species;
    species = GET_BASE_SPECIES_ID(species);
    return species < ARRAY_COUNT(sPerformance) && sPerformance[species][0] ? species : SPECIES_NONE;
}

// The conditions of a Pokémon of the player add stars to the base of its species. The rivals
// have none on the first level, half of what they originally could on the second and all of it on
// the last.
static void GetStats(u8 *stats, enum Species species, struct Pokemon *mon)
{
    static const u8 sConditions[PERFORMANCE_COUNT] =
    {
        [PERFORMANCE_SPEED] = MON_DATA_CUTE,
        [PERFORMANCE_POWER] = MON_DATA_COOL,
        [PERFORMANCE_SKILL] = MON_DATA_SMART,
        [PERFORMANCE_STAMINA] = MON_DATA_TOUGH,
        [PERFORMANCE_JUMP] = MON_DATA_BEAUTY,
    };

    species = GetPerformanceSpecies(species);
    for (u32 i = 0; i < PERFORMANCE_COUNT; i++)
    {
        u32 base = GetBaseStars(species, i), most = GetMostStars(species, i);

        if (mon != NULL)
            stats[i] = min(GetPlayerMostStars(species, i), base + GetMonData(mon, sConditions[i]) / CONDITION_PER_STAR);
        else
            stats[i] = base + (most - base) * sRace->level / (ARRAY_COUNT(sLevels) - 1);
    }
}

// The one of the team whose turn it is.
static void SendOutRunner(u32 i)
{
    struct Runner *runner = &sRace->runners[i];
    const struct Team *team = &sRace->teams[i];

    runner->species = team->species[team->active];
    memcpy(runner->stats, team->stats[team->active], sizeof(runner->stats));
}

static s32 GetHurdleSpeed(const struct Runner *runner)
{
    if (runner->stun)
        return FP * 3 / 4;
    return FP * 182 / 100 + runner->stats[PERFORMANCE_SPEED] * 22 + runner->boost * BOOST_STEP;
}

static bool32 TryJump(struct Runner *runner)
{
    if (runner->airTotal || runner->stun || runner->finishFrame)
        return FALSE;
    runner->airTotal = 26 + runner->stats[PERFORMANCE_JUMP] * 2;
    runner->airAge = 0;
    return TRUE;
}

static bool32 IsDouble(u32 jump)
{
    return (sRace->doubles >> jump) & 1;
}

static void PlanRivalJump(struct Runner *runner)
{
    u32 roll = Random() % 100;

    if (roll < sLevels[sRace->level].perfect)
        runner->aiLead = 5 + Random() % 5;
    else if (roll >= 100u - sLevels[sRace->level].early)
        runner->aiLead = 29 + runner->stats[PERFORMANCE_JUMP] * 2 + Random() % 6; // lands right in front of it
    else if (IsDouble(runner->jump))
        runner->aiLead = 11 + Random() % 5; // slow runners do not reach over the second one
    else
        runner->aiLead = 14 + Random() % 8;
}

// Whether the runner is high enough as it crosses a hurdle.
static bool32 ClearsHurdle(const struct Runner *runner)
{
    return runner->airTotal && runner->airTotal - runner->airAge > LANDING;
}

static void Crash(struct Runner *runner)
{
    runner->airTotal = 0;
    runner->boost = 0;
    runner->stun = STUN_FRAMES;
    runner->speed = FP / 2;
    runner->crashes++;
}

static void Accelerate(struct Runner *runner, s32 target, s32 accel)
{
    if (runner->speed < target)
        runner->speed = min(target, runner->speed + accel);
    else
        runner->speed = target;
    runner->pos += runner->speed;
}

static bool32 CheckFinish(struct Runner *runner)
{
    if (runner->pos < sRace->goal * FP && sRace->frame < MAX_FRAMES)
        return FALSE;
    runner->finishFrame = sRace->frame;
    return TRUE;
}

enum { STEP_NOTHING, STEP_PERFECT, STEP_CLEAR, STEP_CRASH, STEP_FINISH };

static u32 StepHurdler(struct Runner *runner)
{
    u32 result = STEP_NOTHING;

    Accelerate(runner, GetHurdleSpeed(runner), 4 + runner->stats[PERFORMANCE_SKILL] * 2);
    if (runner->jump < sRace->jumps
     && runner->pos >= (sRace->hurdleX[runner->jump] + (runner->second ? DOUBLE_GAP : 0)) * FP)
    {
        u32 bit = 1u << runner->jump;
        bool32 isDouble = IsDouble(runner->jump);

        if (!ClearsHurdle(runner))
        {
            Crash(runner);
            result = STEP_CRASH;
            sRace->knocked[runner->lane][runner->second] |= bit;
            // Hitting the first one takes both down, so that it does not count twice.
            if (isDouble)
                sRace->knocked[runner->lane][1] |= bit;
        }
        else if (!runner->second && runner->airAge <= PERFECT_AGE)
        {
            runner->boost = min(MAX_BOOST, runner->boost + 1);
            runner->perfects++;
            result = STEP_PERFECT;
        }
        else
        {
            result = STEP_CLEAR;
        }

        if (isDouble && !runner->second && result != STEP_CRASH)
        {
            runner->second = TRUE;
        }
        else
        {
            runner->second = FALSE;
            runner->jump++;
        }
    }

    if (runner->stun)
        runner->stun--;
    if (runner->airTotal && ++runner->airAge >= runner->airTotal)
        runner->airTotal = 0;
    return result;
}

static bool32 HasLeft(const struct Runner *runner)
{
    return runner->finishFrame && runner->pos / FP >= sRace->goal + FINISH_RUN;
}

// The row it is on. It counts as the new one from halfway there.
static u32 GetRow(const struct Team *team)
{
    return team->rowTimer > ROW_FRAMES / 2 ? team->row ^ 1 : team->row;
}

// It can turn back before getting there.
static bool32 MoveToRow(struct Team *team, u32 row)
{
    if (team->row == row)
        return FALSE;
    team->row = row;
    team->rowTimer = ROW_FRAMES - team->rowTimer;
    return TRUE;
}

static bool32 IsInMud(const struct Runner *runner, const struct Team *team)
{
    return runner->second && !runner->airTotal && sRace->obstacles[runner->jump][GetRow(team)] == OBSTACLE_MUD;
}

static s32 GetStrip(u32 strip)
{
    return (strip + 1) * STRIP_GAP;
}

static s32 GetRelaySpeed(const struct Runner *runner, const struct Team *team)
{
    s32 speed = FP * 262 / 100 + runner->stats[PERFORMANCE_SPEED] * 15;
    u32 energy = team->energy[team->active];

    if (runner->stun)
        return FP * 3 / 4;
    if (energy < TIRED_ENERGY)
        speed = energy ? speed * 5 / 6 : speed * 2 / 3;
    if (team->boostTimer)
        speed += RELAY_BOOST;
    if (team->handover)
        speed /= 2;
    if (IsInMud(runner, team))
        speed = speed * 9 / 20;
    return speed;
}

static bool32 CanRelay(u32 i)
{
    const struct Runner *runner = &sRace->runners[i];

    return !sRace->teams[i].delay && !runner->stun && !runner->airTotal && !runner->finishFrame;
}

// Only good for the mud: rocks are too tall. It takes more out of them than moving aside.
static bool32 TryRelayJump(u32 i)
{
    struct Runner *runner = &sRace->runners[i];
    struct Team *team = &sRace->teams[i];
    u16 *energy = &team->energy[team->active];

    if (runner->airTotal || runner->stun || runner->finishFrame || *energy == 0 || IsInMud(runner, team))
        return FALSE;
    runner->airTotal = RELAY_JUMP;
    runner->airAge = 0;
    *energy -= min(*energy, JUMP_ENERGY);
    return TRUE;
}

// Sends out the next one of the team. Returns whether it was on a strip.
static bool32 Relay(u32 i)
{
    struct Runner *runner = &sRace->runners[i];
    struct Team *team = &sRace->teams[i];
    s32 pos = runner->pos / FP;
    bool32 onStrip = FALSE;

    for (u32 strip = 0; strip < STRIPS; strip++)
        if (pos >= GetStrip(strip) - STRIP_MARGIN && pos <= GetStrip(strip) + STRIP_LENGTH + STRIP_MARGIN)
            onStrip = TRUE;
    team->active = (team->active + 1) % TEAM_SIZE;
    team->delay = RELAY_DELAY;
    SendOutRunner(i);
    if (onStrip)
    {
        team->boostTimer = BOOST_FRAMES;
        runner->perfects++;
    }
    else
    {
        team->boostTimer = 0;
        team->handover = HANDOVER;
    }
    ShowRelay(i);
    return onStrip;
}

static u32 StepRelayRunner(u32 i)
{
    struct Runner *runner = &sRace->runners[i];
    struct Team *team = &sRace->teams[i];
    u32 tiring = 24 - runner->stats[PERFORMANCE_STAMINA] * 3, result = STEP_NOTHING;

    Accelerate(runner, GetRelaySpeed(runner, team), 20);
    for (u32 member = 0; member < TEAM_SIZE; member++)
    {
        if (member != team->active)
            team->energy[member] = min(MAX_ENERGY, team->energy[member] + REST_ENERGY);
        else
            team->energy[member] -= min(team->energy[member], tiring);
    }

    if (runner->jump < sRace->jumps)
    {
        s32 past = runner->pos / FP - sRace->obstacleX[runner->jump];

        if (past >= 0 && !runner->second)
        {
            runner->second = TRUE;
            if (sRace->obstacles[runner->jump][GetRow(team)] == OBSTACLE_ROCK)
            {
                sRace->broken[runner->jump] |= 1 << runner->lane;
                team->boostTimer = 0;
                runner->airTotal = 0;
                team->energy[team->active] -= min(team->energy[team->active], 1700 - runner->stats[PERFORMANCE_POWER] * 200);
                runner->stun = 52 - runner->stats[PERFORMANCE_POWER] * 4;
                runner->speed = FP / 2;
                runner->crashes++;
                result = STEP_CRASH;
            }
        }
        if (past >= MUD_LENGTH)
        {
            runner->second = FALSE;
            runner->jump++;
        }
    }

    if (runner->stun)
        runner->stun--;
    if (runner->airTotal && ++runner->airAge >= runner->airTotal)
        runner->airTotal = 0;
    if (team->rowTimer)
        team->rowTimer--;
    if (team->boostTimer)
        team->boostTimer--;
    if (team->handover)
        team->handover--;
    if (team->delay)
        team->delay--;
    return result;
}

static void PlanRivalRow(u32 i)
{
    struct Team *team = &sRace->teams[i];
    const u8 *rows = sRace->obstacles[sRace->runners[i].jump];

    team->aiRow = team->row;
    team->aiLead = 40 + Random() % 60;
    team->aiJump = 0;
    if (rows[team->row] != OBSTACLE_NONE && Random() % 100 < sRelayLevels[sRace->level].dodge
     && (rows[team->row ^ 1] == OBSTACLE_NONE || rows[team->row] == OBSTACLE_ROCK))
        team->aiRow ^= 1;
    if (rows[team->aiRow] == OBSTACLE_MUD && Random() % 100 < sRelayLevels[sRace->level].jump)
        team->aiJump = 6 + Random() % 24;
}

static void PlanRivalRelay(struct Team *team)
{
    if (Random() % 100 < sRelayLevels[sRace->level].relay)
        team->aiRelay = Random() % STRIP_LENGTH;
    else
        team->aiRelay = STRIP_LENGTH + STRIP_MARGIN + 10 + Random() % 60;
}

static void ThinkRelayRival(u32 i)
{
    const struct Runner *runner = &sRace->runners[i];
    struct Team *team = &sRace->teams[i];
    s32 pos = runner->pos / FP;
    u32 energy = team->energy[team->active], next = team->energy[(team->active + 1) % TEAM_SIZE];

    if (runner->jump < sRace->jumps && !runner->second)
    {
        s32 left = sRace->obstacleX[runner->jump] - pos;

        if (left <= team->aiLead && !runner->airTotal)
            MoveToRow(team, team->aiRow);
        if (left <= team->aiJump && energy > TIRED_ENERGY && TryRelayJump(i))
            team->aiJump = 0;
    }
    if (team->strip < STRIPS && pos >= GetStrip(team->strip) + team->aiRelay)
    {
        if (next > energy && CanRelay(i))
            Relay(i);
        team->strip++;
        PlanRivalRelay(team);
    }
    else if (energy < MAX_ENERGY / 10 && next > MAX_ENERGY / 2 && CanRelay(i))
    {
        Relay(i);
    }
}

static u32 StepRunner(u32 i)
{
    struct Runner *runner = &sRace->runners[i];
    u32 result;

    if (runner->finishFrame)
    {
        runner->pos += runner->speed;
        runner->airTotal = 0;
        return STEP_NOTHING;
    }
    result = sRace->event == POKEATHLON_RELAY_RUN ? StepRelayRunner(i) : StepHurdler(runner);
    return CheckFinish(runner) ? STEP_FINISH : result;
}

static void ShowSpark(void)
{
    struct Sprite *spark = &gSprites[sRace->sparkSprites[sRace->focus]];

    spark->invisible = FALSE;
    StartSpriteAnim(spark, 0);
}

static void PlayStep(u32 result, bool32 justAtMaxBoost)
{
    if (sRace->skipping)
        return;
    switch (result)
    {
    case STEP_PERFECT:
        PlaySE(justAtMaxBoost ? SE_SUCCESS : SE_PIN);
        ShowSpark();
        break;
    case STEP_CRASH:
        PlaySE(SE_WALL_HIT);
        break;
    case STEP_FINISH:
        PlaySE(SE_DING_DONG);
        break;
    }
}

static void StepAndPlay(u32 i)
{
    const struct Runner *runner = &sRace->runners[i];
    u32 boost = runner->boost, result = StepRunner(i);

    if (i == sRace->focus)
        PlayStep(result, runner->boost == MAX_BOOST && boost < MAX_BOOST);
}

static void StepRivals(void)
{
    for (u32 i = 0; i < RUNNERS; i++)
    {
        struct Runner *runner = &sRace->runners[i];
        u32 jump = runner->jump;

        if (!IsRival(i))
            continue;

        if (sRace->event == POKEATHLON_RELAY_RUN)
        {
            if (!runner->finishFrame)
                ThinkRelayRival(i);
        }
        else if (runner->aiLead && jump < sRace->jumps
         && runner->pos + runner->speed * runner->aiLead >= sRace->hurdleX[jump] * FP
         && TryJump(runner))
        {
            runner->aiLead = 0;
        }
        StepAndPlay(i);
        if (runner->jump == jump)
            continue;
        if (sRace->event == POKEATHLON_HURDLE_DASH)
            PlanRivalJump(runner);
        else if (runner->jump < sRace->jumps)
            PlanRivalRow(i);
    }
}

static void PlaceHurdles(void)
{
    sRace->goal = HURDLES_GOAL;
    sRace->jumps = sLevels[sRace->level].jumps;
    u32 gap = (HURDLES_GOAL - LAST_STRETCH - FIRST_HURDLE) / sRace->jumps;
    for (u32 i = 0; i < sRace->jumps; i++)
        sRace->hurdleX[i] = FIRST_HURDLE + i * gap + Random() % (gap / 6);
    // The first two are always single, to get into the rhythm.
    for (u32 i = 0; i < sLevels[sRace->level].doubles;)
    {
        u32 jump = 2 + Random() % (sRace->jumps - 2);
        if (!IsDouble(jump))
        {
            sRace->doubles |= 1u << jump;
            i++;
        }
    }
}

static void PlaceObstacles(void)
{
    u32 gap = sRelayLevels[sRace->level].gap;
    u32 x = FIRST_OBSTACLE;

    sRace->goal = RELAY_GOAL;
    while (sRace->jumps < MAX_OBSTACLES)
    {
        // The strips stay clear, with some room before them.
        u32 strip = (x + 110) / STRIP_GAP * STRIP_GAP;
        if (strip != 0 && x < strip + STRIP_LENGTH + 70)
            x = strip + STRIP_LENGTH + 70;
        if (x > RELAY_GOAL - LAST_STRETCH)
            break;

        u8 *rows = sRace->obstacles[sRace->jumps];
        u32 row = Random() % 2;
        rows[row] = Random() % 100 < sRelayLevels[sRace->level].mud ? OBSTACLE_MUD : OBSTACLE_ROCK;
        if (Random() % 100 < sRelayLevels[sRace->level].pairs)
            rows[row ^ 1] = OBSTACLE_MUD;
        sRace->obstacleX[sRace->jumps++] = x;
        x += gap + Random() % (gap / 5);
    }
}

static void SetUpRunners(void)
{
    u32 lane = Random() % RUNNERS, step = 1 + Random() % 2;
    u32 species = Random() % ARRAY_COUNT(sLevels[0].species), stride = 1 + 2 * (Random() % 4);

    if (sRace->event == POKEATHLON_RELAY_RUN)
        PlaceObstacles();
    else
        PlaceHurdles();
    for (u32 i = 0; i < RUNNERS; i++)
    {
        struct Runner *runner = &sRace->runners[i];
        struct Team *team = &sRace->teams[i];

        runner->lane = (lane + i * step) % RUNNERS;
        team->leftSprite = SPRITE_NONE;
        team->row = Random() % 2;
        for (u32 member = 0; member < TEAM_SIZE; member++)
        {
            team->energy[member] = MAX_ENERGY;
            // An odd stride goes through the eight, so nobody runs twice, or just one with three teams.
            if (IsRival(i))
            {
                team->species[member] = sLevels[sRace->level].species[species];
                GetStats(team->stats[member], team->species[member], NULL);
            }
            species = (species + stride) % ARRAY_COUNT(sLevels[0].species);
        }
        if (!IsRival(i))
            continue;
        SendOutRunner(i);
        if (sRace->event == POKEATHLON_RELAY_RUN)
        {
            PlanRivalRow(i);
            PlanRivalRelay(team);
        }
        else
        {
            PlanRivalJump(runner);
        }
    }
}

static bool32 IsAhead(u32 a, u32 b)
{
    const struct Runner *first = &sRace->runners[a], *second = &sRace->runners[b];

    if (first->finishFrame != second->finishFrame)
        return second->finishFrame == 0 || (first->finishFrame != 0 && first->finishFrame < second->finishFrame);
    if (first->finishFrame == 0 && first->pos != second->pos)
        return first->pos > second->pos;
    return a < b;
}

static void RankRunners(void)
{
    for (u32 i = 0; i < RUNNERS; i++)
    {
        u32 place = 0;
        for (u32 other = 0; other < RUNNERS; other++)
            if (other != i && IsAhead(other, i))
                place++;
        sRace->order[place] = i;
        if (i == sRace->focus)
            sRace->result = place;
    }
}

// All the stars that count for the race, for the whole team in a relay.
static u32 SumStars(u32 i, u32 stat)
{
    const struct Team *team = &sRace->teams[i];
    u32 sum = 0;

    for (u32 member = 0; member < (sRace->event == POKEATHLON_RELAY_RUN ? TEAM_SIZE : 1); member++)
        sum += team->stats[member][stat];
    return sum;
}

// A bet pays a tenth less than it would take to break even in the long run.
static void SetOdds(void)
{
    u32 points[RUNNERS] = {0}, chances[RUNNERS], best = 0, total = 0;

    for (u32 i = 0; i < RUNNERS; i++)
    {
        for (u32 stat = 0; stat < PERFORMANCE_COUNT; stat++)
            points[i] += SumStars(i, stat) * sOddsPoints[sRace->event][sRace->level][stat];
        best = max(best, points[i]);
    }
    for (u32 i = 0; i < RUNNERS; i++)
    {
        chances[i] = 0x10000;
        for (u32 behind = best - points[i]; behind != 0; behind--)
            chances[i] = chances[i] * 31 / 32;
        total += chances[i];
    }
    for (u32 i = 0; i < RUNNERS; i++)
        sRace->odds[i] = min(MAX_ODDS, max(MIN_ODDS, 9 * total / max(1, chances[i])));
}

// Drawing

static void BufferSeconds(u8 *dest, u32 frames)
{
    u32 tenths = frames / 6;

    ConvertIntToDecimalStringN(gStringVar1, tenths / 10, STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, tenths % 10, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringExpandPlaceholders(dest, sText_Seconds);
}

static void Print(u32 window, u32 font, u32 x, u32 y, const u8 *color, const u8 *text)
{
    AddTextPrinterParameterized3(window, font, x, y, color, TEXT_SKIP_DRAW, text);
}

static void PrintRight(u32 window, u32 font, u32 right, u32 y, const u8 *color, const u8 *text)
{
    Print(window, font, right - GetStringWidth(font, text, 0), y, color, text);
}

static void DrawClock(void)
{
    FillWindowPixelBuffer(WIN_CLOCK, PIXEL_FILL(1));
    BufferSeconds(gStringVar4, sRace->frame);
    Print(WIN_CLOCK, FONT_SMALL, 6, 1, sColor_White, gStringVar4);
    CopyWindowToVram(WIN_CLOCK, COPYWIN_GFX);
}

static void ShowPanel(void)
{
    PutWindowTilemap(WIN_PANEL);
    CopyWindowToVram(WIN_PANEL, COPYWIN_FULL);
}

static void HidePanel(void)
{
    ClearWindowTilemap(WIN_PANEL);
    CopyWindowToVram(WIN_PANEL, COPYWIN_MAP);
}

static void DrawStars(u32 x, u32 stat, u32 base, u32 stars, u32 most)
{
    Print(WIN_PANEL, FONT_SMALL_NARROW, x, 88, sColor_White, sText_Stats[stat]);
    for (u32 i = 0; i < most; i++)
    {
        u32 color = i < base ? 4 : i < stars ? 6 : 5;

        FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(color), x + i * 8, 101, 7, 6);
        if (i >= stars)
            FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(1), x + i * 8 + 1, 102, 5, 4);
    }
}

// The base stars, the ones its conditions add and, hollow, the ones it can still get. For a bet,
// just the ones it has, or the average of the team, out of five.
static void DrawStat(u32 x, u32 stat)
{
    const struct Runner *runner = &sRace->runners[PLAYER];
    enum Species species = GetPerformanceSpecies(runner->species);

    if (sRace->watching)
    {
        u32 stars = SumStars(sRace->focus, stat);

        if (sRace->event == POKEATHLON_RELAY_RUN)
            stars = (stars + TEAM_SIZE / 2) / TEAM_SIZE;
        DrawStars(x, stat, stars, stars, 5);
    }
    else
    {
        DrawStars(x, stat, GetBaseStars(species, stat), runner->stats[stat], GetPlayerMostStars(species, stat));
    }
}

// The three that count for the race.
static void DrawStats(void)
{
    bool32 relay = sRace->event == POKEATHLON_RELAY_RUN;

    DrawStat(4, PERFORMANCE_SPEED);
    DrawStat(50, relay ? PERFORMANCE_STAMINA : PERFORMANCE_JUMP);
    DrawStat(105, relay ? PERFORMANCE_POWER : PERFORMANCE_SKILL);
}

static struct Pokemon *GetChosenMon(void)
{
    return &gParties[B_TRAINER_PLAYER][sRace->partySlot];
}

static u32 GetPick(u32 slot)
{
    u32 pick = 0;

    while (pick < sRace->picks && sRace->slots[pick] != slot)
        pick++;
    return pick;
}

static void DrawChoice(void)
{
    bool32 relay = sRace->event == POKEATHLON_RELAY_RUN;
    bool32 ready = relay && sRace->picks == TEAM_SIZE;

    ConvertIntToDecimalStringN(gStringVar1, sRace->picks + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
    StringExpandPlaceholders(gStringVar4, !relay ? sText_Choose : ready ? sText_Ready : sText_ChooseTeam);
    FillWindowPixelBuffer(WIN_PANEL, PIXEL_FILL(1));
    Print(WIN_PANEL, FONT_SMALL, 6, 0, ready ? sColor_Yellow : sColor_White, gStringVar4);
    for (u32 i = 0, y = 13; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 pick = GetPick(i);
        // The team alone once it is ready, to make room for the controls.
        if (!CanRun(mon) || (ready && pick == sRace->picks))
            continue;
        if (ready)
            y = 13 + pick * 12;
        bool32 selected = !ready && i == sRace->partySlot;
        if (selected)
            FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(4), 7, y + 5, 4, 4);
        GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
        StringGet_Nickname(gStringVar1);
        Print(WIN_PANEL, FONT_SMALL, 16, y, selected ? sColor_Yellow : sColor_White, gStringVar1);
        if (pick < sRace->picks)
        {
            ConvertIntToDecimalStringN(gStringVar1, pick + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
            StringExpandPlaceholders(gStringVar4, sText_Place);
            PrintRight(WIN_PANEL, FONT_SMALL, 146, y, sColor_Yellow, gStringVar4);
        }
        y += 12;
    }
    if (ready)
    {
        Print(WIN_PANEL, FONT_SMALL, 6, 53, sColor_White, sText_JumpOver);
        PrintRight(WIN_PANEL, FONT_SMALL, 146, 53, sColor_White, sText_Dodge);
        Print(WIN_PANEL, FONT_SMALL, 6, 67, sColor_White, sText_Change);
        // What to do now takes the place of the stats.
        FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(4), 0, 85, 152, 27);
        FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(1), 1, 86, 150, 25);
        Print(WIN_PANEL, FONT_SMALL, 6, 86, sColor_White, sText_ButtonA);
        Print(WIN_PANEL, FONT_SMALL, 20, 86, sColor_Yellow, sText_Start);
        Print(WIN_PANEL, FONT_SMALL, 6, 98, sColor_White, sText_ButtonB);
        Print(WIN_PANEL, FONT_SMALL, 20, 98, sColor_White, sText_Undo);
        ShowPanel();
        return;
    }
    DrawStats();
    ShowPanel();
}

static const u8 *GetTeamName(u32 i)
{
    return sRace->watching && i == PLAYER ? sText_TeamRed : sText_Teams[i];
}

static void ExpandAmount(const u8 *text, u32 amount)
{
    ConvertIntToDecimalStringN(gStringVar1, amount, STR_CONV_MODE_LEFT_ALIGN, 6);
    StringExpandPlaceholders(gStringVar4, text);
}

static void DrawBet(void)
{
    u32 stake = sStakes[sRace->stake];

    FillWindowPixelBuffer(WIN_PANEL, PIXEL_FILL(1));
    Print(WIN_PANEL, FONT_SMALL, 6, 0, sColor_White, sRace->staking ? sText_ChooseStake : sText_ChooseBet);
    for (u32 i = 0; i < RUNNERS; i++)
    {
        const u8 *color = i == sRace->focus ? sColor_Yellow : sColor_White;
        u32 y = 13 + i * 13;

        if (i == sRace->focus)
            FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(4), 7, y + 5, 4, 4);
        FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(7 + i), 15, y + 4, 6, 6); // as its marker
        Print(WIN_PANEL, FONT_SMALL, 26, y, color,
              sRace->event == POKEATHLON_RELAY_RUN ? GetTeamName(i) : GetSpeciesName(sRace->runners[i].species));
        ConvertIntToDecimalStringN(gStringVar1, sRace->odds[i] / 10, STR_CONV_MODE_LEFT_ALIGN, 1);
        ConvertIntToDecimalStringN(gStringVar2, sRace->odds[i] % 10, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringExpandPlaceholders(gStringVar4, sText_Odds);
        PrintRight(WIN_PANEL, FONT_SMALL, 146, y, color, gStringVar4);
    }
    FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(5), 6, 54, 140, 1);
    if (sRace->staking)
    {
        ExpandAmount(stake ? sText_Stake : sText_JustWatch, stake);
        Print(WIN_PANEL, FONT_SMALL, 16, 57, sColor_Yellow, gStringVar4);
        Print(WIN_PANEL, FONT_SMALL, 6, 57, sColor_White, sText_LeftArrow);
        Print(WIN_PANEL, FONT_SMALL, 20 + GetStringWidth(FONT_SMALL, gStringVar4, 0), 57, sColor_White, sText_RightArrow);
        ExpandAmount(sText_Money, GetMoney(&gSaveBlock1Ptr->money));
        Print(WIN_PANEL, FONT_SMALL, 6, 70, sColor_White, gStringVar4);
        if (stake)
        {
            ExpandAmount(sText_IfWins, stake * sRace->odds[sRace->focus] / 10);
            Print(WIN_PANEL, FONT_SMALL, 6, 83, sColor_White, gStringVar4);
        }
        Print(WIN_PANEL, FONT_SMALL, 6, 97, sColor_White, sText_StakeKeys);
    }
    else
    {
        DrawStats();
        Print(WIN_PANEL, FONT_SMALL, 6, 57, sColor_White, sText_ChooseKeys);
    }
    ShowPanel();
}

// The strip at the top right with the icons of the team, the one who runs highlighted.
static void DrawTeam(void)
{
    u32 active = sRace->teams[sRace->focus].active;

    FillWindowPixelBuffer(WIN_TEAM, PIXEL_FILL(1));
    FillWindowPixelRect(WIN_TEAM, PIXEL_FILL(5), active * 32, 0, 32, 30);
    FillWindowPixelRect(WIN_TEAM, PIXEL_FILL(4), active * 32, 0, 32, 1);
    FillWindowPixelRect(WIN_TEAM, PIXEL_FILL(0), 0, 30, 96, 2); // the lane begins here
    PutWindowTilemap(WIN_TEAM);
    CopyWindowToVram(WIN_TEAM, COPYWIN_FULL);
}

static void ShowSkip(void)
{
    SetWindowAttribute(WIN_SKIP, WINDOW_TILEMAP_TOP, 7 + sRace->runners[sRace->focus].lane * 5);
    FillWindowPixelBuffer(WIN_SKIP, PIXEL_FILL(0));
    Print(WIN_SKIP, FONT_SMALL, 0, 1, sColor_OnTrack, sText_Skip);
    PutWindowTilemap(WIN_SKIP);
    CopyWindowToVram(WIN_SKIP, COPYWIN_FULL);
}

static void DrawCount(u32 y, const u8 *text, u32 count)
{
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders(gStringVar4, text);
    Print(WIN_PANEL, FONT_SMALL, 6, y, sColor_White, gStringVar4);
}

// Whoever has run gets closer to the player: the more, the harder the rivals and the better the
// place, and much more without hitting any hurdle or rock. Returns by how much, 0 if nobody could.
static u32 RaiseFriendship(void)
{
    static const u8 sFriendship[ARRAY_COUNT(sLevels)][2][RUNNERS] =
    {
        {{15, 10, 5}, {5, 3, 1}},
        {{30, 20, 10}, {7, 5, 3}},
        {{50, 30, 10}, {10, 7, 5}},
    };
    u32 gain = sFriendship[sRace->level][sRace->runners[PLAYER].crashes != 0][sRace->result];
    u32 count = sRace->event == POKEATHLON_RELAY_RUN ? TEAM_SIZE : 1;
    bool32 raised = FALSE;

    for (u32 i = 0; i < count; i++)
    {
        u32 slot = sRace->event == POKEATHLON_RELAY_RUN ? sRace->slots[i] : sRace->partySlot;
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
        u32 before = GetMonData(mon, MON_DATA_FRIENDSHIP);
        u8 after = min(MAX_FRIENDSHIP, before + gain);

        SetMonData(mon, MON_DATA_FRIENDSHIP, &after);
        raised |= after > before;
    }
    return raised ? gain : 0;
}

// The stake was paid before the race. Returns what the bet pays back.
static u32 SettleBet(void)
{
    u32 won = sRace->result == 0 ? sStakes[sRace->stake] * sRace->odds[sRace->focus] / 10 : 0;

    AddMoney(&gSaveBlock1Ptr->money, won);
    return won;
}

static void DrawResults(u32 friendship, u32 won)
{
    bool32 relay = sRace->event == POKEATHLON_RELAY_RUN;

    if (relay)
    {
        ClearWindowTilemap(WIN_TEAM);
        for (u32 i = 0; i < TEAM_SIZE; i++)
            gSprites[sRace->iconSprites[i]].invisible = gSprites[sRace->energySprites[i]].invisible = TRUE;
        for (u32 i = 0; i < RUNNERS; i++)
        {
            if (sRace->teams[i].leftSprite != SPRITE_NONE)
                gSprites[sRace->teams[i].leftSprite].invisible = TRUE;
        }
    }
    ClearWindowTilemap(WIN_SKIP);
    FillWindowPixelBuffer(WIN_PANEL, PIXEL_FILL(1));
    Print(WIN_PANEL, FONT_SMALL, 6, 2, sColor_White, sText_Results);
    if (friendship)
    {
        ConvertIntToDecimalStringN(gStringVar1, friendship, STR_CONV_MODE_LEFT_ALIGN, 2);
        StringExpandPlaceholders(gStringVar4, sText_Friendship);
        PrintRight(WIN_PANEL, FONT_SMALL, 146, 2, sColor_Yellow, gStringVar4);
    }
    for (u32 place = 0; place < RUNNERS; place++)
    {
        const struct Runner *runner = &sRace->runners[sRace->order[place]];
        bool32 player = sRace->order[place] == sRace->focus;
        const u8 *color = player ? sColor_Yellow : sColor_White;
        u32 y = 19 + place * 15;

        ConvertIntToDecimalStringN(gStringVar1, place + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringExpandPlaceholders(gStringVar4, sText_Place);
        Print(WIN_PANEL, FONT_SMALL, 6, y, color, gStringVar4);
        if (relay)
        {
            StringCopy(gStringVar4, GetTeamName(sRace->order[place]));
        }
        else if (IsRival(sRace->order[place]))
        {
            StringCopy(gStringVar4, GetSpeciesName(runner->species));
        }
        else
        {
            GetMonData(GetChosenMon(), MON_DATA_NICKNAME, gStringVar4);
            StringGet_Nickname(gStringVar4);
        }
        FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(7 + sRace->order[place]), 25, y + 4, 6, 6); // as its marker
        Print(WIN_PANEL, FONT_SMALL, 35, y, color, gStringVar4);
        BufferSeconds(gStringVar4, runner->finishFrame);
        PrintRight(WIN_PANEL, FONT_SMALL, 146, y, color, gStringVar4);
    }
    FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(5), 6, 68, 140, 1);
    if (!sRace->watching)
    {
        DrawCount(74, relay ? sText_GoodRelays : sText_Perfects, sRace->runners[PLAYER].perfects);
        DrawCount(89, relay ? sText_RocksHit : sText_Crashes, sRace->runners[PLAYER].crashes);
    }
    else if (sRace->stake)
    {
        ExpandAmount(won ? sText_BetWon : sText_BetLost, won ? won : sStakes[sRace->stake]);
        Print(WIN_PANEL, FONT_SMALL, 6, 74, won ? sColor_Yellow : sColor_White, gStringVar4);
        ExpandAmount(sText_Money, GetMoney(&gSaveBlock1Ptr->money));
        Print(WIN_PANEL, FONT_SMALL, 6, 89, sColor_White, gStringVar4);
    }
    ShowPanel();
}

static u32 GetLaneGround(u32 lane)
{
    return LANE_TOP + lane * LANE_HEIGHT + 34;
}

static void CreateMonSprite(u32 i, u32 graphicsId)
{
    u32 lane = sRace->runners[i].lane;
    u32 spriteId = CreateObjectGraphicsSprite(graphicsId, SpriteCallbackDummy, RUNNER_X, 0, (RUNNERS - 1 - lane) * 8 + 2);
    struct Sprite *sprite = &gSprites[spriteId];
    u32 palette = OBJ_PLTT_ID(sprite->oam.paletteNum);

    sprite->y = GetLaneGround(lane) - GetObjectEventGraphicsInfo(graphicsId)->height / 2;
    sprite->oam.priority = 2;
    sprite->coordOffsetEnabled = FALSE;
    StartSpriteAnim(sprite, ANIM_STD_FACE_EAST);
    // The follower loader tints it with the light of the map outside.
    if (!gPaletteFade.active)
        CpuFastCopy(&gPlttBufferUnfaded[palette], &gPlttBufferFaded[palette], PLTT_SIZE_4BPP);
    sRace->monSprites[i] = spriteId;
}

static void DestroyMonSprite(u32 spriteId)
{
    u32 palette = gSprites[spriteId].oam.paletteNum;

    DestroySprite(&gSprites[spriteId]);
    FieldEffectFreePaletteIfUnused(palette);
}

static u32 GetPartyGraphicsId(u32 slot)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
    u32 graphicsId = GetMonData(mon, MON_DATA_SPECIES) | OBJ_EVENT_MON;

    if (IsMonShiny(mon))
        graphicsId |= OBJ_EVENT_MON_SHINY;
    if (GetMonGender(mon) == MON_FEMALE)
        graphicsId |= OBJ_EVENT_MON_FEMALE;
    return graphicsId;
}

static void ChooseMon(u32 slot)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
    struct Runner *runner = &sRace->runners[PLAYER];

    if (sRace->monSprites[PLAYER] != SPRITE_NONE)
        DestroyMonSprite(sRace->monSprites[PLAYER]);
    sRace->partySlot = slot;
    runner->species = GetMonData(mon, MON_DATA_SPECIES);
    GetStats(runner->stats, runner->species, mon);
    CreateMonSprite(PLAYER, GetPartyGraphicsId(slot));
}

static void CreateTeamIcon(u32 member, enum Species species, u32 personality)
{
    LoadMonIconPalettePersonality(species, personality);
    sRace->iconSprites[member] = CreateMonIcon(species, SpriteCallbackDummy, TEAM_X + member * 32, 27, 1, personality);
    gSprites[sRace->iconSprites[member]].oam.priority = 0;
    gSprites[sRace->energySprites[member]].invisible = FALSE;
}

static void PickMon(void)
{
    struct Pokemon *mon = GetChosenMon();
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u32 pick = sRace->picks++;

    sRace->slots[pick] = sRace->partySlot;
    sRace->teams[PLAYER].species[pick] = species;
    memcpy(sRace->teams[PLAYER].stats[pick], sRace->runners[PLAYER].stats, sizeof(sRace->runners[PLAYER].stats));
    CreateTeamIcon(pick, species, GetMonData(mon, MON_DATA_PERSONALITY));
}

static void UndoPick(void)
{
    u32 pick = --sRace->picks;

    FreeAndDestroyMonIconSprite(&gSprites[sRace->iconSprites[pick]]);
    gSprites[sRace->energySprites[pick]].invisible = TRUE;
}

// The one who leaves stays behind on the track.
static void ShowRelay(u32 i)
{
    struct Team *team = &sRace->teams[i];
    struct Sprite *left = &gSprites[sRace->monSprites[i]];

    if (team->leftSprite != SPRITE_NONE)
        DestroyMonSprite(team->leftSprite);
    team->leftSprite = sRace->monSprites[i];
    team->leftAt = sRace->runners[i].pos / FP;
    left->invisible = FALSE;
    StartSpriteAnim(left, ANIM_STD_FACE_EAST);
    if (IsRival(i))
        CreateMonSprite(i, sRace->runners[i].species | OBJ_EVENT_MON);
    else
        CreateMonSprite(i, GetPartyGraphicsId(sRace->slots[team->active]));
    if (i == sRace->focus)
        DrawTeam();
}

// Who the bet is on, or was.
static void SetFocus(u32 i)
{
    const struct Team *team = &sRace->teams[i];
    u32 ground = GetLaneGround(sRace->runners[i].lane);

    sRace->focus = i;
    gSprites[sRace->pointerSprite].y = ground - 36;
    StartSpriteAnim(&gSprites[sRace->pointerSprite], i);
    if (sRace->event == POKEATHLON_HURDLE_DASH)
        return;
    gSprites[sRace->energySprites[TEAM_SIZE]].y = ground - 1;
    for (u32 member = 0; member < TEAM_SIZE; member++)
    {
        if (sRace->iconSprites[member] != SPRITE_NONE)
            FreeAndDestroyMonIconSprite(&gSprites[sRace->iconSprites[member]]);
        CreateTeamIcon(member, team->species[member], 0);
    }
}

static bool32 MoveChoice(s32 delta)
{
    u32 slot = sRace->partySlot;

    do
        slot = (slot + PARTY_SIZE + delta) % PARTY_SIZE;
    while (!CanRun(&gParties[B_TRAINER_PLAYER][slot]) && slot != sRace->partySlot);
    if (slot == sRace->partySlot)
        return FALSE;
    ChooseMon(slot);
    return TRUE;
}

static void CreateSprites(void)
{
    for (u32 i = 0; i < RUNNERS; i++)
    {
        u32 lane = sRace->runners[i].lane;
        u32 ground = GetLaneGround(lane), depth = (RUNNERS - 1 - lane) * 8;

        sRace->monSprites[i] = SPRITE_NONE;
        if (IsRival(i))
            CreateMonSprite(i, sRace->runners[i].species | OBJ_EVENT_MON);
        sRace->shadowSprites[i] = CreateSprite(&sShadowTemplate, RUNNER_X, ground, depth + 6);
        sRace->windSprites[i] = CreateSprite(&sWindTemplate, RUNNER_X - 30, ground - 16, depth + 6);
        sRace->sparkSprites[i] = CreateSprite(&sSparkTemplate, RUNNER_X + 14, ground - 8, depth);
        gSprites[sRace->windSprites[i]].invisible = TRUE;
        gSprites[sRace->sparkSprites[i]].invisible = TRUE;
        if (sRace->event == POKEATHLON_RELAY_RUN)
        {
            for (u32 j = 0; j < 6; j++)
                sRace->obstacleSprites[lane][j / 2][j % 2] = CreateSprite(&sObstacleTemplate, -32, ground - 13 - (j % 2 ? 0 : ROW_HEIGHT), depth);
            sRace->stripSprites[lane] = CreateSprite(&sStripTemplate, -32, ground - 12, depth + 7);
        }
        else
        {
            for (u32 j = 0; j < 4; j++)
                sRace->hurdleSprites[lane][j / 2][j % 2] = CreateSprite(&sHurdleTemplate, -32, ground - 13, depth + 4);
        }
        sRace->placeSprites[i] = CreateSprite(&sPlaceTemplate, DISPLAY_WIDTH - 12, ground - 20, 0);
        gSprites[sRace->placeSprites[i]].oam.priority = 1;
        gSprites[sRace->placeSprites[i]].invisible = TRUE;
        sRace->finishSprites[lane] = CreateSprite(&sFinishTemplate, -32, ground - 13, depth + 5);
        sRace->markerSprites[i] = CreateSprite(&sMarkerTemplate, BAR_LEFT, 4 + lane * 4, i);
        StartSpriteAnim(&gSprites[sRace->shadowSprites[i]], i);
    }
    u32 ground = GetLaneGround(sRace->runners[PLAYER].lane);
    sRace->buttonSprite = CreateSprite(&sButtonTemplate, 12, ground - 15, 0);
    sRace->pointerSprite = CreateSprite(&sPointerTemplate, RUNNER_X, ground - 36, 0);
    for (u32 i = 0; i <= TEAM_SIZE && sRace->event == POKEATHLON_RELAY_RUN; i++)
    {
        bool32 inLane = i == TEAM_SIZE;
        sRace->energySprites[i] = CreateSprite(&sEnergyTemplate, inLane ? 20 : TEAM_X + i * 32, inLane ? ground - 1 : 41, 0);
        gSprites[sRace->energySprites[i]].invisible = TRUE;
        StartSpriteAnim(&gSprites[sRace->energySprites[i]], ENERGY_LEVELS);
    }

    if (sRace->watching)
    {
        memset(sRace->iconSprites, SPRITE_NONE, sizeof(sRace->iconSprites));
        gSprites[sRace->buttonSprite].invisible = TRUE;
        SetFocus(0);
        return;
    }

    u32 slot = min(gSpecialVar_0x8005, PARTY_SIZE - 1);
    for (u32 i = 0; i < PARTY_SIZE && !CanRun(&gParties[B_TRAINER_PLAYER][slot]); i++)
        slot = (slot + 1) % PARTY_SIZE;
    ChooseMon(slot);
}

// Each lane follows its runner and stops at the finish line, so the runner leaves the screen.
static s32 GetCamera(const struct Runner *runner)
{
    return min(runner->pos / FP, sRace->goal - 90);
}

static void DrawObstacles(const struct Runner *runner)
{
    u32 lane = runner->lane;
    s32 origin = RUNNER_X + HIT_X - GetCamera(runner);
    struct Sprite *strip = &gSprites[sRace->stripSprites[lane]];

    strip->invisible = TRUE;
    for (u32 i = 0; i < STRIPS; i++)
    {
        s32 x = GetStrip(i) + STRIP_LENGTH / 2 + origin - HIT_X;
        if (x < -32 || x >= DISPLAY_WIDTH + 32)
            continue;
        strip->x = x;
        strip->invisible = FALSE;
    }
    for (u32 i = 0; i < 6; i++)
        gSprites[sRace->obstacleSprites[lane][i / 2][i % 2]].invisible = TRUE;
    for (u32 i = 0; i < sRace->jumps; i++)
    {
        s32 x = sRace->obstacleX[i] + 10 + origin;
        if (x < -16 || x >= DISPLAY_WIDTH + 16)
            continue;
        for (u32 row = 0; row < 2; row++)
        {
            struct Sprite *sprite = &gSprites[sRace->obstacleSprites[lane][i % 3][row]];
            u32 depth = (RUNNERS - 1 - lane) * 8, anim = 0;

            if (sRace->obstacles[i][row] == OBSTACLE_NONE)
                continue;
            if (sRace->obstacles[i][row] == OBSTACLE_MUD)
                anim = 2;
            else if ((sRace->broken[i] >> lane) & 1)
                anim = 1;
            // Whoever runs passes behind the rocks of the near row, and over whatever lies flat.
            sprite->subpriority = depth + (anim ? 5 : row ? 1 : 4);
            sprite->x = x;
            sprite->invisible = FALSE;
            if (sprite->animNum != anim)
                StartSpriteAnim(sprite, anim);
        }
    }
}

static void DrawHurdles(const struct Runner *runner)
{
    u32 lane = runner->lane;
    s32 origin = RUNNER_X + HIT_X - GetCamera(runner);

    for (u32 i = 0; i < 4; i++)
        gSprites[sRace->hurdleSprites[lane][i / 2][i % 2]].invisible = TRUE;
    for (u32 i = 0; i < sRace->jumps; i++)
    {
        for (u32 second = 0; second <= IsDouble(i); second++)
        {
            s32 x = sRace->hurdleX[i] + second * DOUBLE_GAP + origin;
            struct Sprite *sprite = &gSprites[sRace->hurdleSprites[lane][i & 1][second]];
            u32 anim = (sRace->knocked[lane][second] >> i) & 1;

            if (x < -16 || x >= DISPLAY_WIDTH + 16)
                continue;
            sprite->x = x;
            sprite->invisible = FALSE;
            if (sprite->animNum != anim)
                StartSpriteAnim(sprite, anim);
        }
    }
}

static bool32 IsRacing(void)
{
    return sRace->state == STATE_RACE || sRace->state == STATE_WAIT_RIVALS;
}

// Returns how far up its row is, with the shadow and the wind already there.
static s32 DrawTeamRunner(u32 i)
{
    struct Team *team = &sRace->teams[i];
    s32 up = team->rowTimer * ROW_HEIGHT / ROW_FRAMES;

    if (team->row == 0)
        up = ROW_HEIGHT - up;
    if (team->leftSprite != SPRITE_NONE)
    {
        struct Sprite *left = &gSprites[team->leftSprite];
        left->x2 = team->leftAt - GetCamera(&sRace->runners[i]);
        if (left->x2 < -RUNNER_X - 32)
        {
            DestroyMonSprite(team->leftSprite);
            team->leftSprite = SPRITE_NONE;
        }
    }
    return up;
}

static void DrawEnergy(void)
{
    const struct Team *team = &sRace->teams[sRace->focus];

    for (u32 i = 0; i <= TEAM_SIZE; i++)
    {
        struct Sprite *sprite = &gSprites[sRace->energySprites[i]];
        u32 energy = team->energy[i == TEAM_SIZE ? team->active : i];
        u32 level = (energy * ENERGY_LEVELS + MAX_ENERGY - 1) / MAX_ENERGY;

        if (i == TEAM_SIZE)
            sprite->invisible = !IsRacing() || sRace->runners[sRace->focus].finishFrame;
        if (sprite->animNum != level)
            StartSpriteAnim(sprite, level);
    }
}

// The mark on the bar, in the row of its lane, has the same color as the shadow of the runner.
// Whoever has the focus has white edges, goes on top and has an arrow above.
static void DrawMarker(u32 i)
{
    struct Sprite *marker = &gSprites[sRace->markerSprites[i]];
    u32 anim = i + (i == sRace->focus ? RUNNERS : 0);

    if (marker->animNum != anim)
        StartSpriteAnim(marker, anim);
    marker->subpriority = i == sRace->focus ? 0 : 1 + i;
    marker->x = BAR_LEFT + min(sRace->runners[i].pos / FP, sRace->goal) * BAR_WIDTH / sRace->goal;
}

static void DrawRunners(void)
{
    if (IsRacing() && sRace->frame % 8 == 0)
        RankRunners();
    for (u32 i = 0; i < RUNNERS; i++)
    {
        const struct Runner *runner = &sRace->runners[i];
        struct Sprite *mon = &gSprites[sRace->monSprites[i]];
        struct Sprite *shadow = &gSprites[sRace->shadowSprites[i]];
        struct Sprite *wind = &gSprites[sRace->windSprites[i]];
        struct Sprite *spark = &gSprites[sRace->sparkSprites[i]];
        s32 height = 0, ground = 0, sink = 0, x = runner->pos / FP - GetCamera(runner);
        bool32 hidden = x > DISPLAY_WIDTH - RUNNER_X + 32;
        u32 anim = ANIM_STD_FACE_EAST, boost = runner->boost;

        if (sRace->event == POKEATHLON_RELAY_RUN)
        {
            ground = DrawTeamRunner(i);
            if (IsInMud(runner, &sRace->teams[i]))
                sink = MUD_DEPTH;
            boost = sRace->teams[i].boostTimer ? MAX_BOOST - 1 : 0;
            DrawObstacles(runner);
        }
        else
        {
            DrawHurdles(runner);
        }
        gSprites[sRace->finishSprites[runner->lane]].x = min(sRace->goal + RUNNER_X + HIT_X - GetCamera(runner), DISPLAY_WIDTH + 32);
        if (runner->airTotal)
            height = 4 * JUMP_HEIGHT * runner->airAge * (runner->airTotal - runner->airAge) / (runner->airTotal * runner->airTotal);
        if (IsRacing())
            anim = runner->stun ? ANIM_STD_GO_EAST : ANIM_STD_GO_FAST_EAST;
        if (mon->animNum != anim)
            StartSpriteAnim(mon, anim);
        if (hidden)
            x = 0;
        mon->x2 = shadow->x2 = wind->x2 = spark->x2 = x;
        shadow->y2 = spark->y2 = -ground;
        mon->y2 = wind->y2 = sink - ground - height;
        mon->invisible = hidden || (runner->stun & 4);
        shadow->invisible = hidden || sink;
        wind->invisible = hidden || boost == 0 || (sRace->frame & 2);
        if (boost && wind->animNum != boost - 1)
            StartSpriteAnim(wind, boost - 1);
        if (hidden || spark->animEnded)
            spark->invisible = TRUE;
        DrawMarker(i);
        if (i == sRace->focus)
        {
            struct Sprite *pointer = &gSprites[sRace->pointerSprite];
            pointer->x2 = x;
            pointer->y2 = mon->y2 - (mon->oam.size == SPRITE_SIZE(64x64) && mon->oam.shape == SPRITE_SHAPE(64x64) ? 12 : 0);
            pointer->invisible = hidden;
        }
    }
    if (sRace->event == POKEATHLON_RELAY_RUN)
        DrawEnergy();
    if (sRace->buttonTimer && --sRace->buttonTimer == 0)
        StartSpriteAnim(&gSprites[sRace->buttonSprite], 0);
    for (u32 place = 0; place < RUNNERS; place++)
    {
        struct Sprite *sprite = &gSprites[sRace->placeSprites[sRace->order[place]]];
        sprite->invisible = !IsRacing() || sRace->frame < 60;
        if (sprite->animNum != place)
            StartSpriteAnim(sprite, place);
    }
}

// One background, one offset per scanline: the bar stays, the stands go slowly with the player
// and each lane goes with its runner.
static void DrawTrack(void)
{
    u16 *buffer = gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer];
    u16 offsets[RUNNERS];

    for (u32 i = 0; i < RUNNERS; i++)
        offsets[sRace->runners[i].lane] = GetCamera(&sRace->runners[i]);
    for (u32 y = 0; y < DISPLAY_HEIGHT; y++)
    {
        if (y < 16)
            buffer[y] = 0;
        else if (y < LANE_TOP)
            buffer[y] = GetCamera(&sRace->runners[sRace->focus]) / 3;
        else
            buffer[y] = offsets[(y - LANE_TOP) / LANE_HEIGHT];
    }
}

// Flow

static void VBlankCB_HurdleDash(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void CB2_Pokeathlon(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    RunTextPrinters();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static bool32 CanBet(u32 stake)
{
    return stake < ARRAY_COUNT(sStakes) && IsEnoughMoney(&gSaveBlock1Ptr->money, sStakes[stake]);
}

static void CB2_InitPokeathlon(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        SetHBlankCallback(NULL);
        ScanlineEffect_Stop();
        SetGpuReg(REG_OFFSET_DISPCNT, 0);
        DmaFillLarge16(3, 0, (void *)VRAM, VRAM_SIZE, 0x1000);
        DmaFill32Defvars(3, 0, (void *)OAM, OAM_SIZE);
        ResetPaletteFade();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        ScanlineEffect_Clear();
        gSpriteCoordOffsetX = gSpriteCoordOffsetY = 0;
        sRace = AllocZeroed(sizeof(*sRace));
        sRace->event = gSpecialVar_0x8006 == POKEATHLON_RELAY_RUN ? POKEATHLON_RELAY_RUN : POKEATHLON_HURDLE_DASH;
        sRace->level = min(gSpecialVar_Result, ARRAY_COUNT(sLevels) - 1);
        sRace->watching = gSpecialVar_0x8009 == POKEATHLON_BET;
        if (sRace->watching)
            sRace->level = Random() % ARRAY_COUNT(sLevels);
        SetUpRunners();
        if (sRace->watching)
        {
            SetOdds();
            while (sRace->stake < 2 && CanBet(sRace->stake + 1))
                sRace->stake++;
        }
        gMain.state++;
        break;
    case 1:
        ResetBgsAndClearDma3BusyFlags(0);
        InitBgsFromTemplates(0, sBgTemplates, ARRAY_COUNT(sBgTemplates));
        SetBgTilemapBuffer(0, sRace->bg0Tilemap);
        SetBgTilemapBuffer(1, sRace->bg1Tilemap);
        for (u32 bg = 0; bg < 4; bg++)
        {
            ChangeBgX(bg, 0, BG_COORD_SET);
            ChangeBgY(bg, 0, BG_COORD_SET);
        }
        InitWindows(sWindowTemplates);
        DeactivateAllTextPrinters();
        ResetTempTileDataBuffers();
        if (sRace->event == POKEATHLON_RELAY_RUN)
        {
            DecompressAndCopyTileDataToVram(1, sRelayTrack_Gfx, 0, 0, 0);
            CopyToBgTilemapBuffer(1, sRelayTrack_Tilemap, BG_SCREEN_SIZE, 0);
            LoadPalette(sRelayTrack_Pal, BG_PLTT_ID(1), PLTT_SIZE_4BPP);
        }
        else
        {
            DecompressAndCopyTileDataToVram(1, sTrack_Gfx, 0, 0, 0);
            CopyToBgTilemapBuffer(1, sTrack_Tilemap, BG_SCREEN_SIZE, 0);
            LoadPalette(sTrack_Pal, BG_PLTT_ID(1), PLTT_SIZE_4BPP);
        }
        FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 32);
        LoadPalette(sText_Pal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 2:
        if (FreeTempTileDataBuffersIfPossible())
            break;
        for (u32 i = 0; i < ARRAY_COUNT(sSpriteSheets); i++)
            LoadCompressedSpriteSheet(&sSpriteSheets[i]);
        if (sRace->event == POKEATHLON_RELAY_RUN)
        {
            for (u32 i = 0; i < ARRAY_COUNT(sRelaySheets); i++)
                LoadCompressedSpriteSheet(&sRelaySheets[i]);
            LoadSpritePalette(&sObstaclePalette);
            DrawTeam();
        }
        else
        {
            for (u32 i = 0; i < ARRAY_COUNT(sHurdleSheets); i++)
                LoadCompressedSpriteSheet(&sHurdleSheets[i]);
        }
        LoadSpritePalette(&sSpritePalette);
        CreateSprites();
        PutWindowTilemap(WIN_CLOCK);
        DrawClock();
        if (sRace->watching)
            DrawBet();
        else
            DrawChoice();
        CopyBgTilemapBufferToVram(0);
        CopyBgTilemapBufferToVram(1);
        gMain.state++;
        break;
    case 3:
        if (IsDma3ManagerBusyWithBgCopy())
            break;
        ScanlineEffect_SetParams((struct ScanlineEffectParams){&REG_BG1HOFS, SCANLINE_EFFECT_DMACNT_16BIT, 1, 0});
        DrawRunners();
        for (u32 i = 0; i < 2; i++)
        {
            DrawTrack();
            gScanlineEffect.srcBuffer ^= 1;
        }
        CreateTask(Task_Pokeathlon, 0);
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        SetVBlankCallback(VBlankCB_HurdleDash);
        SetMainCallback2(CB2_Pokeathlon);
        PlayNewMapMusic(MUS_HG_BUG_CATCHING_CONTEST);
        break;
    }
}

static void EndPokeathlon(void)
{
    gSpecialVar_Result = sRace->result;
    gSpecialVar_0x8005 = sRace->partySlot;
    SetVBlankCallback(NULL);
    ScanlineEffect_Stop();
    ResetSpriteData();
    FreeAllSpritePalettes();
    FreeAllWindowBuffers();
    UnsetBgTilemapBuffer(0);
    UnsetBgTilemapBuffer(1);
    FREE_AND_SET_NULL(sRace);
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static void HandleRaceInput(void)
{
    struct Runner *runner = &sRace->runners[PLAYER];
    struct Team *team = &sRace->teams[PLAYER];
    u32 row = team->row;

    if (JOY_NEW(A_BUTTON))
    {
        sRace->buttonTimer = 8;
        StartSpriteAnim(&gSprites[sRace->buttonSprite], 1);
    }
    if (sRace->event == POKEATHLON_HURDLE_DASH)
    {
        if (JOY_NEW(A_BUTTON) && TryJump(runner))
            PlaySE(SE_LEDGE);
        return;
    }
    // L and R do as well. L also counts as A with the L=A option, but here it only changes.
    if (JOY_NEW(B_BUTTON | L_BUTTON | R_BUTTON))
        sRace->relayBuffer = RELAY_BUFFER;
    else if (sRace->relayBuffer && !runner->airTotal)
        sRace->relayBuffer--;
    if (JOY_NEW(A_BUTTON) && !JOY_NEW(L_BUTTON))
        sRace->jumpBuffer = RELAY_BUFFER;
    else if (sRace->jumpBuffer)
        sRace->jumpBuffer--;
    if (sRace->jumpBuffer && TryRelayJump(PLAYER))
    {
        sRace->jumpBuffer = 0;
        PlaySE(SE_LEDGE);
    }
    // Held is enough. With both, the last one pressed wins.
    if (JOY_NEW(DPAD_UP | DPAD_DOWN))
        row = JOY_NEW(DPAD_UP) ? 0 : 1;
    else if (JOY_HELD(DPAD_UP | DPAD_DOWN) == DPAD_UP)
        row = 0;
    else if (JOY_HELD(DPAD_UP | DPAD_DOWN) == DPAD_DOWN)
        row = 1;
    if (!runner->airTotal && MoveToRow(team, row))
        PlaySE(SE_LEDGE);
    if (sRace->relayBuffer && CanRelay(PLAYER))
    {
        sRace->relayBuffer = 0;
        if (Relay(PLAYER))
        {
            PlaySE(SE_SUCCESS);
            ShowSpark();
        }
        else
        {
            PlaySE(SE_BALL_OPEN);
        }
    }
}

static bool32 HaveAllLeft(void)
{
    for (u32 i = 0; i < RUNNERS; i++)
        if (!HasLeft(&sRace->runners[i]))
            return FALSE;
    return TRUE;
}

static bool32 HaveAllFinished(void)
{
    for (u32 i = 0; i < RUNNERS; i++)
        if (!sRace->runners[i].finishFrame)
            return FALSE;
    return TRUE;
}

static void StepRace(void)
{
    sRace->frame++;
    StepRivals();
    if (!sRace->watching)
        StepAndPlay(PLAYER);
}

static void StartCountdown(void)
{
    HidePanel();
    StartMinigameCountdown(TAG_COUNTDOWN, TAG_COUNTDOWN, 120, 88, 0);
    sRace->state = STATE_COUNTDOWN;
}

static void StartFadeOut(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    sRace->state = STATE_FADE_OUT;
}

// Whoever is left finishes at once, by the same rules.
static void SkipRace(void)
{
    sRace->skipping = TRUE;
    while (!HaveAllFinished())
        StepRace();
}

// First who, and then how much.
static void HandleBetInput(void)
{
    if (JOY_NEW(A_BUTTON) && sRace->staking)
    {
        RemoveMoney(&gSaveBlock1Ptr->money, sStakes[sRace->stake]);
        PlaySE(sRace->stake ? SE_SHOP : SE_SELECT);
        StartCountdown();
        return;
    }
    if (JOY_NEW(B_BUTTON) && !sRace->staking)
    {
        PlaySE(SE_SELECT);
        sRace->result = POKEATHLON_CANCELLED;
        StartFadeOut();
        return;
    }
    if (JOY_NEW(A_BUTTON | B_BUTTON))
        sRace->staking = !sRace->staking;
    else if (!sRace->staking && JOY_REPEAT(DPAD_UP | DPAD_DOWN))
        SetFocus((sRace->focus + (JOY_REPEAT(DPAD_UP) ? RUNNERS - 1 : 1)) % RUNNERS);
    else if (sRace->staking && JOY_REPEAT(DPAD_LEFT) && sRace->stake)
        sRace->stake--;
    else if (sRace->staking && JOY_REPEAT(DPAD_RIGHT) && CanBet(sRace->stake + 1))
        sRace->stake++;
    else
        return;
    PlaySE(SE_SELECT);
    DrawBet();
}

static void Task_Pokeathlon(u8 taskId)
{
    switch (sRace->state)
    {
    case STATE_FADE_IN:
        if (!gPaletteFade.active)
            sRace->state = STATE_CHOOSE;
        break;
    case STATE_CHOOSE:
        if (sRace->watching)
            HandleBetInput();
        else if (JOY_NEW(A_BUTTON))
        {
            if (sRace->event == POKEATHLON_HURDLE_DASH)
            {
                PlaySE(SE_SELECT);
                StartCountdown();
            }
            else if (GetPick(sRace->partySlot) < sRace->picks)
            {
                PlaySE(SE_FAILURE);
            }
            else
            {
                PlaySE(SE_SELECT);
                PickMon();
                if (sRace->picks == TEAM_SIZE)
                    sRace->state = STATE_READY;
                else
                    MoveChoice(1);
                DrawChoice();
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (sRace->picks)
            {
                UndoPick();
                DrawChoice();
            }
            else
            {
                sRace->result = POKEATHLON_CANCELLED;
                StartFadeOut();
            }
        }
        else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN) && MoveChoice(JOY_REPEAT(DPAD_UP) ? -1 : 1))
        {
            PlaySE(SE_SELECT);
            DrawChoice();
        }
        break;
    case STATE_READY:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            ChooseMon(sRace->slots[0]);
            StartCountdown();
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            UndoPick();
            sRace->state = STATE_CHOOSE;
            DrawChoice();
        }
        break;
    case STATE_COUNTDOWN:
        if (!IsMinigameCountdownRunning())
            sRace->state = STATE_RACE;
        break;
    case STATE_RACE:
        if (!sRace->watching)
            HandleRaceInput();
        else if (JOY_NEW(B_BUTTON))
            SkipRace();
        StepRace();
        if (sRace->runners[sRace->focus].finishFrame)
        {
            sRace->state = STATE_WAIT_RIVALS;
            if (!HaveAllFinished())
                ShowSkip();
        }
        if (sRace->frame % 6 == 0)
            DrawClock();
        break;
    case STATE_WAIT_RIVALS:
        StepRace();
        if (sRace->frame % 6 == 0 && !HaveAllFinished())
            DrawClock();
        if (sRace->skipping || (JOY_NEW(A_BUTTON) && sRace->frame > sRace->runners[sRace->focus].finishFrame + SKIP_DELAY))
        {
            SkipRace();
        }
        else if (!HaveAllLeft() && sRace->frame < MAX_FRAMES + FINISH_RUN)
        {
            break;
        }
        RankRunners();
        if (sRace->watching)
            DrawResults(0, SettleBet());
        else
            DrawResults(RaiseFriendship(), 0);
        if (sRace->result == 0)
            PlayFanfare(MUS_LEVEL_UP);
        else
            PlaySE(SE_APPLAUSE);
        sRace->state = STATE_RESULTS;
        break;
    case STATE_RESULTS:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PlaySE(SE_SELECT);
            StartFadeOut();
        }
        return;
    case STATE_FADE_OUT:
        if (!gPaletteFade.active)
        {
            DestroyTask(taskId);
            EndPokeathlon();
        }
        return;
    }
    DrawRunners();
    DrawTrack();
}
