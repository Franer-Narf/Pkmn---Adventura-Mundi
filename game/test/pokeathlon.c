#include "global.h"
#include "pokeathlon.h"
#include "test/test.h"

void TestPokeathlon_Simulate(u32 event, u32 level, u8 *places, u32 *marks, u8 *odds);

TEST("Pokéathlon: every race ends, the best mark wins and the odds stay within bounds")
{
    u32 event = 0, level = 0;

    for (u32 i = 0; i < POKEATHLON_EVENTS; i++)
        PARAMETRIZE { event = i; level = 0; }
    for (u32 i = 0; i < POKEATHLON_EVENTS; i++)
        PARAMETRIZE { event = i; level = 1; }
    for (u32 i = 0; i < POKEATHLON_EVENTS; i++)
        PARAMETRIZE { event = i; level = 2; }

    for (u32 race = 0; race < 3; race++)
    {
        u8 places[3], odds[3];
        u32 marks[3];

        TestPokeathlon_Simulate(event, level, places, marks, odds);
        EXPECT_EQ(places[0] + places[1] + places[2], 3);
        for (u32 i = 0; i < 3; i++)
        {
            EXPECT_GE(odds[i], 11);
            EXPECT_LE(odds[i], 99);
            if (event == POKEATHLON_BLOCK_SMASH)
            {
                EXPECT_GT(marks[i], 25);
                EXPECT_LT(marks[i], 200);
            }
            else
            {
                // In frames: between 20 and 80 seconds.
                EXPECT_GT(marks[i], 20 * 60);
                EXPECT_LT(marks[i], 80 * 60);
            }
            for (u32 other = 0; other < 3; other++)
            {
                if (places[i] < places[other] && event == POKEATHLON_BLOCK_SMASH)
                    EXPECT_GE(marks[i], marks[other]);
                else if (places[i] < places[other])
                    EXPECT_LE(marks[i], marks[other]);
            }
        }
    }
}
