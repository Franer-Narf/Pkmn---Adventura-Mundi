#include "global.h"
#include "daycare.h"
#include "event_data.h"
#include "field_move.h"
#include "fldeff.h"
#include "fldeff_misc.h"
#include "event_scripts.h"
#include "field_control_avatar.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "metatile_behavior.h"
#include "move.h"
#include "overworld.h"
#include "pokemon.h"
#include "script.h"
#include "party_menu.h"
#include "regions.h"
#include "constants/field_move.h"
#include "constants/flags.h"
#include "constants/moves.h"
#include "constants/party_menu.h"

// The badge (0..7 in the region's gym order) that lets each HM work outside battle, as each
// region's own leaders and HM givers say: FireRed for Kanto, Emerald for Hoenn, and pokemonHnS for
// Johto (Zephyr: Flash and Rock Smash, Hive: Cut, Plain: Strength, Fog: Surf, Storm: Fly). Johto
// Surf comes at the Fog Badge because Cianwood, the 5th gym, is reachable only by sea.
static const u8 sFieldMoveBadges[][FIELD_MOVE_WATERFALL + 1] =
{
    [REGION_KANTO] = {
        [FIELD_MOVE_CUT] = 1, [FIELD_MOVE_FLASH] = 0, [FIELD_MOVE_ROCK_SMASH] = 5, [FIELD_MOVE_STRENGTH] = 3,
        [FIELD_MOVE_SURF] = 4, [FIELD_MOVE_FLY] = 2, [FIELD_MOVE_DIVE] = 6, [FIELD_MOVE_WATERFALL] = 6,
    },
    [REGION_JOHTO] = {
        [FIELD_MOVE_CUT] = 1, [FIELD_MOVE_FLASH] = 0, [FIELD_MOVE_ROCK_SMASH] = 0, [FIELD_MOVE_STRENGTH] = 2,
        [FIELD_MOVE_SURF] = 3, [FIELD_MOVE_FLY] = 4, [FIELD_MOVE_DIVE] = 6, [FIELD_MOVE_WATERFALL] = 7,
    },
    [REGION_HOENN] = {
        [FIELD_MOVE_CUT] = 0, [FIELD_MOVE_FLASH] = 1, [FIELD_MOVE_ROCK_SMASH] = 2, [FIELD_MOVE_STRENGTH] = 3,
        [FIELD_MOVE_SURF] = 4, [FIELD_MOVE_FLY] = 5, [FIELD_MOVE_DIVE] = 6, [FIELD_MOVE_WATERFALL] = 7,
    },
    // Platinum's order, as in LiderMorti's Sinnoh. Its first badge also lights the caves.
    [REGION_SINNOH] = {
        [FIELD_MOVE_CUT] = 1, [FIELD_MOVE_FLASH] = 0, [FIELD_MOVE_ROCK_SMASH] = 0, [FIELD_MOVE_STRENGTH] = 5,
        [FIELD_MOVE_SURF] = 4, [FIELD_MOVE_FLY] = 2, [FIELD_MOVE_DIVE] = 6, [FIELD_MOVE_WATERFALL] = 7,
    },
};

bool32 IsFieldMoveUnlockedInRegion(enum Region region, enum FieldMove fieldMove)
{
    if (region != REGION_HOENN && region != REGION_JOHTO && region != REGION_KANTO && region != REGION_SINNOH)
        return FALSE;

    if (fieldMove == FIELD_MOVE_FLY)
        return HasBadge(REGION_HOENN, sFieldMoveBadges[REGION_HOENN][FIELD_MOVE_FLY])
            || HasBadge(REGION_JOHTO, sFieldMoveBadges[REGION_JOHTO][FIELD_MOVE_FLY])
            || HasBadge(REGION_KANTO, sFieldMoveBadges[REGION_KANTO][FIELD_MOVE_FLY])
            || HasBadge(REGION_SINNOH, sFieldMoveBadges[REGION_SINNOH][FIELD_MOVE_FLY]);
    if ((u32)fieldMove <= FIELD_MOVE_WATERFALL)
        return HasBadge(region, sFieldMoveBadges[region][fieldMove]);
    if (fieldMove == FIELD_MOVE_WHIRLPOOL)
        return region == REGION_JOHTO && FlagGet(FLAG_JOHTO_BADGE_7);
    // Headbutt needs no badge, as in the original games: only a tree in front of the player.
    return (u32)fieldMove < FIELD_MOVES_COUNT;
}

