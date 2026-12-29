#ifndef GUARD_COMPANIONS_H
#define GUARD_COMPANIONS_H

void Companions_OnMapLoad(void);
bool32 Companions_IsSunset(void);
u32 Companions_GetSpousePartner(void);
u32 Companions_GetSpouseTrainer(u32 partnerId);

#endif // GUARD_COMPANIONS_H
