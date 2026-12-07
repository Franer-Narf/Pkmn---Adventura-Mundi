#include "global.h"
#include "event_object_movement.h"
#include "item_menu.h"
#include "load_save.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/test.h"
#include "constants/items.h"

static void MakeFollowerParty(void)
{
    SetFollowerPartyTemporary(FALSE);
    SetFollowerSlot(0);
    ZeroPlayerPartyMons();
    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        CreateMon(&gParties[B_TRAINER_PLAYER][slot], SPECIES_PIKACHU, 15, 12345, OTID_STRUCT_PRESET(54321));
        CalculateMonStats(&gParties[B_TRAINER_PLAYER][slot]);
    }
    CalculatePlayerPartyCount();
}

TEST("Every valid team slot can be chosen independently of HP")
{
    MakeFollowerParty();
    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
    {
        SetFollowerSlot(slot + 1);
        EXPECT_EQ(GetFollowerSlot(), slot + 1);
        EXPECT_EQ(GetFirstLiveMon() == &gParties[B_TRAINER_PLAYER][slot], TRUE);
    }
    gParties[B_TRAINER_PLAYER][5].hp = 0;
    EXPECT_EQ(GetFirstLiveMon() == &gParties[B_TRAINER_PLAYER][0], TRUE);
    EXPECT_EQ(GetFollowerSlot(), 6);
    for (u32 slot = 0; slot < PARTY_SIZE; slot++)
        gParties[B_TRAINER_PLAYER][slot].hp = 0;
    EXPECT_EQ(GetFirstLiveMon() == NULL, TRUE);
    HealPokemon(&gParties[B_TRAINER_PLAYER][5]);
    EXPECT_EQ(GetFirstLiveMon() == &gParties[B_TRAINER_PLAYER][5], TRUE);
}

TEST("Eggs empty slots and out-of-range slots cannot be chosen")
{
    MakeFollowerParty();
    bool8 egg = TRUE;
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_IS_EGG, &egg);
    ZeroMonData(&gParties[B_TRAINER_PLAYER][2]);
    gParties[B_TRAINER_PLAYER][3].box.isBadEgg = TRUE;
    SetFollowerSlot(2);
    EXPECT_EQ(GetFollowerSlot(), 0);
    SetFollowerSlot(3);
    EXPECT_EQ(GetFollowerSlot(), 0);
    SetFollowerSlot(4);
    EXPECT_EQ(GetFollowerSlot(), 0);
    SetFollowerSlot(PARTY_SIZE + 1);
    EXPECT_EQ(GetFollowerSlot(), 0);
}

TEST("Compaction tracks the selected slot among Pokémon with the same PID and OT")
{
    MakeFollowerParty();
    u32 mark = 1;
    SetMonData(&gParties[B_TRAINER_PLAYER][4], MON_DATA_MARKINGS, &mark);
    SetFollowerSlot(5);
    ZeroMonData(&gParties[B_TRAINER_PLAYER][0]);
    CompactPartySlots();
    EXPECT_EQ(GetFollowerSlot(), 4);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][GetFollowerSlot() - 1], MON_DATA_MARKINGS), mark);

    ZeroMonData(&gParties[B_TRAINER_PLAYER][3]);
    CompactPartySlots();
    EXPECT_EQ(GetFollowerSlot(), 0);
}

TEST("The parked party is saved even when a temporary lead has the same PID and OT")
{
    MakeFollowerParty();
    SetFollowerSlot(6);
    SavePlayerParty();
    SetFollowerPartyTemporary(TRUE);
    ZeroMonData(&gParties[B_TRAINER_PLAYER][5]);
    CompactPartySlots();
    CalculatePlayerPartyCount();
    SetFollowerSlot(1);
    EXPECT_EQ(GetFollowerSlot(), 0);
    EXPECT_EQ(gSaveBlock2Ptr->followerSlot, 6);
    CopyPartyAndObjectsToSave();
    EXPECT_EQ(*GetSavedPlayerPartyCount(), 6);

    LoadPlayerParty();
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], 6);
    EXPECT_EQ(GetFollowerSlot(), 6);
    EXPECT_EQ(GetFirstLiveMon() == &gParties[B_TRAINER_PLAYER][5], TRUE);
}

TEST("Follower graphics keep the original fallback for out-of-range species")
{
    EXPECT_EQ(SpeciesToGraphicsInfo(NUM_SPECIES + 1, TRUE, TRUE) == SpeciesToGraphicsInfo(SPECIES_NONE, FALSE, FALSE), TRUE);
    EXPECT_EQ(SpeciesToGraphicsInfo(SPECIES_LATIOS, TRUE, FALSE) != NULL, TRUE);
    EXPECT_EQ(SpeciesToGraphicsInfo(SPECIES_LATIAS, FALSE, TRUE) != NULL, TRUE);
}

TEST("An item form change and nickname edit keep the chosen individual")
{
    MakeFollowerParty();
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][3];
    CreateMon(mon, SPECIES_DEOXYS_NORMAL, 25, 6789, OTID_STRUCT_PRESET(54321));
    CalculateMonStats(mon);
    SetFollowerSlot(4);
    gSpecialVar_ItemId = ITEM_METEORITE;
    EXPECT_EQ(TryFormChange(mon, FORM_CHANGE_ITEM_USE, B_TRAINER_PLAYER), TRUE);
    SetMonData(mon, MON_DATA_NICKNAME, COMPOUND_STRING("Meteor"));

    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_DEOXYS_ATTACK);
    EXPECT_EQ(GetMonData(mon, MON_DATA_PERSONALITY), 6789);
    EXPECT_EQ(GetMonData(mon, MON_DATA_OT_ID), 54321);
    EXPECT_EQ(GetFollowerSlot(), 4);
    EXPECT_EQ(GetFirstLiveMon() == mon, TRUE);
}
