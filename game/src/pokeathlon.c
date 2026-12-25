#include "global.h"
#include "bg.h"
#include "decompress.h"
#include "event_data.h"
#include "event_object_movement.h"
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
    Hurdle Dash, after the HeartGold/SoulSilver Pokéathlon.

    Three Pokémon per team run on their own, one per lane, and the player presses Up, Right or
    Down to make the one in that lane jump. A jump right before the hurdle gives a boost that
    stacks up to four times and is lost on a crash. The lowest sum of the three times wins.

    The twelve runners follow the same rules. Only the player's three are drawn; the rival teams
    are the markers on the progress bar.
*/

#define LANES         3
#define TEAMS         4
#define PLAYER_TEAM   0
#define HURDLES       15
#define FP            256 // speeds and positions are Q24.8 pixels

#define FIRST_HURDLE  300
#define HURDLE_GAP    320 // plus up to HURDLE_JITTER
#define HURDLE_JITTER 47
#define GOAL          (FIRST_HURDLE + HURDLES * HURDLE_GAP + 60)

#define MAX_BOOST     4
#define BOOST_STEP    82  // 0.32 px per frame
#define PERFECT_AGE   11  // frames in the air at the hurdle that still count as a perfect jump
#define LANDING       3   // frames before touching the ground that are too low to clear it
#define STUN_FRAMES   36
#define MAX_FRAMES    (90 * 60)

#define LANE_TOP      46
#define LANE_HEIGHT   38
#define RUNNER_X      56  // screen x of the runner's centre
#define HIT_X         10  // the hurdle is crossed this far ahead of the centre
#define JUMP_HEIGHT   22

#define BAR_LEFT      62
#define BAR_WIDTH     168

enum { TAG_HURDLE = 0x5400, TAG_ARROW, TAG_MARKER, TAG_WIND, TAG_SHADOW, TAG_SPARK, TAG_FINISH, TAG_COUNTDOWN, TAG_OBJECTS };
enum { WIN_CLOCK, WIN_PANEL, WIN_COUNT };
enum { STATE_FADE_IN, STATE_INTRO, STATE_COUNTDOWN, STATE_RACE, STATE_WAIT_RIVALS, STATE_RESULTS, STATE_FADE_OUT };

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
    u8 hurdle;       // next one
    u8 crashes;
    u8 aiLead;       // rivals: frames before the hurdle at which they jump, 0 = they miss it
};

struct HurdleDash
{
    struct Runner runners[TEAMS][LANES];
    u16 hurdleX[LANES][HURDLES];
    u16 knocked[LANES];      // player's lanes, one bit per hurdle
    u16 frame;
    u8 state;
    u8 level;
    u8 place;
    u16 total[TEAMS];
    u8 order[TEAMS];
    u8 monSprites[LANES];
    u8 shadowSprites[LANES];
    u8 windSprites[LANES];
    u8 sparkSprites[LANES];
    u8 arrowSprites[LANES];
    u8 arrowTimer[LANES];
    u8 hurdleSprites[LANES];
    u8 finishSprites[LANES];
    u8 markerSprites[TEAMS];
    u8 bg0Tilemap[BG_SCREEN_SIZE];
    u8 bg1Tilemap[BG_SCREEN_SIZE];
};

static EWRAM_DATA struct HurdleDash *sRace = NULL;

static void CB2_InitHurdleDash(void);
static void CB2_HurdleDash(void);
static void Task_HurdleDash(u8 taskId);

