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
#include "minigame_countdown.h"
#include "overworld.h"
#include "palette.h"
#include "pokeathlon.h"
#include "pokemon.h"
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
#include "constants/rgb.h"
#include "constants/songs.h"

/*
    Hurdle Dash, after the HeartGold/SoulSilver Pokéathlon, cut down to one runner per player.

    The player picks a Pokémon and runs against two rivals, each in a random lane, and presses A
    to jump. A jump right before the hurdle gives a boost that stacks up to four times and is
    lost on a crash. Some hurdles are double: one jump has to clear both. The three follow the
    same rules: rivals only decide, for every jump, whether it is too early, good or perfect.

    Every lane scrolls with its own runner, so the three are always in sight. The markers on the
    bar and the place next to each lane tell who is ahead.
*/

#define RUNNERS       3
#define PLAYER        0
#define MAX_JUMPS     22 // single or double hurdles
#define FP            256 // speeds and positions are Q24.8 pixels

#define FIRST_HURDLE  300
#define LAST_STRETCH  120 // from the last hurdle, at least
#define GOAL          5000
#define DOUBLE_GAP    22  // between the two of a double hurdle

#define MAX_BOOST     4
#define BOOST_STEP    82  // 0.32 px per frame
#define PERFECT_AGE   11  // frames in the air at the hurdle that still count as a perfect jump
#define LANDING       3   // frames before touching the ground that are too low to clear it
#define STUN_FRAMES   36
#define MAX_FRAMES    (90 * 60)

#define LANE_TOP      46
#define LANE_HEIGHT   38
#define RUNNER_X      72  // screen x of the runner's centre
#define HIT_X         10  // the hurdle is crossed this far ahead of the centre
#define JUMP_HEIGHT   22

#define BAR_LEFT      62
#define BAR_WIDTH     168

enum { TAG_HURDLE = 0x5400, TAG_BUTTON, TAG_POINTER, TAG_PLACE, TAG_MARKER, TAG_WIND, TAG_SHADOW, TAG_SPARK, TAG_FINISH, TAG_COUNTDOWN, TAG_OBJECTS };
enum { WIN_CLOCK, WIN_PANEL, WIN_COUNT };
enum { STATE_FADE_IN, STATE_CHOOSE, STATE_COUNTDOWN, STATE_RACE, STATE_WAIT_RIVALS, STATE_RESULTS, STATE_FADE_OUT };

struct Runner
{
    s32 pos;
    s16 speed;
    u16 finishFrame; // 0 while running
    u8 speedStat;    // 1 to 5
    u8 jumpStat;
    u8 skillStat;
    u8 boost;
    u8 airTotal;     // 0 on the ground
    u8 airAge;
    u8 stun;
    u8 jump;         // next single or double hurdle
    bool8 second;    // the first of the double one is behind
    u8 crashes;
    u8 perfects;
    u8 lane;
    u8 aiLead;       // rivals: frames before the hurdle at which they jump, 0 = already jumped
    enum Species species;
};

struct HurdleDash
{
    struct Runner runners[RUNNERS];
    u16 hurdleX[MAX_JUMPS];  // the same for every lane
    u32 doubles;             // one bit per jump
    u32 knocked[RUNNERS][2]; // by lane, for the first and second hurdle of each jump
    u8 jumps;
    u16 frame;
    u8 state;
    u8 level;
    u8 result;
    u8 partySlot;
    u8 order[RUNNERS];
    u8 buttonTimer;
    u8 monSprites[RUNNERS];
    u8 shadowSprites[RUNNERS];
    u8 windSprites[RUNNERS];
    u8 sparkSprites[RUNNERS];
    u8 hurdleSprites[RUNNERS][2][2]; // two jumps fit on screen at once, with two hurdles each
    u8 placeSprites[RUNNERS];
    u8 finishSprites[RUNNERS];
    u8 markerSprites[RUNNERS];
    u8 buttonSprite;
    u8 pointerSprite;
    u8 ALIGNED(4) bg0Tilemap[BG_SCREEN_SIZE];
    u8 ALIGNED(4) bg1Tilemap[BG_SCREEN_SIZE];
};
STATIC_ASSERT(MAX_JUMPS <= 32, JumpsMustFitTheMasks);

