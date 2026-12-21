#ifndef GUARD_PLAYER_OUTFIT_H
#define GUARD_PLAYER_OUTFIT_H

#include "global.h"
#include "constants/trainers.h"

// Subtask 9.4: the protagonist has three fixed regional appearances per gender
// (Hoenn: Brendan/May, Johto: Ethan/Lyra, Kanto: Red/Leaf). VAR_PLAYER_PALETTE keeps
// its 9.2 encoding, style * PLAYER_OUTFIT_COLOR_COUNT + color, so saves stay compatible.
// Only color 0 of each regional style is written now; NormalizePlayerAppearance maps
// every older value onto one of the three canonical values.
#define PLAYER_OUTFIT_STYLE_ORIGINAL 0 // legacy 9.2 value, read as Hoenn
#define PLAYER_OUTFIT_STYLE_KANTO 1
#define PLAYER_OUTFIT_STYLE_JOHTO 2
#define PLAYER_OUTFIT_STYLE_HOENN 3
#define PLAYER_OUTFIT_STYLE_COUNT 4
#define PLAYER_OUTFIT_COLOR_COUNT 6 // legacy 9.2 color slots, ignored since 9.4

#define PLAYER_APPEARANCE_HOENN (PLAYER_OUTFIT_STYLE_HOENN * PLAYER_OUTFIT_COLOR_COUNT)
#define PLAYER_APPEARANCE_JOHTO (PLAYER_OUTFIT_STYLE_JOHTO * PLAYER_OUTFIT_COLOR_COUNT)
#define PLAYER_APPEARANCE_KANTO (PLAYER_OUTFIT_STYLE_KANTO * PLAYER_OUTFIT_COLOR_COUNT)
#define PLAYER_APPEARANCE_COUNT 3
#define PLAYER_APPEARANCE_DEFAULT PLAYER_APPEARANCE_HOENN

enum PlayerOutfitPaletteLayout
{
    OUTFIT_PALETTE_OVERWORLD,
    OUTFIT_PALETTE_FRONT,
    OUTFIT_PALETTE_BACK,
};

u16 NormalizePlayerAppearance(u16 value);
u16 GetPlayerAppearanceByIndex(u8 index);
u8 GetPlayerAppearanceIndex(u16 value);
u16 GetEquippedPlayerOutfit(void);
u16 GetOutfitGraphicsId(u16 selection, u16 originalGraphicsId);
u16 GetOriginalOutfitGraphicsId(u16 graphicsId);
enum TrainerPicID GetOutfitTrainerPic(u16 selection, enum Gender gender);
enum TrainerPicID GetEquippedOutfitTrainerPic(void);
u16 GetOutfitPaletteTag(u16 selection, enum Gender gender);
void LoadOutfitPalette(u16 selection, enum Gender gender, enum PlayerOutfitPaletteLayout layout, u16 offset);
const u8 *GetOutfitStyleName(u16 selection);
bool8 OpenPlayerOutfitPicker(bool8 intro, void (*callback)(bool8 confirmed));
void ShowPlayerWardrobe(void);
u16 CreateEquippedOutfitTrainerSprite(s16 x, s16 y, u8 paletteSlot, u16 paletteTag);

#endif
