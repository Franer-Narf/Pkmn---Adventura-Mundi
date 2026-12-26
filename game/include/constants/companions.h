#ifndef GUARD_CONSTANTS_COMPANIONS_H
#define GUARD_CONSTANTS_COMPANIONS_H

// What Companion_ScrStart leaves in VAR_RESULT.
#define COMPANION_TALK_AGAIN    0 // Already met here: one closing line.
#define COMPANION_TALK_MEETING  1
#define COMPANION_TALK_GIFT     2 // A gift that did not fit in the Bag.
#define COMPANION_TALK_SUNSET   3
#define COMPANION_TALK_PROPOSAL 4 // Franer and Ari, on the summit of the island.

// What Companion_ScrGetActivity leaves in VAR_RESULT.
#define COMPANION_ACTIVITY_CHAT   0
#define COMPANION_ACTIVITY_GIFT   1
#define COMPANION_ACTIVITY_BATTLE 2
#define COMPANION_ACTIVITY_COUNT  3

// Rosters, in the order of the cases of Companion_EventScript_Battle.
#define COMPANION_BATTLE_MAY     0 // + VAR_STARTER_MON
#define COMPANION_BATTLE_BRENDAN 3 // + VAR_STARTER_MON
#define COMPANION_BATTLE_LEAF    6
#define COMPANION_BATTLE_LYRA    7
#define COMPANION_BATTLE_RED     8
#define COMPANION_BATTLE_ETHAN   9

// Lines chosen by the state of the friendship, for Companion_ScrGetText.
#define COMPANION_LINE_GREETING 0
#define COMPANION_LINE_CHAT     1
#define COMPANION_LINE_GOODBYE  2
#define COMPANION_LINE_SUNSET   3 // Greeting of the sunset. Only the Hoenn companions have one.
#define COMPANION_LINES_COUNT   4 // Above it: COMPANION_LINES_COUNT + COMPANION_TEXT_*.

// Columns of gCompanionTexts (data/text/companions.inc).
#define COMPANION_TEXT_GREET_ROUTE104        0
#define COMPANION_TEXT_GREET_VERDANTURF      1
#define COMPANION_TEXT_GREET_DEWFORD         2
#define COMPANION_TEXT_GREET_MOSSDEEP        3
#define COMPANION_TEXT_GREET_ROUTE1          4
#define COMPANION_TEXT_GREET_ROUTE25         5
#define COMPANION_TEXT_GREET_CINNABAR        6
#define COMPANION_TEXT_GREET_TREASURE_BEACH  7
#define COMPANION_TEXT_GREET_ROUTE30         8
#define COMPANION_TEXT_GREET_NATIONAL_PARK   9
#define COMPANION_TEXT_GREET_AZALEA          10
#define COMPANION_TEXT_GREET_ROUTE39         11
#define COMPANION_TEXT_GREET_ISLAND1         12
#define COMPANION_TEXT_GREET_ISLAND2         13
#define COMPANION_TEXT_GREET_ISLAND3         14
#define COMPANION_TEXT_GREET_HOME1           15
#define COMPANION_TEXT_GREET_HOME2           16
#define COMPANION_TEXT_GREET_HOME3           17
#define COMPANION_TEXT_FRIEND1               18
#define COMPANION_TEXT_FRIEND2               19
#define COMPANION_TEXT_FRIEND3               20
#define COMPANION_TEXT_FRIEND4               21
#define COMPANION_TEXT_SPECIAL1              22
#define COMPANION_TEXT_SPECIAL2              23
#define COMPANION_TEXT_SPECIAL3              24
#define COMPANION_TEXT_SPECIAL4              25
#define COMPANION_TEXT_SPECIAL5              26
#define COMPANION_TEXT_TOGETHER1             27
#define COMPANION_TEXT_TOGETHER2             28
#define COMPANION_TEXT_TOGETHER3             29
#define COMPANION_TEXT_TOGETHER4             30
#define COMPANION_TEXT_TOGETHER5             31
#define COMPANION_TEXT_CONGRATULATIONS       32
#define COMPANION_TEXT_BRACELET              33
#define COMPANION_TEXT_ASK_BATTLE            34
#define COMPANION_TEXT_ACCEPT_BATTLE         35
#define COMPANION_TEXT_DECLINE_BATTLE        36
#define COMPANION_TEXT_DEFEAT                37
#define COMPANION_TEXT_AFTER_BATTLE          38
#define COMPANION_TEXT_GIFT                  39
#define COMPANION_TEXT_BAG_FULL              40
#define COMPANION_TEXT_AGAIN                 41
#define COMPANION_TEXT_GOODBYE_FRIEND        42
#define COMPANION_TEXT_GOODBYE_SPECIAL       43
#define COMPANION_TEXT_GOODBYE_INVITE        44
#define COMPANION_TEXT_GOODBYE_TOGETHER1     45
#define COMPANION_TEXT_GOODBYE_TOGETHER2     46
#define COMPANION_TEXT_GOODBYE_TOGETHER3     47
#define COMPANION_TEXT_SUNSET_ISLAND         48
#define COMPANION_TEXT_SUNSET_TOWN           49
#define COMPANION_TEXT_SUNSET_ASK            50
#define COMPANION_TEXT_SUNSET_NO             51
#define COMPANION_TEXT_SUNSET_YES            52
#define COMPANION_TEXT_SUNSET_END            53
#define COMPANION_TEXTS_COUNT                54

