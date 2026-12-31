#pragma once
#include "tier0/platform.h"

template <u32 TimeAOff, u32 TimeBOff, u32 FlagOff, u32 DurOff, class Globals>
static DECOMP_FORCEINLINE bool WeaponGraceWindow(const u8* self, const Globals* globals)
{
    f32 tA = *(const f32*)(self + TimeAOff);
    bool active = (tA > *(const f32*)(self + TimeBOff)) && (tA != 0.0f);
    if (*(const u8*)(self + FlagOff))
    {
        f32 dur = *(const f32*)(self + DurOff);
        if ((globals->m_flCurTime - tA < dur || !(dur > 0.0f)) && active)
            return true;
    }
    return false;
}
