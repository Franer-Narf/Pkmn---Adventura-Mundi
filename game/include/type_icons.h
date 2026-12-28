#ifndef GUARD_TYPE_ICONS_H
#define GUARD_TYPE_ICONS_H

void LoadTypeIcons(enum BattlerId battler);

#define TYPE_ICON_TAG 0x2720
#define TYPE_ICON_TAG_2 0x2721
#define TYPE_ICON_TILES 4 // 16x16

#define tMonPosition      data[0]
#define tBattlerId        data[1]
#define tOffsetX          data[2]

#define TYPE_ICON_1_FRAME(monType) ((monType - 1) * TYPE_ICON_TILES)
#define TYPE_ICON_2_FRAME(monType) ((monType - 11) * TYPE_ICON_TILES)

#endif // GUARD_TYPE_ICONS_H