// Columns of gCompanionWeddingTexts and gCompanionPersonalWeddingTexts (data/text/wedding.inc).
#define COMPANION_TEXT_INVITE                        (COMPANION_TEXTS_COUNT + 0)
#define COMPANION_TEXT_HINT                          (COMPANION_TEXTS_COUNT + 1) // They need the house first.
#define COMPANION_TEXT_SUMMIT                        (COMPANION_TEXTS_COUNT + 2)
#define COMPANION_TEXT_PROPOSAL                      (COMPANION_TEXTS_COUNT + 3) // Ends with the question for the player.
#define COMPANION_TEXT_NO                            (COMPANION_TEXTS_COUNT + 4)
#define COMPANION_TEXT_PROPOSE                       (COMPANION_TEXTS_COUNT + 5) // Said by a player named Franer.
#define COMPANION_TEXT_ACCEPT                        (COMPANION_TEXTS_COUNT + 6)
#define COMPANION_TEXT_HOME                          (COMPANION_TEXTS_COUNT + 7) // Right after the wedding.
#define COMPANION_TEXT_MARRIED1                      (COMPANION_TEXTS_COUNT + 8)
#define COMPANION_TEXT_MARRIED2                      (COMPANION_TEXTS_COUNT + 9)
#define COMPANION_TEXT_MARRIED3                      (COMPANION_TEXTS_COUNT + 10)
#define COMPANION_TEXT_MARRIED4                      (COMPANION_TEXTS_COUNT + 11)
#define COMPANION_TEXT_MARRIED5                      (COMPANION_TEXTS_COUNT + 12)
#define COMPANION_TEXT_MARRIED6                      (COMPANION_TEXTS_COUNT + 13)
#define COMPANION_TEXT_MARRIED7                      (COMPANION_TEXTS_COUNT + 14)
#define COMPANION_TEXT_MARRIED8                      (COMPANION_TEXTS_COUNT + 15)
#define COMPANION_TEXT_GOODBYE_MARRIED1              (COMPANION_TEXTS_COUNT + 16)
#define COMPANION_TEXT_GOODBYE_MARRIED2              (COMPANION_TEXTS_COUNT + 17)
#define COMPANION_TEXT_GOODBYE_MARRIED3              (COMPANION_TEXTS_COUNT + 18)
#define COMPANION_TEXT_GOODBYE_MARRIED4              (COMPANION_TEXTS_COUNT + 19)
#define COMPANION_TEXT_AGAIN_MARRIED1                (COMPANION_TEXTS_COUNT + 20) // Same day again, away from home.
#define COMPANION_TEXT_AGAIN_MARRIED2                (COMPANION_TEXTS_COUNT + 21)
#define COMPANION_TEXT_AGAIN_MARRIED3                (COMPANION_TEXTS_COUNT + 22)
#define COMPANION_TEXT_AT_HOME1                      (COMPANION_TEXTS_COUNT + 23) // Same day again, in the house.
#define COMPANION_TEXT_AT_HOME2                      (COMPANION_TEXTS_COUNT + 24)
#define COMPANION_TEXT_AT_HOME3                      (COMPANION_TEXTS_COUNT + 25)
#define COMPANION_TEXT_AT_HOME4                      (COMPANION_TEXTS_COUNT + 26)
#define COMPANION_TEXT_AT_HOME5                      (COMPANION_TEXTS_COUNT + 27)
#define COMPANION_TEXT_AT_HOME6                      (COMPANION_TEXTS_COUNT + 28)
#define COMPANION_TEXT_AWAY1                         (COMPANION_TEXTS_COUNT + 29) // Instead of MARRIED* in the meetings around the regions.
#define COMPANION_TEXT_AWAY2                         (COMPANION_TEXTS_COUNT + 30)
#define COMPANION_TEXT_AWAY3                         (COMPANION_TEXTS_COUNT + 31)
#define COMPANION_TEXT_AWAY4                         (COMPANION_TEXTS_COUNT + 32)
#define COMPANION_TEXT_VOWS                          (COMPANION_TEXTS_COUNT + 33) // In the church.
#define COMPANION_TEXT_LATER                         (COMPANION_TEXTS_COUNT + 34) // Before the church.
#define COMPANION_WEDDING_TEXTS_COUNT        35

#endif // GUARD_CONSTANTS_COMPANIONS_H
