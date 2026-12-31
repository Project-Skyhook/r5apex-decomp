#pragma once

#include "tier0/platform.h"

struct GlobalVars_WEP
{
    u8 pad_00[0x10];
    f32 time;
    u8 pad_14[0x14];
    f32 m_flCurTime; // +0x28
    u8 pad_2c[0x14];
    s32 m_nTickCount; // +0x40
};

template <u32 OutOff, u32 BaseOff>
static __forceinline void UpdateTickRamp_Impl_WEP(u8* self, GlobalVars_WEP* gp)
{
    if (!*(u8*)(self + BaseOff))
        return;
    s32 tick = gp->m_nTickCount;
    s32 endTick = *(s32*)(self + BaseOff + 0x18);
    f32 val;
    if (tick >= endTick)
    {
        val = *(f32*)(self + BaseOff + 0x1c);
    }
    else
    {
        s32 midTick = *(s32*)(self + BaseOff + 0x10);
        if (tick >= midTick)
        {
            f32 midVal = *(f32*)(self + BaseOff + 0x14);
            f32 endVal = *(f32*)(self + BaseOff + 0x1c);
            val = ((f32)(tick - midTick) / (f32)(endTick - midTick)) * (endVal - midVal) + midVal;
        }
        else if (tick >= *(s32*)(self + BaseOff + 0x08))
        {
            val = *(f32*)(self + BaseOff + 0x0c);
        }
        else
        {
            val = *(f32*)(self + BaseOff + 0x04);
        }
    }
    *(f32*)(self + OutOff) = val;
}