bool32 IsFieldMoveUnlocked(enum FieldMove fieldMove)
{
    // Use the map's region. Shared facilities retain their existing map-section
    // policy; the campaign selected at the hub can differ from the current map.
    return IsFieldMoveUnlockedInRegion(GetCurrentRegion(), fieldMove);
}

bool32 FieldMove_SpeciesCanUse(enum Species species, enum FieldMove fieldMove)
{
    if ((u32)fieldMove >= FIELD_MOVES_COUNT || (u32)species >= NUM_SPECIES
     || species == SPECIES_NONE || !IsSpeciesEnabled(species))
        return FALSE;

    // Field-only exceptions and the engine's Surf Pichu gift.
    if ((species == SPECIES_LATIOS || species == SPECIES_LATIAS)
     && (fieldMove == FIELD_MOVE_FLY || fieldMove == FIELD_MOVE_SURF || fieldMove == FIELD_MOVE_WATERFALL))
        return TRUE;
    if ((species == SPECIES_DIGLETT && fieldMove == FIELD_MOVE_DIG)
     || (species == SPECIES_ABRA && fieldMove == FIELD_MOVE_TELEPORT)
     || (species == SPECIES_PICHU && fieldMove == FIELD_MOVE_SURF))
        return TRUE;

    enum Move move = FieldMove_GetMoveId(fieldMove);
    if (CanLearnTeachableMove(species, move))
        return TRUE;
    // Whirlpool has no HM here and few level-up learnsets hold it, but Dragon's Den needs it for the
    // last Johto badge. The Pokemon that carries the player across the water can cross it too.
    if (fieldMove == FIELD_MOVE_WHIRLPOOL && FieldMove_SpeciesCanUse(species, FIELD_MOVE_SURF))
        return TRUE;

    if (SpeciesCanLearnEggMove(species, move))
        return TRUE;

    // The relearner also offers egg moves from the original breeding stage.
    enum Species base = species;
    enum Species previous = GetSpeciesPreEvolution(base);
    while (previous != SPECIES_NONE)
    {
        base = previous;
        previous = GetSpeciesPreEvolution(base);
    }
    if (base != species && SpeciesCanLearnEggMove(base, move))
        return TRUE;

    do
    {
        const struct LevelUpMove *levelMoves = GetSpeciesLevelUpLearnset(species);
        for (; levelMoves->move != LEVEL_UP_MOVE_END; levelMoves++)
        {
            if (levelMoves->move == move || (levelMoves->move == MOVE_SKETCH && !IsMoveSketchBanned(move)))
                return TRUE;
        }
        species = P_PRE_EVO_MOVES ? GetSpeciesPreEvolution(species) : SPECIES_NONE;
    } while (species != SPECIES_NONE);

    return FALSE;
}

bool32 FieldMove_MonCanUse(struct Pokemon *mon, enum FieldMove fieldMove)
{
    return FieldMove_SpeciesCanUse(GetValidBattlePartySpecies(mon), fieldMove);
}

u32 FieldMove_FindUser(enum FieldMove fieldMove)
{
    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        if (FieldMove_MonCanUse(&gParties[B_TRAINER_PLAYER][slot], fieldMove))
            return slot;
    }
    return PARTY_SIZE;
}

static bool32 IsFacingWhirlpool(void)
{
    return TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING)
        && GetObjectEventScriptPointerPlayerFacing() == EventScript_Whirlpool;
}

void FieldMove_ScrCheckWhirlpoolContext(struct ScriptContext *ctx)
{
    gSpecialVar_Result = IsFacingWhirlpool();
}

static void FieldCallback_Whirlpool(void)
{
    gSpecialVar_Facing = GetPlayerFacingDirection();
    gSpecialVar_Result = GetCursorSelectionMonId();
    ScriptContext_SetupScript(EventScript_WhirlpoolSelected);
}

static bool32 SetUpFieldMove_Whirlpool(void)
{
    if (!IsFacingWhirlpool())
        return FALSE;
    gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
    gPostMenuFieldCallback = FieldCallback_Whirlpool;
    return TRUE;
}