static EWRAM_DATA struct HurdleDash *sRace = NULL;

static void CB2_InitHurdleDash(void);
static void CB2_HurdleDash(void);
static void Task_HurdleDash(u8 taskId);

static const u32 sTrack_Gfx[] = INCGFX_U32("graphics/pokeathlon/track.png", ".4bpp.smol");
static const u16 sTrack_Pal[] = INCGFX_U16("graphics/pokeathlon/track.png", ".gbapal");
static const u16 sTrack_Tilemap[] = INCBIN_U16("graphics/pokeathlon/track.bin");
static const u32 sHurdle_Gfx[] = INCGFX_U32("graphics/pokeathlon/hurdle.png", ".4bpp.smol");
static const u32 sButton_Gfx[] = INCGFX_U32("graphics/pokeathlon/button.png", ".4bpp.smol");
static const u32 sPointer_Gfx[] = INCGFX_U32("graphics/pokeathlon/pointer.png", ".4bpp.smol");
static const u32 sPlaces_Gfx[] = INCGFX_U32("graphics/pokeathlon/places.png", ".4bpp.smol");
static const u32 sMarkers_Gfx[] = INCGFX_U32("graphics/pokeathlon/markers.png", ".4bpp.smol");
static const u32 sWind_Gfx[] = INCGFX_U32("graphics/pokeathlon/wind.png", ".4bpp.smol");
static const u32 sShadow_Gfx[] = INCGFX_U32("graphics/pokeathlon/shadow.png", ".4bpp.smol");
static const u32 sSpark_Gfx[] = INCGFX_U32("graphics/pokeathlon/spark.png", ".4bpp.smol");
static const u32 sFinish_Gfx[] = INCGFX_U32("graphics/pokeathlon/finish.png", ".4bpp.smol");
static const u16 sObjects_Pal[] = INCGFX_U16("graphics/pokeathlon/hurdle.png", ".gbapal");

static const u16 sText_Pal[16] = {RGB(6, 7, 11), RGB(6, 7, 11), RGB(31, 31, 31), RGB(2, 2, 5), RGB(31, 26, 9), RGB(12, 15, 20)};
static const u8 sColor_White[] = {1, 2, 3};
static const u8 sColor_Yellow[] = {1, 4, 3};

static const u8 sText_Speed[] = _("Speed");
static const u8 sText_Jump[] = _("Jump");
static const u8 sText_Skill[] = _("Skill");
static const u8 sText_Choose[] = _("Who will run?");
static const u8 sText_Results[] = _("Results");
static const u8 sText_Crashes[] = _("Hurdles hit: {STR_VAR_1}");
static const u8 sText_Perfects[] = _("Perfect jumps: {STR_VAR_1}");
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
    {12, 0, 45, 12, {SPECIES_SLOWPOKE, SPECIES_WOOPER, SPECIES_ODDISH, SPECIES_MARILL, SPECIES_SWINUB, SPECIES_SNUBBULL, SPECIES_TEDDIURSA, SPECIES_MAREEP}},
    {16, 4, 68, 8, {SPECIES_GROWLITHE, SPECIES_PONYTA, SPECIES_EEVEE, SPECIES_DODUO, SPECIES_ELECTRIKE, SPECIES_VULPIX, SPECIES_HOUNDOUR, SPECIES_PHANPY}},
    {20, 9, 83, 5, {SPECIES_ARCANINE, SPECIES_RAPIDASH, SPECIES_JOLTEON, SPECIES_DODRIO, SPECIES_MANECTRIC, SPECIES_HOUNDOOM, SPECIES_TAUROS, SPECIES_LINOONE}},
};

