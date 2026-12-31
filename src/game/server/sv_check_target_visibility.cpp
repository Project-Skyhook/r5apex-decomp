// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/server/weapon_trace.h"
#include <math.h>

extern "C" void* g_TraceFilterMethods_1414F5BE0;
extern "C" void CalcAbsolutePosition_140D00790(byte*);

static FORCEINLINE void EnsurePosition(byte* self)
{
    if (byte(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsolutePosition_140D00790(self);
}

// @decomp va=0x140e07fc0 symbol=CheckTargetVisibility_140E07FC0 status=cleaned name=CheckTargetVisibility subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CheckTargetVisibility_140E07FC0(byte* self, byte* target)
{
    using GetEyePosFn = void (*)(byte*, TraceVector*);
    alignas(16) TraceVector start;
    (*reinterpret_cast<GetEyePosFn**>(self))[0x4c8 / 8](self, &start);

    float ex = *reinterpret_cast<float*>(target + 0x56c);
    float ey = *reinterpret_cast<float*>(target + 0x570);
    float ez = *reinterpret_cast<float*>(target + 0x574);
    TraceVector end(ex + *reinterpret_cast<float*>(target + 0x444), ey + *reinterpret_cast<float*>(target + 0x448), ez + *reinterpret_cast<float*>(target + 0x44c));
    float dist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss((end.y - start.y) * (end.y - start.y) + (end.x - start.x) * (end.x - start.x) + (end.z - start.z) * (end.z - start.z))));
    float maxDist = *reinterpret_cast<float*>(self + 0xb38);
    if (!(maxDist > dist) && maxDist != -1.0f)
        return false;
    if (!*reinterpret_cast<bool*>(self + 0xb94))
        return true;

    TraceFilterSimple filter;
    filter.pEntity = target;
    filter.vtable = &g_TraceFilterMethods_1414F5BE0;
    filter.pad20 = 0;
    filter.pad18 = 0;

    Trace tr;
    Ray ray;
    float x = ray.delta.x = end.x - start.x;
    float y = ray.delta.y = end.y - start.y;
    float z = ray.delta.z = end.z - start.z;
    ray.isSwept = y * y + x * x + z * z != 0.f;
    Engine*& engine = g_ServerTrace_14D4EC380;
    using TraceFn = void (*)(Engine*, Ray*, int, void*, Trace*);
    auto& __restrict table = *reinterpret_cast<TraceFn**>(engine);
    ray.b = ray.c = ray.d = 0.f;
    ray.a = 0.f;
    ray.e = 0.f;
    ray.axis = _mm_set_ps(0, 1, 0, 0);
    ray.transform = nullptr;
    ray.isRay = true;
    ray.flags = 0;
    ray.type = 0;
    ray.clear[1] = 0;
    ray.clear[0] = 0;
    ray.pad = 0;
    ray.mode = 0;
    ray.start.x = start.x;
    ray.start.y = start.y;
    ray.start.z = start.z;
    filter.pad08 = 0;
    table[3](engine, &ray, 0x423b, &filter, &tr);

    DrawTrace(tr, end);
    if (tr.fraction == 1.0f && !tr.startSolid)
        return true;
    return false;
}
