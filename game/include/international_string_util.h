#ifndef GUARD_INTERNATIONAL_STRING_UTIL_H
#define GUARD_INTERNATIONAL_STRING_UTIL_H

#include "menu.h"
#include "list_menu.h"

void ConvertInternationalPlayerName(u8 *str);
void TVShowConvertInternationalString(u8 *dest, const u8 *src, int language);
int GetStringCenterAlignXOffset(int fontId, const u8 *str, int totalWidth);
int GetStringRightAlignXOffset(int fontId, const u8 *str, int totalWidth);
int GetStringCenterAlignXOffsetWithLetterSpacing(int fontId, const u8 *str, int totalWidth, int letterSpacing);
int GetStringWidthDifference(int fontId, const u8 *str, int totalWidth, int letterSpacing);
int GetMaxWidthInMenuTable(const struct MenuAction *actions, int numActions);
int GetMaxWidthInSubsetOfMenuTable(const struct MenuAction *actions, const u8 *actionIds, int numActions);
int Intl_GetListMenuWidth(const struct ListMenuTemplate *listMenu);
void CopyMonCategoryText(enum Species species, u8 *dest);
u8 *GetStringClearToWidth(u8 *dest, int fontId, const u8 *str, int totalStringWidth);
void PadNameString(u8 *dest, u8 padChar);
void ConvertInternationalPlayerNameStripChar(u8 *str, u8 removeChar);
void ConvertInternationalContestantName(u8 *str);
enum Language GetNicknameLanguage(u8 *str);
void FillWindowTilesByRow(int windowId, int columnStart, int rowStart, int numFillTiles, int numRows);

#define ITEM_DESCRIPTION_FONT(str) FONT_TO_FIT(str, 104)

// The Spanish ROM (tools/localization/build_es.py) is built from the same sources with -DSPANISH.
#ifdef SPANISH
#define TEXT_LANGUAGE LANGUAGE_SPANISH
#define FONT_TO_FIT(str, width) GetFontIdToFit(str, FONT_NORMAL, 0, width)
#define RELEARNER_FONT(str) GetFontIdToFit(str, FONT_NARROW, 0, 128)
#define RIBBON_TITLE_PROMPT_WIDTH 38
#define AppendPossessive(name, possessive) StringPrepend(name, possessive)
u8 *StringPrepend(u8 *dest, const u8 *prefix);
bool32 CopyTranslatedSpeech(u8 *dest, const u16 *words);
#else
#define TEXT_LANGUAGE GAME_LANGUAGE
#define FONT_TO_FIT(str, width) FONT_NORMAL
#define RELEARNER_FONT(str) FONT_NARROW
#define RIBBON_TITLE_PROMPT_WIDTH 28
#define AppendPossessive(name, possessive) StringAppend(name, possessive)
#define CopyTranslatedSpeech(dest, words) FALSE
#endif

#endif // GUARD_INTERNATIONAL_STRING_UTIL_H