static const struct BgTemplate sBgTemplates[] =
{
    {.bg = 0, .charBaseIndex = 2, .mapBaseIndex = 31, .priority = 0},
    {.bg = 1, .charBaseIndex = 0, .mapBaseIndex = 30, .priority = 3},
};

static const struct WindowTemplate sWindowTemplates[] =
{
    [WIN_CLOCK] = {.bg = 0, .tilemapLeft = 0, .tilemapTop = 0, .width = 7, .height = 2, .paletteNum = 15, .baseBlock = 1},
    [WIN_PANEL] = {.bg = 0, .tilemapLeft = 11, .tilemapTop = 6, .width = 19, .height = 14, .paletteNum = 15, .baseBlock = 15},
    DUMMY_WIN_TEMPLATE,
};

static const struct CompressedSpriteSheet sSpriteSheets[] =
{
    {sHurdle_Gfx, 3 * 0x200, TAG_HURDLE},
    {sButton_Gfx, 2 * 0x80, TAG_BUTTON},
    {sPointer_Gfx, 0x20, TAG_POINTER},
    {sPlaces_Gfx, 3 * 0x80, TAG_PLACE},
    {sMarkers_Gfx, 3 * 0x20, TAG_MARKER},
    {sWind_Gfx, 4 * 0x200, TAG_WIND},
    {sShadow_Gfx, 0x80, TAG_SHADOW},
    {sSpark_Gfx, 3 * 0x80, TAG_SPARK},
    {sFinish_Gfx, 0x100, TAG_FINISH},
};
static const struct SpritePalette sSpritePalette = {sObjects_Pal, TAG_OBJECTS};

static const struct OamData sOam_32x32 = {.shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .priority = 2};
static const struct OamData sOam_16x16 = {.shape = SPRITE_SHAPE(16x16), .size = SPRITE_SIZE(16x16), .priority = 2};
static const struct OamData sOam_16x32 = {.shape = SPRITE_SHAPE(16x32), .size = SPRITE_SIZE(16x32), .priority = 2};
static const struct OamData sOam_32x8 = {.shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .priority = 2};
static const struct OamData sOam_8x8 = {.shape = SPRITE_SHAPE(8x8), .size = SPRITE_SIZE(8x8), .priority = 1};

