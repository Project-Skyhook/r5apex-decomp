// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

extern "C" u32            g_Off_142387588;
extern "C" u32            g_Off_142387200;
extern "C" bool  Player_CheckCone_140bf0a90(void* player);
extern "C" float Obj_GetMax_140ba2ba0(void* obj);
extern "C" float Obj_GetMin_140ba2aa0(void* obj);

// @decomp va=0x140b8b6b0 symbol=MoveHelper_CalcScale_140B8B6B0 status=cleaned name=MoveHelper_CalcScale subsys=server_and_world
extern "C" DECOMP_NOINLINE float MoveHelper_CalcScale_140B8B6B0(u8* self, float dist)
{
    float maxDist = *reinterpret_cast<float*>(*reinterpret_cast<u8**>(self + 0x18) + g_Off_142387588);
    if (maxDist < 0.0f)
        return 0.0f;
    u8* player = *reinterpret_cast<u8**>(self + 0x08);
    if (Player_CheckCone_140bf0a90(player))
    {
        u8* p = *reinterpret_cast<u8**>(self + 0x08);
        u8* mInput = *reinterpret_cast<u8**>(self + 0x10);
        const u64 mBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(mInput)));
        u8* m = reinterpret_cast<u8*>(mBits);
        float dot = *reinterpret_cast<float*>(p + 0x6630) * *reinterpret_cast<float*>(m + 0x7c)
                  + *reinterpret_cast<float*>(p + 0x662c) * *reinterpret_cast<float*>(m + 0x78)
                  + *reinterpret_cast<float*>(p + 0x6634) * *reinterpret_cast<float*>(m + 0x80);
        if (dot < -0.1f)
            return 0.0f;
    }
    if ((*reinterpret_cast<u8**>(self + 0x18))[g_Off_142387200])
        maxDist = 100.0f;
    __m128 zero = _mm_set_ss(0.0f);

    float d = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(dist), zero));
    if (d >= maxDist)
        return Obj_GetMax_140ba2ba0(self);
    float minVal = Obj_GetMin_140ba2aa0(self);
    float t = 1.0f - minVal * (1.0f - d / maxDist);
    return Obj_GetMax_140ba2ba0(self) * t;
}
