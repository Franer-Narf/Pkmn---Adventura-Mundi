#include "global.h"
#include "pokenav.h"
#include "string_util.h"
#include "text.h"
#include "test/test.h"

TEST("Ari's Match Call introduction fits both rows and only replaces May for Franer")
{
    const u8 *may[CHECK_PAGE_ENTRY_COUNT];
    gSaveBlock2Ptr->playerGender = MALE;
    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("Other"));
    for (u32 i = 0; i < CHECK_PAGE_ENTRY_COUNT; i++)
        may[i] = MatchCall_GetOverrideFlavorText(MC_HEADER_MAY, i);

    StringCopy(gSaveBlock2Ptr->playerName, COMPOUND_STRING("Franer"));
    for (u32 i = 0; i < CHECK_PAGE_ENTRY_COUNT; i++)
    {
        const u8 *text = MatchCall_GetOverrideFlavorText(MC_HEADER_MAY, i);
        if (i < CHECK_PAGE_INTRO_1)
            EXPECT(text == may[i]);
        else
        {
            EXPECT(text != may[i]);
            EXPECT_LE(GetStringWidth(FONT_NARROW, text, 0), 16 * 8 - 2);
        }
    }
    EXPECT_LE(GetStringWidth(FONT_NARROW, COMPOUND_STRING("Usa estratagemas complejas"), 0), 126);
    EXPECT_LE(GetStringWidth(FONT_NARROW, COMPOUND_STRING("para asegurar su victoria."), 0), 126);
    gSaveBlock2Ptr->playerGender = FEMALE;
    for (u32 i = 0; i < CHECK_PAGE_ENTRY_COUNT; i++)
        EXPECT(MatchCall_GetOverrideFlavorText(MC_HEADER_MAY, i) == may[i]);
}