#define FRAME_ANIM(name, tile) static const union AnimCmd name[] = {ANIMCMD_FRAME(tile, 1), ANIMCMD_END}
FRAME_ANIM(sAnim_Tile0, 0);
FRAME_ANIM(sAnim_Tile1, 1);
FRAME_ANIM(sAnim_Tile2, 2);
FRAME_ANIM(sAnim_Tile4, 4);
FRAME_ANIM(sAnim_Tile8, 8);
FRAME_ANIM(sAnim_Tile16, 16);
FRAME_ANIM(sAnim_Tile32, 32);
FRAME_ANIM(sAnim_Tile48, 48);
static const union AnimCmd sAnim_KnockDown[] = {ANIMCMD_FRAME(16, 5), ANIMCMD_FRAME(32, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Spark[] = {ANIMCMD_FRAME(0, 4), ANIMCMD_FRAME(4, 5), ANIMCMD_FRAME(8, 5), ANIMCMD_END};
static const union AnimCmd *const sAnims_Single[] = {sAnim_Tile0};
static const union AnimCmd *const sAnims_Hurdle[] = {sAnim_Tile0, sAnim_KnockDown};
static const union AnimCmd *const sAnims_Button[] = {sAnim_Tile0, sAnim_Tile4};
static const union AnimCmd *const sAnims_Place[] = {sAnim_Tile0, sAnim_Tile4, sAnim_Tile8};
static const union AnimCmd *const sAnims_Marker[] = {sAnim_Tile0, sAnim_Tile1, sAnim_Tile2};
static const union AnimCmd *const sAnims_Wind[] = {sAnim_Tile0, sAnim_Tile16, sAnim_Tile32, sAnim_Tile48};
static const union AnimCmd *const sAnims_Spark[] = {sAnim_Spark};

#define OBJECT_TEMPLATE(name, tag, oamData, animTable) \
    static const struct SpriteTemplate name = {.tileTag = tag, .paletteTag = TAG_OBJECTS, .oam = &oamData, \
        .anims = animTable, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy}
OBJECT_TEMPLATE(sHurdleTemplate, TAG_HURDLE, sOam_32x32, sAnims_Hurdle);
OBJECT_TEMPLATE(sButtonTemplate, TAG_BUTTON, sOam_16x16, sAnims_Button);
OBJECT_TEMPLATE(sPointerTemplate, TAG_POINTER, sOam_8x8, sAnims_Single);
OBJECT_TEMPLATE(sPlaceTemplate, TAG_PLACE, sOam_16x16, sAnims_Place);
OBJECT_TEMPLATE(sMarkerTemplate, TAG_MARKER, sOam_8x8, sAnims_Marker);
OBJECT_TEMPLATE(sWindTemplate, TAG_WIND, sOam_32x32, sAnims_Wind);
OBJECT_TEMPLATE(sShadowTemplate, TAG_SHADOW, sOam_32x8, sAnims_Single);
OBJECT_TEMPLATE(sSparkTemplate, TAG_SPARK, sOam_16x16, sAnims_Spark);
OBJECT_TEMPLATE(sFinishTemplate, TAG_FINISH, sOam_16x32, sAnims_Single);

// Entry

static bool32 CanRun(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES) && !GetMonData(mon, MON_DATA_IS_EGG);
}

void Pokeathlon_ScrHurdleDash(struct ScriptContext *ctx)
{
    CleanupOverworldWindowsAndTilemaps();
    SetMainCallback2(CB2_InitHurdleDash);
}

// Rules

static u8 StatToStars(u32 value, u32 first, u32 step)
{
    return value < first ? 1 : min(5, 2 + (value - first) / step);
}

// The games of this generation have no Pokéathlon stats for every species, so they come from
// the battle ones: speed, speed and lightness for the jump, and the mean of both specials.
static void SetRunnerSpecies(struct Runner *runner, enum Species species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];
    u32 weight = min(info->weight / 20, 60); // hectograms

    runner->species = species;
    runner->speedStat = StatToStars(info->baseSpeed, 40, 25);
    runner->jumpStat = StatToStars(info->baseSpeed / 2 + 60 - weight, 45, 17);
    runner->skillStat = StatToStars((info->baseSpAttack + info->baseSpDefense) / 2, 45, 18);
}

static s32 GetTargetSpeed(const struct Runner *runner)
{
    if (runner->stun)
        return FP * 3 / 4;
    return FP * 182 / 100 + runner->speedStat * 22 + runner->boost * BOOST_STEP;
}

