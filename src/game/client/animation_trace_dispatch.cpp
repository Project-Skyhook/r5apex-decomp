#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RayFilter
{
    struct Vtbl
    {
        void* (*GetObj)(RayFilter*);
    }* vtbl;
};

struct Ray
{
    __m128 start;      // 0x00
    __m128 delta;      // 0x10
    u8 pad20[0x30];
    __m128 ext;        // 0x50
    u8 pad60[0x44];
    f32 scale;         // 0xa4
    f32 f_a8;          // 0xa8
    f32 f_ac;          // 0xac
    f32 f_b0;          // 0xb0
    u32 f_b4;          // 0xb4
    RayFilter* filter; // 0xb8
    u8 padC0;
    u8 mode;          // 0xc1
};

struct TraceEngine
{
    struct Vtbl
    {
        void* pad0[134];
        void (*TraceRay)(
            TraceEngine*, void*, const __m128*, const __m128*,
            const f32*, u16, u32, s32, s32, void*, void*); // +0x430
    }* vtbl;
};

}

// @decomp va=0x1407d6c20 symbol=Trace_Dispatch_1407D6C20 status=cleaned name=TraceDispatch subsys=animation
extern "C" DECOMP_NOINLINE void Trace_Dispatch_1407D6C20(
    TraceEngine* eng, const Ray* ray, s32 a3, s32 a4, void* a5, void* a6)
{
    void* obj = ray->filter ? ray->filter->vtbl->GetObj(ray->filter) : nullptr;
    __m128 start = _mm_load_ps(ray->start.m128_f32);
    __m128 p0 = _mm_add_ps(start, ray->delta);
    __m128 p1 = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(ray->scale), ray->ext), p0);
    f32 vec[3] = { ray->f_a8, ray->f_ac, ray->f_b0 };
    eng->vtbl->TraceRay(eng, obj, &p0, &p1, vec, ray->mode, ray->f_b4, a3, a4, a5, a6);
}
