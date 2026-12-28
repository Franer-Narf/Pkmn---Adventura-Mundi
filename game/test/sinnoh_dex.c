#include "global.h"
#include "pokemon.h"
#include "pokedex.h"
#include "test/test.h"

// Independent national numbers from docs/personal-edition/sinnoh/pokedex.tsv.
static const u16 sExpectedNational[] =
{
    387, 388, 389, 390, 391, 392, 393, 394, 395, 396, 397, 398,
    399, 400, 401, 402, 403, 404, 405, 63, 64, 65, 129, 130,
    406, 315, 407, 41, 42, 169, 74, 75, 76, 95, 208, 408,
    409, 410, 411, 66, 67, 68, 54, 55, 412, 413, 414, 265,
    266, 267, 268, 269, 415, 416, 417, 418, 419, 420, 421, 422,
    423, 214, 190, 424, 425, 426, 427, 428, 92, 93, 94, 200,
    429, 198, 430, 431, 432, 118, 119, 339, 340, 433, 358, 434,
    435, 307, 308, 436, 437, 77, 78, 438, 185, 439, 122, 440,
    113, 242, 173, 35, 36, 441, 172, 25, 26, 163, 164, 442,
    443, 444, 445, 446, 143, 201, 447, 448, 194, 195, 278, 279,
    203, 449, 450, 298, 183, 184, 451, 452, 453, 454, 455, 223,
    224, 456, 457, 72, 73, 349, 350, 458, 226, 459, 460, 215,
    461, 490, 479, 207, 472, 299, 476, 280, 281, 282, 475, 108,
    463, 133, 134, 135, 136, 196, 197, 470, 471, 333, 334, 175,
    176, 468, 228, 229, 81, 82, 462, 114, 465, 193, 469, 357,
    111, 112, 464, 355, 356, 477, 137, 233, 474, 123, 212, 239,
    125, 466, 240, 126, 467, 220, 221, 473, 361, 362, 478, 359,
};

TEST("Sinnoh Dex round-trips all 204 entries in Platinum order")
{
    EXPECT_EQ(SINNOH_DEX_COUNT, 204);
    EXPECT_EQ(ARRAY_COUNT(sExpectedNational), SINNOH_DEX_COUNT);
    for (u32 i = 0; i < ARRAY_COUNT(sExpectedNational); i++)
    {
        EXPECT_EQ(SinnohToNationalOrder(i + 1), sExpectedNational[i]);
        EXPECT_EQ(NationalToSinnohOrder(sExpectedNational[i]), i + 1);
    }
    EXPECT_EQ(NationalToSinnohOrder(NATIONAL_DEX_NONE), SINNOH_DEX_NONE);
    EXPECT_EQ(NationalToSinnohOrder(NATIONAL_DEX_TREECKO), SINNOH_DEX_NONE);
    EXPECT_EQ(SinnohToNationalOrder(SINNOH_DEX_NONE), NATIONAL_DEX_NONE);
    EXPECT_EQ(SinnohToNationalOrder(SINNOH_DEX_COUNT + 1), NATIONAL_DEX_NONE);
}

static void ClearNationalFlags(void)
{
    memset(gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    memset(gSaveBlock1Ptr->dexSeen, 0, sizeof(gSaveBlock1Ptr->dexSeen));
}

TEST("Sinnoh reads prior national records without changing the displayed regional Dex")
{
    ClearNationalFlags();
    GetSetPokedexFlag(NATIONAL_DEX_TREECKO, FLAG_SET_CAUGHT);
    GetSetPokedexFlag(NATIONAL_DEX_PIKACHU, FLAG_SET_SEEN);
    GetSetPokedexFlag(NATIONAL_DEX_PIKACHU, FLAG_SET_CAUGHT);
    GetSetPokedexFlag(NATIONAL_DEX_TURTWIG, FLAG_SET_SEEN);
    EXPECT_EQ(GetSinnohPokedexCount(FLAG_GET_SEEN), 2);
    EXPECT_EQ(GetSinnohPokedexCount(FLAG_GET_CAUGHT), 1);
    EXPECT_EQ(GetRequiredSinnohPokedexCount(FLAG_GET_SEEN), 2);
    EXPECT_EQ(GetSinnohPokedexCount(FLAG_SET_CAUGHT), 0);
    EXPECT_EQ(GetRequiredSinnohPokedexCount(FLAG_SET_SEEN), 0);
    EXPECT_EQ(GetNationalPokedexCount(FLAG_GET_CAUGHT), 2);
    EXPECT_EQ(GetNationalPokedexCount(FLAG_GET_SEEN), 2);
    EXPECT_EQ(GetHoennPokedexCount(FLAG_GET_CAUGHT), 2);
    EXPECT_EQ(GetKantoPokedexCount(FLAG_GET_CAUGHT), 1);
    EXPECT_EQ(GetRegionalPokedexCount(FLAG_GET_SEEN), 1);
    ClearNationalFlags();
}

TEST("Manaphy counts as seen or caught but never replaces a required Sinnoh entry")
{
    ClearNationalFlags();
    EXPECT_EQ(SINNOH_DEX_REQUIRED_COUNT, 203);
    for (u32 i = 0; i < ARRAY_COUNT(sExpectedNational); i++)
    {
        if (sExpectedNational[i] != NATIONAL_DEX_MANAPHY)
        {
            GetSetPokedexFlag(sExpectedNational[i], FLAG_SET_SEEN);
            GetSetPokedexFlag(sExpectedNational[i], FLAG_SET_CAUGHT);
        }
    }
    EXPECT(HasAllSinnohMons());
    EXPECT_EQ(GetSinnohPokedexCount(FLAG_GET_CAUGHT), 203);
    GetSetPokedexFlag(NATIONAL_DEX_MANAPHY, FLAG_SET_SEEN);
    EXPECT_EQ(GetSinnohPokedexCount(FLAG_GET_SEEN), 204);
    EXPECT_EQ(GetRequiredSinnohPokedexCount(FLAG_GET_SEEN), 203);
    EXPECT_EQ(GetSinnohPokedexCount(FLAG_GET_CAUGHT), 203);
    GetSetPokedexFlag(NATIONAL_DEX_MANAPHY, FLAG_SET_CAUGHT);
    EXPECT_EQ(GetSinnohPokedexCount(FLAG_GET_CAUGHT), 204);
    EXPECT_EQ(GetRequiredSinnohPokedexCount(FLAG_GET_CAUGHT), 203);
    EXPECT(HasAllSinnohMons());
    ClearNationalFlags();
    for (u32 i = 1; i < ARRAY_COUNT(sExpectedNational); i++)
        GetSetPokedexFlag(sExpectedNational[i], FLAG_SET_CAUGHT);
    EXPECT_EQ(GetSinnohPokedexCount(FLAG_GET_CAUGHT), 203);
    EXPECT_EQ(GetRequiredSinnohPokedexCount(FLAG_GET_CAUGHT), 202);
    EXPECT(!HasAllSinnohMons());
    ClearNationalFlags();
}