static bool32 TryJump(struct Runner *runner)
{
    if (runner->airTotal || runner->stun || runner->finishFrame)
        return FALSE;
    runner->airTotal = 26 + runner->jumpStat * 2;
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
        runner->aiLead = 29 + runner->jumpStat * 2 + Random() % 6; // lands right in front of it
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

enum { STEP_NOTHING, STEP_PERFECT, STEP_CLEAR, STEP_CRASH, STEP_FINISH };

static u32 StepRunner(struct Runner *runner)
{
    s32 target = GetTargetSpeed(runner);
    s32 accel = 4 + runner->skillStat * 2;
    u32 result = STEP_NOTHING;

    if (runner->finishFrame)
    {
        runner->pos += runner->speed;
        runner->airTotal = 0;
        return STEP_NOTHING;
    }

    if (runner->speed < target)
        runner->speed = min(target, runner->speed + accel);
    else
        runner->speed = target;
    runner->pos += runner->speed;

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
    if (runner->pos >= GOAL * FP || sRace->frame >= MAX_FRAMES)
    {
        runner->finishFrame = sRace->frame;
        result = STEP_FINISH;
    }
    return result;
}

static bool32 StepRivals(void)
{
    bool32 running = FALSE;

    for (u32 i = PLAYER + 1; i < RUNNERS; i++)
    {
        struct Runner *runner = &sRace->runners[i];
        u32 jump = runner->jump;

        if (runner->aiLead && jump < sRace->jumps
         && runner->pos + runner->speed * runner->aiLead >= sRace->hurdleX[jump] * FP
         && TryJump(runner))
            runner->aiLead = 0;
        StepRunner(runner);
        if (runner->jump != jump)
            PlanRivalJump(runner);
        running |= !runner->finishFrame;
    }
    return running;
}

static void SetUpRunners(void)
{
    u32 lane = Random() % RUNNERS, step = 1 + Random() % 2;
    u32 rival = Random() % ARRAY_COUNT(sLevels[0].species);

    sRace->jumps = sLevels[sRace->level].jumps;
    u32 gap = (GOAL - LAST_STRETCH - FIRST_HURDLE) / sRace->jumps;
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
    for (u32 i = 0; i < RUNNERS; i++)
    {
        struct Runner *runner = &sRace->runners[i];
        runner->lane = (lane + i * step) % RUNNERS;
        if (i == PLAYER)
            continue;
        SetRunnerSpecies(runner, sLevels[sRace->level].species[rival]);
        rival = (rival + 1 + Random() % (ARRAY_COUNT(sLevels[0].species) - 1)) % ARRAY_COUNT(sLevels[0].species);
        PlanRivalJump(runner);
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
        if (i == PLAYER)
            sRace->result = place;
    }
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

static void DrawStat(u32 x, u32 y, const u8 *label, u32 stars)
{
    Print(WIN_PANEL, FONT_SMALL_NARROW, x, y, sColor_White, label);
    for (u32 i = 0; i < 5; i++)
        FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(i < stars ? 4 : 5), x + i * 7, y + 14, 6, 4);
}

static struct Pokemon *GetChosenMon(void)
{
    return &gParties[B_TRAINER_PLAYER][sRace->partySlot];
}

static void DrawChoice(void)
{
    const struct Runner *runner = &sRace->runners[PLAYER];

    FillWindowPixelBuffer(WIN_PANEL, PIXEL_FILL(1));
    Print(WIN_PANEL, FONT_SMALL, 6, 0, sColor_White, sText_Choose);
    for (u32 i = 0, y = 13; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (!CanRun(mon))
            continue;
        if (i == sRace->partySlot)
            FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(4), 7, y + 5, 4, 4);
        GetMonData(mon, MON_DATA_NICKNAME, gStringVar1);
        StringGet_Nickname(gStringVar1);
        Print(WIN_PANEL, FONT_SMALL, 16, y, i == sRace->partySlot ? sColor_Yellow : sColor_White, gStringVar1);
        y += 12;
    }
    DrawStat(6, 88, sText_Speed, runner->speedStat);
    DrawStat(55, 88, sText_Jump, runner->jumpStat);
    DrawStat(104, 88, sText_Skill, runner->skillStat);
    ShowPanel();
}

