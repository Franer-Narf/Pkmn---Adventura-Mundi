#ifndef GUARD_NAMING_SCREEN_H
#define GUARD_NAMING_SCREEN_H

#include "main.h"
#include "constants/species.h"

enum {
    NAMING_SCREEN_PLAYER,
    NAMING_SCREEN_BOX,
    NAMING_SCREEN_CAUGHT_MON,
    NAMING_SCREEN_NICKNAME,
    NAMING_SCREEN_WALDA,
    NAMING_SCREEN_CODE,
    NAMING_SCREEN_RIVAL,
};

extern void BattleMainCB2(void);

void DoNamingScreen(u8 templateNum, u8 *destBuffer, u16 monSpeciesOrPlayerGender, u16 monGender, u32 monPersonality, MainCallback returnCallback);

// naming_screen.c: the Spanish symbols page also holds the vowels with an accent, in two more columns.
#ifdef SPANISH
#define SYMBOL_COLUMNS   KBCOL_COUNT
#define SYMBOL_COLUMNS_X {0, 16, 32, 48, 64, 88, 104, 120}
#else
#define SYMBOL_COLUMNS   6
#define SYMBOL_COLUMNS_X {0, 22, 44, 66, 88, 110}
#endif

#endif // GUARD_NAMING_SCREEN_H
