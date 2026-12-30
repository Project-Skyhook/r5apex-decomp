#pragma once
#include "tier0/platform.h"
#include <xmmintrin.h>

extern "C"
{
    extern u32 g_Off_142387ae0;
    extern u32 g_Off_1423877c8;
    extern u32 g_Off_142386ba8;
}

namespace EffectDuration
{
template<int LifeOffset, int StartOffset>
static FORCEINLINE float Remaining(u8* self)
{
    u8* ctx = *reinterpret_cast<u8**>(self + 0x18);
    u8* ent = *reinterpret_cast<u8**>(self + 0x08);
    float t = *reinterpret_cast<float*>(ctx + g_Off_142387ae0);
    float maxLife = *reinterpret_cast<float*>(ent + LifeOffset);
    if (t >= 0.0f)
    {
        float rem = (t + *reinterpret_cast<float*>(ent + StartOffset))
            - *reinterpret_cast<float*>(ctx + g_Off_1423877c8)
            - *reinterpret_cast<float*>(ctx + g_Off_142386ba8);
        maxLife = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(maxLife), _mm_set_ss(rem)));
    }
    return maxLife;
}
}