static void DrawCount(u32 y, const u8 *text, u32 count)
{
    ConvertIntToDecimalStringN(gStringVar1, count, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders(gStringVar4, text);
    Print(WIN_PANEL, FONT_SMALL, 6, y, sColor_White, gStringVar4);
}

static void DrawResults(void)
{
    FillWindowPixelBuffer(WIN_PANEL, PIXEL_FILL(1));
    Print(WIN_PANEL, FONT_SMALL, 6, 2, sColor_White, sText_Results);
    for (u32 place = 0; place < RUNNERS; place++)
    {
        const struct Runner *runner = &sRace->runners[sRace->order[place]];
        bool32 player = sRace->order[place] == PLAYER;
        const u8 *color = player ? sColor_Yellow : sColor_White;
        u32 y = 19 + place * 15;

        ConvertIntToDecimalStringN(gStringVar1, place + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringExpandPlaceholders(gStringVar4, sText_Place);
        Print(WIN_PANEL, FONT_SMALL, 6, y, color, gStringVar4);
        StringCopy(gStringVar4, GetSpeciesName(runner->species));
        if (player)
        {
            GetMonData(GetChosenMon(), MON_DATA_NICKNAME, gStringVar4);
            StringGet_Nickname(gStringVar4);
        }
        Print(WIN_PANEL, FONT_SMALL, 24, y, color, gStringVar4);
        BufferSeconds(gStringVar4, runner->finishFrame);
        PrintRight(WIN_PANEL, FONT_SMALL, 146, y, color, gStringVar4);
    }
    FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(5), 6, 68, 140, 1);
    DrawCount(74, sText_Perfects, sRace->runners[PLAYER].perfects);
    DrawCount(89, sText_Crashes, sRace->runners[PLAYER].crashes);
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

static void ChooseMon(u32 slot)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];
    u32 graphicsId = GetMonData(mon, MON_DATA_SPECIES) | OBJ_EVENT_MON;

    if (IsMonShiny(mon))
        graphicsId |= OBJ_EVENT_MON_SHINY;
    if (GetMonGender(mon) == MON_FEMALE)
        graphicsId |= OBJ_EVENT_MON_FEMALE;
    if (sRace->monSprites[PLAYER] != SPRITE_NONE)
    {
        u32 palette = gSprites[sRace->monSprites[PLAYER]].oam.paletteNum;
        DestroySprite(&gSprites[sRace->monSprites[PLAYER]]);
        FieldEffectFreePaletteIfUnused(palette);
    }
    sRace->partySlot = slot;
    SetRunnerSpecies(&sRace->runners[PLAYER], GetMonData(mon, MON_DATA_SPECIES));
    CreateMonSprite(PLAYER, graphicsId);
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
        if (i != PLAYER)
            CreateMonSprite(i, sRace->runners[i].species | OBJ_EVENT_MON);
        sRace->shadowSprites[i] = CreateSprite(&sShadowTemplate, RUNNER_X, ground, depth + 7);
        sRace->windSprites[i] = CreateSprite(&sWindTemplate, RUNNER_X - 30, ground - 16, depth + 6);
        sRace->sparkSprites[i] = CreateSprite(&sSparkTemplate, RUNNER_X + 14, ground - 8, depth);
        gSprites[sRace->windSprites[i]].invisible = TRUE;
        gSprites[sRace->sparkSprites[i]].invisible = TRUE;
        for (u32 j = 0; j < 4; j++)
            sRace->hurdleSprites[lane][j / 2][j % 2] = CreateSprite(&sHurdleTemplate, -32, ground - 13, depth + 4);
        sRace->placeSprites[i] = CreateSprite(&sPlaceTemplate, DISPLAY_WIDTH - 12, ground - 20, 0);
        gSprites[sRace->placeSprites[i]].oam.priority = 1;
        gSprites[sRace->placeSprites[i]].invisible = TRUE;
        sRace->finishSprites[lane] = CreateSprite(&sFinishTemplate, -32, ground - 13, depth + 5);
        sRace->markerSprites[i] = CreateSprite(&sMarkerTemplate, BAR_LEFT, 8, i);
        StartSpriteAnim(&gSprites[sRace->markerSprites[i]], i);
    }
    u32 ground = GetLaneGround(sRace->runners[PLAYER].lane);
    sRace->buttonSprite = CreateSprite(&sButtonTemplate, 12, ground - 15, 0);
    sRace->pointerSprite = CreateSprite(&sPointerTemplate, RUNNER_X, ground - 36, 0);

    u32 slot = min(gSpecialVar_0x8005, PARTY_SIZE - 1);
    for (u32 i = 0; i < PARTY_SIZE && !CanRun(&gParties[B_TRAINER_PLAYER][slot]); i++)
        slot = (slot + 1) % PARTY_SIZE;
    ChooseMon(slot);
}

