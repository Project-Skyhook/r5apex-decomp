#pragma once

#include "tier0/platform.h"

template <class Globals, Globals*& G, u32 ValOff, u32 BurstOff, u32 AltOff, u32 FlagOff, u32 CountOff, u32 FreezeOff, u32 LastOff, u32 DelayOff, u32 RateOff>
static DECOMP_FORCEINLINE f32 WeaponRecoilDecay(const u8* self)
{
    f32 v = *(const f32*)(self + ValOff);
    if (v < 1.1920928955078125e-07f)
        return 0.0f;
    f32 now = G->simtime;
    if ((*(const s32*)(self + BurstOff) > 0 || (*(const s32*)(self + AltOff) == 0 && *(const u8*)(self + FlagOff) == 0)) &&
        *(const s32*)(self + CountOff) > 0)
    {
        now = *(const f32*)(self + FreezeOff);
    }
    f32 elapsed = (now - *(const f32*)(self + LastOff)) - *(const f32*)(self + DelayOff);
    if (!(elapsed <= 0.0f))
    {
        v -= elapsed * *(const f32*)(self + RateOff);
        if (v <= 0.0f)
            return 0.0f;
    }
    return v;
}
