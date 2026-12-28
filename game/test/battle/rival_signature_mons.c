#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "data.h"
#include "pokemon.h"
#include "random.h"
#include "rival_variant.h"
#include "string_util.h"
#include "trainer_scaling.h"
#include "test/test.h"
#include "constants/opponents.h"

static const u16 sBrendanLater[] =
{
    TRAINER_BRENDAN_RUSTBORO_TREECKO, TRAINER_BRENDAN_RUSTBORO_TORCHIC, TRAINER_BRENDAN_RUSTBORO_MUDKIP,
    TRAINER_BRENDAN_ROUTE_110_TREECKO, TRAINER_BRENDAN_ROUTE_110_TORCHIC, TRAINER_BRENDAN_ROUTE_110_MUDKIP,
    TRAINER_BRENDAN_ROUTE_119_TREECKO, TRAINER_BRENDAN_ROUTE_119_TORCHIC, TRAINER_BRENDAN_ROUTE_119_MUDKIP,
    TRAINER_BRENDAN_LILYCOVE_TREECKO, TRAINER_BRENDAN_LILYCOVE_TORCHIC, TRAINER_BRENDAN_LILYCOVE_MUDKIP,
    TRAINER_COMPANION_BRENDAN_TREECKO, TRAINER_COMPANION_BRENDAN_TORCHIC, TRAINER_COMPANION_BRENDAN_MUDKIP,
};

static const u16 sMayLater[] =
{
    TRAINER_MAY_RUSTBORO_TREECKO, TRAINER_MAY_RUSTBORO_TORCHIC, TRAINER_MAY_RUSTBORO_MUDKIP,
    TRAINER_MAY_ROUTE_110_TREECKO, TRAINER_MAY_ROUTE_110_TORCHIC, TRAINER_MAY_ROUTE_110_MUDKIP,
    TRAINER_MAY_ROUTE_119_TREECKO, TRAINER_MAY_ROUTE_119_TORCHIC, TRAINER_MAY_ROUTE_119_MUDKIP,
    TRAINER_MAY_LILYCOVE_TREECKO, TRAINER_MAY_LILYCOVE_TORCHIC, TRAINER_MAY_LILYCOVE_MUDKIP,
    TRAINER_COMPANION_MAY_TREECKO, TRAINER_COMPANION_MAY_TORCHIC, TRAINER_COMPANION_MAY_MUDKIP,
};

static const u16 sFirst[] =
{
    TRAINER_BRENDAN_ROUTE_103_TREECKO, TRAINER_BRENDAN_ROUTE_103_TORCHIC, TRAINER_BRENDAN_ROUTE_103_MUDKIP,
    TRAINER_MAY_ROUTE_103_TREECKO, TRAINER_MAY_ROUTE_103_TORCHIC, TRAINER_MAY_ROUTE_103_MUDKIP,
};

static void SetPlayer(u32 gender, const u8 *name)
{
    gSaveBlock2Ptr->playerGender = gender;
    StringCopy(gSaveBlock2Ptr->playerName, name);
}

static const struct TrainerMon sUsualTeam[PARTY_SIZE] =
{
    {.species = SPECIES_TROPIUS, .lvl = 28, .iv = TRAINER_PARTY_IVS(24, 24, 24, 24, 24, 24)},
    {.species = SPECIES_PELIPPER, .lvl = 28, .iv = TRAINER_PARTY_IVS(24, 24, 24, 24, 24, 24)},
    {.species = SPECIES_LUDICOLO, .lvl = 28, .iv = TRAINER_PARTY_IVS(24, 24, 24, 24, 24, 24)},
    {.species = SPECIES_MAGCARGO, .lvl = 28, .iv = TRAINER_PARTY_IVS(24, 24, 24, 24, 24, 24)},
    {.species = SPECIES_WAILORD, .lvl = 28, .iv = TRAINER_PARTY_IVS(24, 24, 24, 24, 24, 24)},
    {.species = SPECIES_BLAZIKEN, .lvl = 30, .iv = TRAINER_PARTY_IVS(24, 24, 24, 24, 24, 24)},
};

static bool32 HasSignatureTraining(struct Pokemon *mon)
{
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        if (GetMonData(mon, MON_DATA_HP_IV + stat) != 31 || GetMonData(mon, MON_DATA_HP_EV + stat) != 85)
            return FALSE;
    }
    return TRUE;
}