static void FieldCallback_Headbutt(void)
{
    gSpecialVar_Result = GetCursorSelectionMonId();
    ScriptContext_SetupScript(EventScript_HeadbuttSelected);
}

static bool32 SetUpFieldMove_Headbutt(void)
{
    s16 x, y;
    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    if (!MetatileBehavior_IsHeadbuttTree(MapGridGetMetatileBehaviorAt(x, y)) || !MapGridGetCollisionAt(x, y))
        return FALSE;
    gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
    gPostMenuFieldCallback = FieldCallback_Headbutt;
    return TRUE;
}

const struct FieldMoveInfo gFieldMoveInfo[FIELD_MOVES_COUNT] =
{
    [FIELD_MOVE_CUT] =
    {
        .fieldMoveFunc = SetUpFieldMove_Cut,
        .moveID = MOVE_CUT,
        .partyMsgID = PARTY_MSG_NOTHING_TO_CUT,
    },

    [FIELD_MOVE_FLASH] =
    {
        .fieldMoveFunc = SetUpFieldMove_Flash,
        .moveID = MOVE_FLASH,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_ROCK_SMASH] =
    {
        .fieldMoveFunc = SetUpFieldMove_RockSmash,
        .moveID = MOVE_ROCK_SMASH,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_STRENGTH] =
    {
        .fieldMoveFunc = SetUpFieldMove_Strength,
        .moveID = MOVE_STRENGTH,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_SURF] =
    {
        .fieldMoveFunc = SetUpFieldMove_Surf,
        .moveID = MOVE_SURF,
        .partyMsgID = PARTY_MSG_CANT_SURF_HERE,
    },

    [FIELD_MOVE_FLY] =
    {
        .fieldMoveFunc = SetUpFieldMove_Fly,
        .moveID = MOVE_FLY,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_DIVE] =
    {
        .fieldMoveFunc = SetUpFieldMove_Dive,
        .moveID = MOVE_DIVE,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_WATERFALL] =
    {
        .fieldMoveFunc = SetUpFieldMove_Waterfall,
        .moveID = MOVE_WATERFALL,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_TELEPORT] =
    {
        .fieldMoveFunc = SetUpFieldMove_Teleport,
        .moveID = MOVE_TELEPORT,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_DIG] =
    {
        .fieldMoveFunc = SetUpFieldMove_Dig,
        .moveID = MOVE_DIG,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_SECRET_POWER] =
    {
        .fieldMoveFunc = SetUpFieldMove_SecretPower,
        .moveID = MOVE_SECRET_POWER,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },

    [FIELD_MOVE_MILK_DRINK] =
    {
        .fieldMoveFunc = SetUpFieldMove_SoftBoiled,
        .moveID = MOVE_MILK_DRINK,
        .partyMsgID = PARTY_MSG_NOT_ENOUGH_HP,
    },

    [FIELD_MOVE_SOFT_BOILED] =
    {
        .fieldMoveFunc = SetUpFieldMove_SoftBoiled,
        .moveID = MOVE_SOFT_BOILED,
        .partyMsgID = PARTY_MSG_NOT_ENOUGH_HP,
    },

    [FIELD_MOVE_SWEET_SCENT] =
    {
        .fieldMoveFunc = SetUpFieldMove_SweetScent,
        .moveID = MOVE_SWEET_SCENT,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },
    [FIELD_MOVE_ROCK_CLIMB] =
    {
        .fieldMoveFunc = SetUpFieldMove_RockClimb,
        .moveID = MOVE_ROCK_CLIMB,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },
    [FIELD_MOVE_DEFOG] =
    {
        .fieldMoveFunc = SetUpFieldMove_Defog,
        .moveID = MOVE_DEFOG,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },
    [FIELD_MOVE_WHIRLPOOL] =
    {
        .fieldMoveFunc = SetUpFieldMove_Whirlpool,
        .moveID = MOVE_WHIRLPOOL,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },
    [FIELD_MOVE_HEADBUTT] =
    {
        .fieldMoveFunc = SetUpFieldMove_Headbutt,
        .moveID = MOVE_HEADBUTT,
        .partyMsgID = PARTY_MSG_CANT_USE_HERE,
    },
};
