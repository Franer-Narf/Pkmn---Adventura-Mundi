#ifndef GUARD_WILD_SCALING_H
#define GUARD_WILD_SCALING_H

u32 GetWildLevelReference(void);
u32 RollScaledWildLevel(enum Species species, u32 reference);

#if TESTING
void GetWildLevelBounds(enum Species species, u32 *minimum, u32 *maximum);
u32 RollWildLevelInRange(u32 reference, u32 minimum, u32 maximum);
#endif

#endif