// The teams of the test ROM are not the game's: RivalGifts.lua reads the real ones.
TEST("Signature Pokemon belong only to the personal rival, and only after Route 103")
{
    static const struct { u8 gender; u8 name[8]; bool8 brendan; bool8 may; } players[] =
    {
        {FEMALE, _("Ari"), TRUE, FALSE}, {FEMALE, _("ARI"), TRUE, FALSE}, {FEMALE, _("ari"), TRUE, FALSE},
        {MALE, _("Franer"), FALSE, TRUE}, {MALE, _("FRANER"), FALSE, TRUE},
        {MALE, _("Ari"), FALSE, FALSE}, {FEMALE, _("Franer"), FALSE, FALSE},
        {FEMALE, _("Aria"), FALSE, FALSE}, {MALE, _("Frane"), FALSE, FALSE},
    };
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    struct
    {
        const u16 *trainers;
        u32 count;
        bool32 expected;
    } groups[3];

    for (u32 i = 0; i < ARRAY_COUNT(players); i++)
    {
        static const u16 others[] = {TRAINER_COMPANION_RED, TRAINER_COMPANION_LEAF, TRAINER_WALLY_VR_1, TRAINER_STEVEN, TRAINER_ROXANNE_1};

        SetPlayer(players[i].gender, players[i].name);
        groups[0] = (typeof(groups[0])) {sBrendanLater, ARRAY_COUNT(sBrendanLater), players[i].brendan};
        groups[1] = (typeof(groups[0])) {sMayLater, ARRAY_COUNT(sMayLater), players[i].may};
        groups[2] = (typeof(groups[0])) {sFirst, ARRAY_COUNT(sFirst), FALSE};
        for (u32 group = 0; group < ARRAY_COUNT(groups); group++)
        {
            for (u32 k = 0; k < groups[group].count; k++)
            {
                ZeroPartyMons(party);
                CreateMon(&party[0], SPECIES_LATIAS, 30, 0, OTID_STRUCT_PRESET(0));
                RivalVariant_TrainSignatureMons(party, groups[group].trainers[k]);
                EXPECT_EQ(HasSignatureTraining(&party[0]), groups[group].expected);
            }
        }
        for (u32 k = 0; k < ARRAY_COUNT(others); k++)
        {
            ZeroPartyMons(party);
            CreateMon(&party[0], SPECIES_LATIAS, 30, 0, OTID_STRUCT_PRESET(0));
            RivalVariant_TrainSignatureMons(party, others[k]);
            EXPECT(!HasSignatureTraining(&party[0]));
        }
    }
    ZeroPartyMons(party);
}

TEST("Signature Pokemon go before the starter and replace the first members of a full team")
{
    u32 variant, maxSize;
    struct Trainer copy;
    struct TrainerMon team[PARTY_SIZE];

    PARAMETRIZE { variant = RIVAL_VARIANT_FRANER; maxSize = PARTY_SIZE; }
    PARAMETRIZE { variant = RIVAL_VARIANT_ARI; maxSize = PARTY_SIZE; }
    PARAMETRIZE { variant = RIVAL_VARIANT_FRANER; maxSize = MULTI_PARTY_SIZE; }
    PARAMETRIZE { variant = RIVAL_VARIANT_ARI; maxSize = MULTI_PARTY_SIZE; }

    for (u32 usualSize = 1; usualSize <= PARTY_SIZE; usualSize++)
    {
        const struct Trainer usual = {.party = &sUsualTeam[PARTY_SIZE - usualSize], .partySize = usualSize, .trainerClass = TRAINER_CLASS_RIVAL};
        const struct Trainer *trainer = RivalVariant_AddSignatureMons(variant, &usual, &copy, team, maxSize);
        u32 size = trainer->partySize;

        EXPECT_EQ(size, min(maxSize, usualSize + 2));
        EXPECT_EQ((u32)trainer->trainerClass, TRAINER_CLASS_RIVAL);
        EXPECT_EQ(memcmp(&trainer->party[size - 1], &sUsualTeam[PARTY_SIZE - 1], sizeof(struct TrainerMon)), 0);
        EXPECT_EQ((u32)trainer->party[size - 2].species, variant == RIVAL_VARIANT_FRANER ? SPECIES_LATIAS : SPECIES_LAPRAS);
        EXPECT_EQ((u32)trainer->party[size - 3].species, variant == RIVAL_VARIANT_FRANER ? SPECIES_LATIOS : SPECIES_LATIAS);
        EXPECT_EQ((u32)trainer->party[size - 2].lvl, 30);
        // The others are the last ones of the usual team, as they were.
        for (u32 slot = 0; slot + 3 < size; slot++)
            EXPECT_EQ(memcmp(&trainer->party[slot], &sUsualTeam[PARTY_SIZE + 2 - size + slot], sizeof(struct TrainerMon)), 0);
    }
}

