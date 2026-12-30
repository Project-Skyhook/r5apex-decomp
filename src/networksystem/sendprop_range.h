#pragma once

#include "tier0/platform.h"

#pragma float_control(precise, on)
extern "C" inline DECOMP_NOINLINE void SendProxy_AdjustRange(float* pMin, float* pMax, int32 flags, int32 nBits)
{
    if (flags & 4)
        return;
    if (flags & 0x10)
    {
        *pMin = (*pMax - *pMin) / (float)(1 << nBits) + *pMin;
    }
    else if (flags & 8)
    {
        *pMax = *pMax - (*pMax - *pMin) / (float)(1 << nBits);
    }
}
#pragma float_control(precise, off)
