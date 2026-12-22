#ifndef GUARD_PRIVATE_GARDEN_H
#define GUARD_PRIVATE_GARDEN_H

#include "global.h"
#include "constants/maps.h"

struct ObjectEvent;
struct Pokemon;
struct BerryTree;
struct ScriptContext;

// Map-local IDs 128..133 are temporary. Each ID denotes one active-party slot.
#define PRIVATE_GARDEN_RESIDENT_FIRST 128
#define PRIVATE_GARDEN_MEADOW_LEFT 9
#define PRIVATE_GARDEN_MEADOW_RIGHT 20
#define PRIVATE_GARDEN_MEADOW_TOP 12
#define PRIVATE_GARDEN_MEADOW_BOTTOM 17
#define PRIVATE_GARDEN_CROP_BG_PALETTE 12

bool32 PrivateGarden_IsCurrentMap(void);
bool32 PrivateGarden_IsResident(const struct ObjectEvent *objectEvent);
struct Pokemon *PrivateGarden_GetResidentMon(const struct ObjectEvent *objectEvent);
void PrivateGarden_UpdateResidents(void);

void PrivateGarden_InitCrops(void);
void PrivateGarden_CropTimeUpdate(s32 minutes);
struct BerryTree *PrivateGarden_GetCrop(u32 index);
bool32 PrivateGarden_IsFacingEmptyPlot(void);
bool32 PrivateGarden_TryWaterCrop(void);
void PrivateGarden_RedrawCrops(void);
void PrivateGarden_LoadCropTiles(void);
void PrivateGarden_LoadCropPalette(bool8 skipFaded);
void PrivateGarden_DrawCrop(s32 x, s32 y, u16 offset);
bool32 PrivateGarden_IsCropPlot(s32 x, s32 y);
void PrivateGarden_ScrInspectCrop(struct ScriptContext *ctx);
void PrivateGarden_ScrPlantCrop(struct ScriptContext *ctx);
void PrivateGarden_ScrPickCrop(struct ScriptContext *ctx);
void PrivateGarden_ScrRollWellBerry(struct ScriptContext *ctx);
void PrivateGarden_ScrEmptyWell(struct ScriptContext *ctx);
void PrivateGarden_ScrWaterCrop(struct ScriptContext *ctx);

#endif // GUARD_PRIVATE_GARDEN_H