static const u32 sTrack_Gfx[] = INCGFX_U32("graphics/pokeathlon/track.png", ".4bpp.smol");
static const u16 sTrack_Pal[] = INCGFX_U16("graphics/pokeathlon/track.png", ".gbapal");
static const u16 sTrack_Tilemap[] = INCBIN_U16("graphics/pokeathlon/track.bin");
static const u32 sHurdle_Gfx[] = INCGFX_U32("graphics/pokeathlon/hurdle.png", ".4bpp.smol");
static const u32 sArrows_Gfx[] = INCGFX_U32("graphics/pokeathlon/arrows.png", ".4bpp.smol");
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
static const u8 sText_PressA[] = _("Press A");
static const u8 sText_Results[] = _("Results");
static const u8 sText_YourTimes[] = _("Your times");
static const u8 sText_Crashes[] = _("Hurdles hit: {STR_VAR_1}");
static const u8 sText_Seconds[] = _("{STR_VAR_1}.{STR_VAR_2}");
static const u8 sText_Place[] = _("{STR_VAR_1}.");
static const u8 sText_TeamBlue[] = _("Blue Team");
static const u8 sText_TeamGreen[] = _("Green Team");
static const u8 sText_TeamYellow[] = _("Yellow Team");
static const u8 *const sTeamNames[TEAMS] = {NULL, sText_TeamBlue, sText_TeamGreen, sText_TeamYellow};

static const u16 sKeys[LANES] = {DPAD_UP, DPAD_RIGHT, DPAD_DOWN};

// Per level: chance of a perfect jump, chance of missing it (percent), and base stat.
static const u8 sRivals[][3] = {{36, 13, 2}, {64, 8, 3}, {80, 4, 4}};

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
    {sArrows_Gfx, 6 * 0x80, TAG_ARROW},
    {sMarkers_Gfx, 4 * 0x20, TAG_MARKER},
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
FRAME_ANIM(sAnim_Tile3, 3);
FRAME_ANIM(sAnim_Tile4, 4);
FRAME_ANIM(sAnim_Tile8, 8);
FRAME_ANIM(sAnim_Tile12, 12);
FRAME_ANIM(sAnim_Tile16, 16);
FRAME_ANIM(sAnim_Tile20, 20);
FRAME_ANIM(sAnim_Tile32, 32);
FRAME_ANIM(sAnim_Tile48, 48);
static const union AnimCmd sAnim_KnockDown[] = {ANIMCMD_FRAME(16, 5), ANIMCMD_FRAME(32, 1), ANIMCMD_END};
static const union AnimCmd sAnim_Spark[] = {ANIMCMD_FRAME(0, 4), ANIMCMD_FRAME(4, 5), ANIMCMD_FRAME(8, 5), ANIMCMD_END};
static const union AnimCmd *const sAnims_Single[] = {sAnim_Tile0};
static const union AnimCmd *const sAnims_Hurdle[] = {sAnim_Tile0, sAnim_KnockDown};
static const union AnimCmd *const sAnims_Arrow[] = {sAnim_Tile0, sAnim_Tile4, sAnim_Tile8, sAnim_Tile12, sAnim_Tile16, sAnim_Tile20};
static const union AnimCmd *const sAnims_Marker[] = {sAnim_Tile0, sAnim_Tile1, sAnim_Tile2, sAnim_Tile3};
static const union AnimCmd *const sAnims_Wind[] = {sAnim_Tile0, sAnim_Tile16, sAnim_Tile32, sAnim_Tile48};
static const union AnimCmd *const sAnims_Spark[] = {sAnim_Spark};

#define OBJECT_TEMPLATE(name, tag, oamData, animTable) \
    static const struct SpriteTemplate name = {.tileTag = tag, .paletteTag = TAG_OBJECTS, .oam = &oamData, \
        .anims = animTable, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy}
OBJECT_TEMPLATE(sHurdleTemplate, TAG_HURDLE, sOam_32x32, sAnims_Hurdle);
OBJECT_TEMPLATE(sArrowTemplate, TAG_ARROW, sOam_16x16, sAnims_Arrow);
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