TEST("Signature Pokemon are never repeated in a team that already has one")
{
    struct TrainerMon usualTeam[3] = {sUsualTeam[0], {.species = SPECIES_LATIAS, .lvl = 20}, sUsualTeam[5]};
    const struct Trainer usual = {.party = usualTeam, .partySize = 3};
    struct Trainer copy;
    struct TrainerMon team[PARTY_SIZE];
    const struct Trainer *trainer = RivalVariant_AddSignatureMons(RIVAL_VARIANT_ARI, &usual, &copy, team, PARTY_SIZE);

    EXPECT_EQ((u32)trainer->partySize, 4);
    EXPECT_EQ((u32)trainer->party[0].species, SPECIES_TROPIUS);
    EXPECT_EQ((u32)trainer->party[1].species, SPECIES_LATIAS);
    EXPECT_EQ((u32)trainer->party[2].species, SPECIES_LAPRAS);
    EXPECT_EQ((u32)trainer->party[3].species, SPECIES_BLAZIKEN);
}

TEST("Signature Pokemon alone have 31 IVs and 85 EVs after scaling and do not pass the starter")
{
    bool32 isFraner;
    u32 level;
    struct Pokemon *player = gParties[B_TRAINER_PLAYER];
    struct Pokemon *party = gParties[B_TRAINER_OPPONENT_A];
    const struct Trainer usual = {.party = &sUsualTeam[2], .partySize = 4};
    struct Trainer copy;
    struct TrainerMon team[PARTY_SIZE];

    PARAMETRIZE { isFraner = TRUE; level = 12; }
    PARAMETRIZE { isFraner = TRUE; level = 40; }
    PARAMETRIZE { isFraner = TRUE; level = 90; }
    PARAMETRIZE { isFraner = FALSE; level = 12; }
    PARAMETRIZE { isFraner = FALSE; level = 40; }
    PARAMETRIZE { isFraner = FALSE; level = 90; }

    if (isFraner)
        SetPlayer(FEMALE, COMPOUND_STRING("Ari"));
    else
        SetPlayer(MALE, COMPOUND_STRING("Franer"));
    SeedRng(0x1996 + level);
    ZeroPartyMons(player);
    CreateMon(&player[0], SPECIES_PIKACHU, level, 0, OTID_STRUCT_PRESET(0));
    CreateMon(&player[1], SPECIES_PIKACHU, level, 0, OTID_STRUCT_PRESET(0));
    ZeroPartyMons(party);
    RivalVariant_AddSignatureMons(RivalVariant_Get(), &usual, &copy, team, PARTY_SIZE);
    CreateNPCTrainerPartyFromTrainer(party, &copy, FALSE, BATTLE_TYPE_TRAINER);
    ScaleOpponentParty(party, isFraner ? TRAINER_BRENDAN_LILYCOVE_TORCHIC : TRAINER_MAY_LILYCOVE_TORCHIC);

    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &party[slot];
        bool32 isSignature = slot == 3 || slot == 4;

        EXPECT_EQ(HasSignatureTraining(mon), isSignature);
        EXPECT_EQ(mon->hp, mon->maxHP);
        EXPECT_LE(mon->level, party[5].level);
        if (isSignature)
        {
            EXPECT_NE(GetMonData(mon, MON_DATA_MOVE1), MOVE_NONE);
            EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), ITEM_NONE);
        }
        for (u32 move = 0; move < MAX_MON_MOVES; move++)
            EXPECT_NE(GetMonData(mon, MON_DATA_MOVE1 + move), MOVE_DARK_PULSE);
    }
    EXPECT_EQ(GetMonData(&party[3], MON_DATA_SPECIES), isFraner ? SPECIES_LATIOS : SPECIES_LATIAS);
    EXPECT_EQ(GetMonData(&party[4], MON_DATA_SPECIES), isFraner ? SPECIES_LATIAS : SPECIES_LAPRAS);
    ZeroPartyMons(player);
    ZeroPartyMons(party);
}
