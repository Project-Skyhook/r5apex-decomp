// Network: BSP point-leafnum lookup.
#include "tier0/platform.h"
#include <intrin.h>

extern u8* g_BspNodes_w6e;     // 0x141744e00
extern u8* g_BspPlanes_w6e;    // 0x141744e10
extern __m128 g_BspXyzMask_w6e; // 0x141320000

// @decomp va=0x1403163f0 symbol=CVEngineServer_PointLeafnum_w6e status=cleaned name=CVEngineServer::vfunc_75 subsys=network
extern "C" DECOMP_NOINLINE s32 __fastcall CVEngineServer_PointLeafnum_w6e(void* self, const float* point)
{
    (void)self;
    __m128 p = _mm_castsi128_ps(_mm_lddqu_si128((const __m128i*)point));
    u8* nodes = g_BspNodes_w6e;
    __m128 pv = _mm_and_ps(g_BspXyzMask_w6e, p);
    s32 idx = *(s32*)nodes;
    s32 nodeIdx = 0;
    if (idx != -1)
    {
        u8* planes = g_BspPlanes_w6e;
        __m128 vZero = _mm_setzero_ps();
        u8* cur = nodes;
        do
        {
            __m128 plane = _mm_loadu_ps((const float*)(planes + (u64)(u32)idx * 16));
            __m128 prod = _mm_mul_ps(plane, pv);
            __m128 t1 = _mm_add_ps(_mm_shuffle_ps(prod, prod, 0xb1), prod);
            __m128 dot = _mm_add_ps(_mm_shuffle_ps(t1, t1, 0x1b), t1);
            s32 side = _mm_movemask_ps(_mm_cmplt_ss(_mm_set_ss(dot.m128_f32[0]), vZero));
            nodeIdx = side + *(s32*)(cur + 4);
            cur = nodes + (u64)(u32)nodeIdx * 8;
            idx = *(s32*)cur;
        } while (idx != -1);
    }
    return *(s32*)(nodes + (u64)(u32)nodeIdx * 8 + 4);
}