void Pokeathlon_ScrCanEnter(struct ScriptContext *ctx)
{
    u32 count = 0;

    for (u32 i = 0; i < PARTY_SIZE; i++)
        count += CanRun(&gParties[B_TRAINER_PLAYER][i]);
    gSpecialVar_Result = count >= LANES;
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
static void SetPlayerRunner(struct Runner *runner, enum Species species)
{
    const struct SpeciesInfo *info = &gSpeciesInfo[species];
    u32 weight = min(info->weight / 20, 60); // hectograms

    runner->speedStat = StatToStars(info->baseSpeed, 40, 25);
    runner->jumpStat = StatToStars(info->baseSpeed / 2 + 60 - weight, 45, 17);
    runner->skillStat = StatToStars((info->baseSpAttack + info->baseSpDefense) / 2, 45, 18);
}

static s32 GetTargetSpeed(const struct Runner *runner)
{
    if (runner->stun)
        return FP * 3 / 4;
    return FP * 170 / 100 + runner->speedStat * 30 + runner->boost * BOOST_STEP;
}

static bool32 TryJump(struct Runner *runner)
{
    if (runner->airTotal || runner->stun || runner->finishFrame)
        return FALSE;
    runner->airTotal = 26 + runner->jumpStat * 2;
    runner->airAge = 0;
    return TRUE;
}

static void PlanRivalJump(struct Runner *runner)
{
    u32 roll = Random() % 100;

    if (roll < sRivals[sRace->level][0])
        runner->aiLead = 5 + Random() % 5;
    else if (roll >= 100 - sRivals[sRace->level][1])
        runner->aiLead = 0;
    else
        runner->aiLead = 14 + Random() % 8;
}

enum { STEP_NOTHING, STEP_PERFECT, STEP_CLEAR, STEP_CRASH, STEP_FINISH };

static u32 StepRunner(struct Runner *runner, u32 lane)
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

    if (runner->hurdle < HURDLES && runner->pos >= sRace->hurdleX[lane][runner->hurdle] * FP)
    {
        runner->hurdle++;
        if (runner->airTotal && runner->airTotal - runner->airAge > LANDING)
        {
            if (runner->airAge <= PERFECT_AGE)
            {
                runner->boost = min(MAX_BOOST, runner->boost + 1);
                result = STEP_PERFECT;
            }
            else
            {
                result = STEP_CLEAR;
            }
        }
        else
        {
            runner->airTotal = 0;
            runner->boost = 0;
            runner->stun = STUN_FRAMES;
            runner->speed = FP / 2;
            runner->crashes++;
            result = STEP_CRASH;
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

static void StepRival(struct Runner *runner, u32 lane)
{
    u32 hurdle = runner->hurdle;

    if (runner->aiLead && hurdle < HURDLES
     && runner->pos + runner->speed * runner->aiLead >= sRace->hurdleX[lane][hurdle] * FP)
        TryJump(runner);
    StepRunner(runner, lane);
    if (runner->hurdle != hurdle)
        PlanRivalJump(runner);
}

static bool32 StepRivals(void)
{
    bool32 running = FALSE;

    for (u32 team = PLAYER_TEAM + 1; team < TEAMS; team++)
    {
        for (u32 lane = 0; lane < LANES; lane++)
        {
            struct Runner *runner = &sRace->runners[team][lane];
            if (!runner->finishFrame)
            {
                StepRival(runner, lane);
                running |= !runner->finishFrame;
            }
        }
    }
    return running;
}

static void SetUpRunners(void)
{
    u32 lane = 0;

    for (u32 i = 0; i < PARTY_SIZE && lane < LANES; i++)
        if (CanRun(&gParties[B_TRAINER_PLAYER][i]))
            SetPlayerRunner(&sRace->runners[PLAYER_TEAM][lane++], GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES));

    for (lane = 0; lane < LANES; lane++)
    {
        for (u32 i = 0; i < HURDLES; i++)
            sRace->hurdleX[lane][i] = FIRST_HURDLE + i * HURDLE_GAP + lane * 24 + Random() % (HURDLE_JITTER + 1);
        for (u32 team = PLAYER_TEAM + 1; team < TEAMS; team++)
        {
            struct Runner *runner = &sRace->runners[team][lane];
            u32 stat = sRivals[sRace->level][2];
            runner->speedStat = stat - 1 + Random() % 3;
            runner->jumpStat = stat - 1 + Random() % 3;
            runner->skillStat = stat - 1 + Random() % 3;
            PlanRivalJump(runner);
        }
    }
}

static void RankTeams(void)
{
    for (u32 team = 0; team < TEAMS; team++)
    {
        sRace->total[team] = 0;
        for (u32 lane = 0; lane < LANES; lane++)
            sRace->total[team] += sRace->runners[team][lane].finishFrame;
    }
    for (u32 team = 0; team < TEAMS; team++)
    {
        u32 place = 0;
        for (u32 other = 0; other < TEAMS; other++)
            if (sRace->total[other] < sRace->total[team] || (sRace->total[other] == sRace->total[team] && other < team))
                place++;
        sRace->order[place] = team;
        if (team == PLAYER_TEAM)
            sRace->place = place;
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

static void DrawIntro(void)
{
    u32 lane = 0;

    FillWindowPixelBuffer(WIN_PANEL, PIXEL_FILL(1));
    for (u32 i = 0; i < PARTY_SIZE && lane < LANES; i++)
    {
        const struct Runner *runner = &sRace->runners[PLAYER_TEAM][lane];
        if (!CanRun(&gParties[B_TRAINER_PLAYER][i]))
            continue;
        GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_NICKNAME, gStringVar1);
        StringGet_Nickname(gStringVar1);
        Print(WIN_PANEL, FONT_SMALL, 6, lane * LANE_HEIGHT, sColor_Yellow, gStringVar1);
        DrawStat(6, lane * LANE_HEIGHT + 12, sText_Speed, runner->speedStat);
        DrawStat(55, lane * LANE_HEIGHT + 12, sText_Jump, runner->jumpStat);
        DrawStat(104, lane * LANE_HEIGHT + 12, sText_Skill, runner->skillStat);
        lane++;
    }
    PrintRight(WIN_PANEL, FONT_SMALL, 146, 0, sColor_White, sText_PressA);
    ShowPanel();
}

static void DrawResults(void)
{
    FillWindowPixelBuffer(WIN_PANEL, PIXEL_FILL(1));
    Print(WIN_PANEL, FONT_SMALL, 6, 0, sColor_Yellow, sText_Results);
    for (u32 place = 0; place < TEAMS; place++)
    {
        u32 team = sRace->order[place];
        const u8 *color = team == PLAYER_TEAM ? sColor_Yellow : sColor_White;
        u32 y = 13 + place * 13;

        ConvertIntToDecimalStringN(gStringVar1, place + 1, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringExpandPlaceholders(gStringVar4, sText_Place);
        Print(WIN_PANEL, FONT_SMALL, 6, y, color, gStringVar4);
        Print(WIN_PANEL, FONT_SMALL, 24, y, color, team == PLAYER_TEAM ? gSaveBlock2Ptr->playerName : sTeamNames[team]);
        BufferSeconds(gStringVar4, sRace->total[team]);
        PrintRight(WIN_PANEL, FONT_SMALL, 146, y, color, gStringVar4);
    }
    FillWindowPixelRect(WIN_PANEL, PIXEL_FILL(5), 6, 68, 140, 1);
    Print(WIN_PANEL, FONT_SMALL, 6, 70, sColor_White, sText_YourTimes);
    u32 crashes = 0;
    for (u32 lane = 0; lane < LANES; lane++)
    {
        BufferSeconds(gStringVar4, sRace->runners[PLAYER_TEAM][lane].finishFrame);
        Print(WIN_PANEL, FONT_SMALL, 6 + lane * 48, 83, sColor_White, gStringVar4);
        crashes += sRace->runners[PLAYER_TEAM][lane].crashes;
    }
    ConvertIntToDecimalStringN(gStringVar1, crashes, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringExpandPlaceholders(gStringVar4, sText_Crashes);
    Print(WIN_PANEL, FONT_SMALL, 6, 96, sColor_White, gStringVar4);
    ShowPanel();
}

static u32 GetLaneGround(u32 lane)
{
    return LANE_TOP + lane * LANE_HEIGHT + 34;
}

static void CreateSprites(void)
{
    u32 lane = 0;

    for (u32 i = 0; i < PARTY_SIZE && lane < LANES; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 ground = GetLaneGround(lane), depth = (LANES - 1 - lane) * 8;

        if (!CanRun(mon))
            continue;
        u32 graphicsId = GetMonData(mon, MON_DATA_SPECIES) | OBJ_EVENT_MON;
        if (IsMonShiny(mon))
            graphicsId |= OBJ_EVENT_MON_SHINY;
        if (GetMonGender(mon) == MON_FEMALE)
            graphicsId |= OBJ_EVENT_MON_FEMALE;
        u32 spriteId = CreateObjectGraphicsSprite(graphicsId, SpriteCallbackDummy, RUNNER_X, 0, depth + 2);
        gSprites[spriteId].y = ground - GetObjectEventGraphicsInfo(graphicsId)->height / 2;
        gSprites[spriteId].oam.priority = 2;
        gSprites[spriteId].coordOffsetEnabled = FALSE;
        StartSpriteAnim(&gSprites[spriteId], ANIM_STD_FACE_EAST);
        sRace->monSprites[lane] = spriteId;

        sRace->shadowSprites[lane] = CreateSprite(&sShadowTemplate, RUNNER_X, ground, depth + 7);
        sRace->windSprites[lane] = CreateSprite(&sWindTemplate, RUNNER_X - 30, ground - 16, depth + 6);
        sRace->sparkSprites[lane] = CreateSprite(&sSparkTemplate, RUNNER_X + 14, ground - 8, depth);
        sRace->hurdleSprites[lane] = CreateSprite(&sHurdleTemplate, -32, ground - 13, depth + 4);
        sRace->finishSprites[lane] = CreateSprite(&sFinishTemplate, -32, ground - 13, depth + 5);
        sRace->arrowSprites[lane] = CreateSprite(&sArrowTemplate, 10, ground - 15, depth + 1);
        StartSpriteAnim(&gSprites[sRace->arrowSprites[lane]], lane);
        gSprites[sRace->windSprites[lane]].invisible = TRUE;
        gSprites[sRace->sparkSprites[lane]].invisible = TRUE;
        lane++;
    }
    for (u32 team = 0; team < TEAMS; team++)
    {
        sRace->markerSprites[team] = CreateSprite(&sMarkerTemplate, BAR_LEFT, 8, team);
        StartSpriteAnim(&gSprites[sRace->markerSprites[team]], team);
    }
}

static s32 GetCamera(u32 lane)
{
    return min(sRace->runners[PLAYER_TEAM][lane].pos / FP, GOAL - 90);
}

// The nearest hurdle still on screen, including the one just crossed.
static void DrawHurdle(u32 lane)
{
    struct Sprite *sprite = &gSprites[sRace->hurdleSprites[lane]];
    s32 camera = GetCamera(lane);

    sprite->invisible = TRUE;
    for (u32 i = 0; i < HURDLES; i++)
    {
        s32 x = sRace->hurdleX[lane][i] - camera + RUNNER_X + HIT_X;
        if (x < -16)
            continue;
        if (x < DISPLAY_WIDTH + 16)
        {
            u32 anim = (sRace->knocked[lane] >> i) & 1;
            sprite->x = x;
            sprite->invisible = FALSE;
            if (sprite->animNum != anim)
                StartSpriteAnim(sprite, anim);
        }
        break;
    }
    gSprites[sRace->finishSprites[lane]].x = min(GOAL - camera + RUNNER_X + HIT_X, DISPLAY_WIDTH + 32);
}

static void DrawRunners(void)
{
    for (u32 lane = 0; lane < LANES; lane++)
    {
        const struct Runner *runner = &sRace->runners[PLAYER_TEAM][lane];
        struct Sprite *mon = &gSprites[sRace->monSprites[lane]];
        struct Sprite *wind = &gSprites[sRace->windSprites[lane]];
        s32 height = 0, x = runner->pos / FP - GetCamera(lane);
        u32 anim = ANIM_STD_FACE_EAST;

        if (runner->airTotal)
            height = 4 * JUMP_HEIGHT * runner->airAge * (runner->airTotal - runner->airAge) / (runner->airTotal * runner->airTotal);
        if (sRace->state == STATE_RACE)
            anim = runner->stun ? ANIM_STD_GO_EAST : ANIM_STD_GO_FAST_EAST;
        if (mon->animNum != anim)
            StartSpriteAnim(mon, anim);
        x = min(x, DISPLAY_WIDTH);
        mon->x2 = x;
        mon->y2 = -height;
        mon->invisible = x >= DISPLAY_WIDTH || (runner->stun & 4);
        gSprites[sRace->shadowSprites[lane]].x2 = x;
        gSprites[sRace->shadowSprites[lane]].invisible = x >= DISPLAY_WIDTH;

        wind->invisible = runner->boost == 0 || x >= DISPLAY_WIDTH || (sRace->frame & 2);
        wind->x2 = x;
        wind->y2 = -height;
        if (runner->boost && wind->animNum != runner->boost - 1)
            StartSpriteAnim(wind, runner->boost - 1);

        if (gSprites[sRace->sparkSprites[lane]].animEnded)
            gSprites[sRace->sparkSprites[lane]].invisible = TRUE;
        if (sRace->arrowTimer[lane] && --sRace->arrowTimer[lane] == 0)
            StartSpriteAnim(&gSprites[sRace->arrowSprites[lane]], lane);
        DrawHurdle(lane);
    }
    for (u32 team = 0; team < TEAMS; team++)
    {
        s32 sum = 0;
        for (u32 lane = 0; lane < LANES; lane++)
            sum += min(sRace->runners[team][lane].pos / FP, GOAL);
        gSprites[sRace->markerSprites[team]].x = BAR_LEFT + sum * BAR_WIDTH / (GOAL * LANES);
    }
}

// The three lanes and the stands move at their own pace: one background, one offset per scanline.
static void DrawTrack(void)
{
    u16 *buffer = gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer];
    s32 stands = (GetCamera(0) + GetCamera(1) + GetCamera(2)) / 9;

    for (u32 y = 0; y < DISPLAY_HEIGHT; y++)
    {
        if (y < 16)
            buffer[y] = 0;
        else if (y < LANE_TOP)
            buffer[y] = stands;
        else
            buffer[y] = GetCamera(min((y - LANE_TOP) / LANE_HEIGHT, LANES - 1));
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
        sRace->level = min(gSpecialVar_Result, ARRAY_COUNT(sRivals) - 1);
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
        DrawIntro();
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
    gSpecialVar_Result = sRace->place;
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

static bool32 StepPlayer(void)
{
    bool32 running = FALSE;

    for (u32 lane = 0; lane < LANES; lane++)
    {
        struct Runner *runner = &sRace->runners[PLAYER_TEAM][lane];
        struct Sprite *spark = &gSprites[sRace->sparkSprites[lane]];
        u32 boost = runner->boost;

        if (JOY_NEW(sKeys[lane]))
        {
            sRace->arrowTimer[lane] = 8;
            StartSpriteAnim(&gSprites[sRace->arrowSprites[lane]], LANES + lane);
            if (TryJump(runner))
                PlaySE(SE_LEDGE);
        }
        switch (StepRunner(runner, lane))
        {
        case STEP_PERFECT:
            PlaySE(runner->boost == MAX_BOOST && boost < MAX_BOOST ? SE_SUCCESS : SE_PIN);
            spark->invisible = FALSE;
            StartSpriteAnim(spark, 0);
            break;
        case STEP_CRASH:
            PlaySE(SE_WALL_HIT);
            sRace->knocked[lane] |= 1 << (runner->hurdle - 1);
            break;
        case STEP_FINISH:
            PlaySE(SE_DING_DONG);
            break;
        }
        running |= !runner->finishFrame || runner->pos / FP < GOAL + 200;
    }
    return running;
}

static void Task_HurdleDash(u8 taskId)
{
    switch (sRace->state)
    {
    case STATE_FADE_IN:
        if (!gPaletteFade.active)
            sRace->state = STATE_INTRO;
        break;
    case STATE_INTRO:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            HidePanel();
            StartMinigameCountdown(TAG_COUNTDOWN, TAG_COUNTDOWN, 120, 88, 0);
            sRace->state = STATE_COUNTDOWN;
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
        RankTeams();
        DrawResults();
        if (sRace->place == 0)
            PlayFanfare(MUS_LEVEL_UP);
        else
            PlaySE(SE_APPLAUSE);
        sRace->state = STATE_RESULTS;
        break;
    case STATE_RESULTS:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PlaySE(SE_SELECT);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            sRace->state = STATE_FADE_OUT;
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
