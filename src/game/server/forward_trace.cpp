// @decomp-ltcg
// @decomp-flags /fp:precise
#include "weapon_trace.h"
extern "C" void* g_TraceFilterMethods_1414F5BE0;
#include "mathlib/fast_sincos.h"

extern "C" void CalcAbsolutePosition_140D00790(byte*);

extern "C"
{
static DECOMP_NOINLINE void AngleVectors_14042C150(const Vector& angles, Vector& forward)
{
    const float rad = 0.01745329238474369f;
    __m128 yaw = MathLib::FastSinCos(angles.y * rad);
    __m128 pitch = MathLib::FastSinCos(angles.x * rad);
    float sx = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(pitch), 0x55)));
    float sy = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(yaw), 0x55)));
    forward.x = _mm_cvtss_f32(pitch) * _mm_cvtss_f32(yaw);
    forward.y = _mm_cvtss_f32(pitch) * sy;
    forward.z = -sx;
}
}

static FORCEINLINE void EnsurePosition(byte* self)
{
    if (byte(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        CalcAbsolutePosition_140D00790(self);
}

// @decomp va=0x140decf20 symbol=TraceForwardPosition status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* TraceForwardPosition(byte* self, Vector* output)
{
    EnsurePosition(self);
    auto& forward = *reinterpret_cast<TraceVector*>(self + 0xB2C);
    AngleVectors_14042C150(*reinterpret_cast<Vector*>(self + 0x45C), forward);
    float length = *reinterpret_cast<float*>(self + 0xB44);
    TraceVector delta((forward.x + forward.x) * length, (forward.y + forward.y) * length, (forward.z + forward.z) * length);
    EnsurePosition(self);
    TraceVector worldCenter = *reinterpret_cast<TraceVector*>(self + 0x450) + delta;
    EnsurePosition(self);
    const auto& start = *reinterpret_cast<const TraceVector*>(self + 0x450);
    TraceFilterSimple filter;
    filter.pEntity = self;
    filter.vtable = &g_TraceFilterMethods_1414F5BE0;
    filter.pad20 = 0;
    filter.pad18 = 0;
    Trace tr;
    Ray ray;
    float x = ray.delta.x = worldCenter.x - start.x;
    float y = ray.delta.y = worldCenter.y - start.y;
    float z = ray.delta.z = worldCenter.z - start.z;
    ray.isSwept = x * x + y * y + z * z != 0.f;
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
    table[3](engine, &ray, 0x420b, &filter, &tr);

    DrawTrace(tr, worldCenter);
    *output = tr.end;
    return output;
}
