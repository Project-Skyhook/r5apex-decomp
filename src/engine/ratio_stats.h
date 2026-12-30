#pragma once

#include "tier0/platform.h"

struct RatioStats
{
    u8  m_pad00[0xE60];
    u64 m_nTotal; // +0xE60
    u8  m_padE68[0xC18];
    s32 m_nCount; // +0x1A80
};

#ifdef RATIO_STATS_IMPLEMENTATION
extern "C"
#else
static DECOMP_NOINLINE
#endif
f32 RatioStats_GetRatio(const RatioStats* p)
{
    if (p->m_nTotal == 0 && p->m_nCount == 0)
        return 0.0f;
    return (f32)p->m_nCount / (f32)(p->m_nTotal + (u64)(s64)p->m_nCount);
}