// Each lane follows its runner and stops at the finish line, so the runner leaves the screen.
static s32 GetCamera(const struct Runner *runner)
{
    return min(runner->pos / FP, GOAL - 90);
}

static void DrawHurdles(const struct Runner *runner)
{
    u32 lane = runner->lane;
    s32 origin = RUNNER_X + HIT_X - GetCamera(runner);

    for (u32 i = 0; i < 4; i++)
        gSprites[sRace->hurdleSprites[lane][i / 2][i % 2]].invisible = TRUE;
    gSprites[sRace->finishSprites[lane]].x = min(GOAL + origin, DISPLAY_WIDTH + 32);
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

static void DrawRunners(void)
{
    if (sRace->state == STATE_RACE && sRace->frame % 8 == 0)
        RankRunners();
    for (u32 i = 0; i < RUNNERS; i++)
    {
        const struct Runner *runner = &sRace->runners[i];
        struct Sprite *mon = &gSprites[sRace->monSprites[i]];
        struct Sprite *shadow = &gSprites[sRace->shadowSprites[i]];
        struct Sprite *wind = &gSprites[sRace->windSprites[i]];
        struct Sprite *spark = &gSprites[sRace->sparkSprites[i]];
        s32 height = 0, x = runner->pos / FP - GetCamera(runner);
        bool32 hidden = x > DISPLAY_WIDTH - RUNNER_X + 32;
        u32 anim = ANIM_STD_FACE_EAST;

        if (runner->airTotal)
            height = 4 * JUMP_HEIGHT * runner->airAge * (runner->airTotal - runner->airAge) / (runner->airTotal * runner->airTotal);
        if (sRace->state == STATE_RACE)
            anim = runner->stun ? ANIM_STD_GO_EAST : ANIM_STD_GO_FAST_EAST;
        if (mon->animNum != anim)
            StartSpriteAnim(mon, anim);
        if (hidden)
            x = 0;
        mon->x2 = shadow->x2 = wind->x2 = spark->x2 = x;
        mon->y2 = wind->y2 = -height;
        mon->invisible = hidden || (runner->stun & 4);
        shadow->invisible = hidden;
        wind->invisible = hidden || runner->boost == 0 || (sRace->frame & 2);
        if (runner->boost && wind->animNum != runner->boost - 1)
            StartSpriteAnim(wind, runner->boost - 1);
        if (hidden || spark->animEnded)
            spark->invisible = TRUE;
        DrawHurdles(runner);
        gSprites[sRace->markerSprites[i]].x = BAR_LEFT + min(runner->pos / FP, GOAL) * BAR_WIDTH / GOAL;
        if (i == PLAYER)
        {
            struct Sprite *pointer = &gSprites[sRace->pointerSprite];
            pointer->x2 = x;
            pointer->y2 = -height - (mon->oam.size == SPRITE_SIZE(64x64) && mon->oam.shape == SPRITE_SHAPE(64x64) ? 12 : 0);
            pointer->invisible = hidden;
        }
    }
    if (sRace->buttonTimer && --sRace->buttonTimer == 0)
        StartSpriteAnim(&gSprites[sRace->buttonSprite], 0);
    for (u32 place = 0; place < RUNNERS; place++)
    {
        struct Sprite *sprite = &gSprites[sRace->placeSprites[sRace->order[place]]];
        sprite->invisible = sRace->state != STATE_RACE || sRace->frame < 60;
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
            buffer[y] = GetCamera(&sRace->runners[PLAYER]) / 3;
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

static void CB2_HurdleDash(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    RunTextPrinters();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void CB2_InitHurdleDash(void)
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
        sRace->level = min(gSpecialVar_Result, ARRAY_COUNT(sLevels) - 1);
        SetUpRunners();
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
        DecompressAndCopyTileDataToVram(1, sTrack_Gfx, 0, 0, 0);
        CopyToBgTilemapBuffer(1, sTrack_Tilemap, BG_SCREEN_SIZE, 0);
        FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, 32, 32);
        LoadPalette(sTrack_Pal, BG_PLTT_ID(1), PLTT_SIZE_4BPP);
        LoadPalette(sText_Pal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        gMain.state++;
        break;
    case 2:
        if (FreeTempTileDataBuffersIfPossible())
            break;
        for (u32 i = 0; i < ARRAY_COUNT(sSpriteSheets); i++)
            LoadCompressedSpriteSheet(&sSpriteSheets[i]);
        LoadSpritePalette(&sSpritePalette);
        CreateSprites();
        PutWindowTilemap(WIN_CLOCK);
        DrawClock();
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
        CreateTask(Task_HurdleDash, 0);
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetGpuReg(REG_OFFSET_BLDCNT, 0);
        SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
        ShowBg(0);
        ShowBg(1);
        SetVBlankCallback(VBlankCB_HurdleDash);
        SetMainCallback2(CB2_HurdleDash);
        PlayNewMapMusic(MUS_HG_BUG_CATCHING_CONTEST);
        break;
    }
}

static void EndHurdleDash(void)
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

// Returns FALSE once the player has left the screen after the finish line.
static bool32 StepPlayer(void)
{
    struct Runner *runner = &sRace->runners[PLAYER];
    struct Sprite *spark = &gSprites[sRace->sparkSprites[PLAYER]];
    u32 boost = runner->boost;

    if (JOY_NEW(A_BUTTON))
    {
        sRace->buttonTimer = 8;
        StartSpriteAnim(&gSprites[sRace->buttonSprite], 1);
        if (TryJump(runner))
            PlaySE(SE_LEDGE);
    }
    switch (StepRunner(runner))
    {
    case STEP_PERFECT:
        PlaySE(runner->boost == MAX_BOOST && boost < MAX_BOOST ? SE_SUCCESS : SE_PIN);
        spark->invisible = FALSE;
        StartSpriteAnim(spark, 0);
        break;
    case STEP_CRASH:
        PlaySE(SE_WALL_HIT);
        break;
    case STEP_FINISH:
        PlaySE(SE_DING_DONG);
        break;
    }
    return !runner->finishFrame || runner->pos / FP < GOAL + 200;
}

static void StartFadeOut(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    sRace->state = STATE_FADE_OUT;
}

static void Task_HurdleDash(u8 taskId)
{
    switch (sRace->state)
    {
    case STATE_FADE_IN:
        if (!gPaletteFade.active)
            sRace->state = STATE_CHOOSE;
        break;
    case STATE_CHOOSE:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            HidePanel();
            StartMinigameCountdown(TAG_COUNTDOWN, TAG_COUNTDOWN, 120, 88, 0);
            sRace->state = STATE_COUNTDOWN;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            sRace->result = HURDLE_DASH_CANCELLED;
            StartFadeOut();
        }
        else if (JOY_REPEAT(DPAD_UP | DPAD_DOWN) && MoveChoice(JOY_REPEAT(DPAD_UP) ? -1 : 1))
        {
            PlaySE(SE_SELECT);
            DrawChoice();
        }
        break;
    case STATE_COUNTDOWN:
        if (!IsMinigameCountdownRunning())
            sRace->state = STATE_RACE;
        break;
    case STATE_RACE:
        sRace->frame++;
        StepRivals();
        if (!StepPlayer())
            sRace->state = STATE_WAIT_RIVALS;
        if (sRace->frame % 6 == 0 && sRace->state == STATE_RACE)
            DrawClock();
        break;
    case STATE_WAIT_RIVALS:
        // Whoever is left finishes off screen, by the same rules.
        do
            sRace->frame++;
        while (StepRivals());
        RankRunners();
        DrawResults();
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
            EndHurdleDash();
        }
        return;
    }
    DrawRunners();
    DrawTrack();
}
