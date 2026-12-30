// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>

extern "C"
{
    extern u32 g_Off_142387ae0;
    extern u32 g_Off_1423877c8;
    extern u32 g_Off_142386ba8;
}

// @decomp va=0x140b9f680 symbol=GetRemainingDuration_140B9F680 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE float GetRemainingDuration_140B9F680(u8* self)
{
    u8* ctx = *reinterpret_cast<u8**>(self + 0x18);
    u8* ent = *reinterpret_cast<u8**>(self + 0x08);
    float t = *reinterpret_cast<float*>(ctx + g_Off_142387ae0);
    float maxLife = *reinterpret_cast<float*>(ent + 0x664c);
    if (t >= 0.0f)
    {
        float rem = (t + *reinterpret_cast<float*>(ent + 0x5da0))
            - *reinterpret_cast<float*>(ctx + g_Off_1423877c8)
            - *reinterpret_cast<float*>(ctx + g_Off_142386ba8);
        return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(maxLife), _mm_set_ss(rem)));
    }
    return maxLife;
}
