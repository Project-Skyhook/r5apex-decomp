#include "tier0/platform.h"
#include "mathlib/trace_ray.h"

namespace
{
extern "C" void* g_TraceFilterVTable_141478F30[];

struct TracerVTable
{
    u8 pad_00[0x18];
    void (*Trace)(void* tracer, Collision::Ray* ray, u32 mask, void* filter, void* result);
};

struct Tracer
{
    TracerVTable* vtbl;
};

struct TraceSetting
{
    u8 pad_00[0x6c];
    s32 value;
};

extern "C" Tracer* g_Trace_14D413E80;
extern "C" TraceSetting* g_DebugTrace_14232E468;
extern "C" void DebugTrace_1405A9CA0(void* result, const Vector* end);

struct TraceFilter
{
    void* vtbl;
    s32 flags;
    u32 pad_0c;
    const void* ignore;
    const void* callback;
    u32 group;
    u32 pad_24;
};

static FORCEINLINE Tracer* PrepareHull(Collision::Ray& ray, const volatile u32& group, const volatile u32& flags)
{
    const u32 traceGroup = group;
    const u32 traceFlags = flags;
    ray.flags = traceFlags;
    Tracer* tracer = g_Trace_14D413E80;
    ray.group = traceGroup;
    return tracer;
}
}

// @decomp va=0x1405a9d50 symbol=TraceFilteredHull_1405A9D50 status=cleaned name=TraceFilteredHull subsys=physics
extern "C" DECOMP_NOINLINE void TraceFilteredHull_1405A9D50(
    const Vector* start, const Vector* end, const Vector* mins, const Vector* maxs, const Vector* up,
    u32 flags, u32 mask, const void* ignore, u32 group, void* result, const void* callback)
{
    Collision::Ray ray;
    const s32 zero = 0;
    ray.transform = nullptr;
    InitRay_140229510(&ray, start, end, mins, maxs, up);
    const u32 mode = static_cast<const volatile u32&>(flags);
    TraceFilter filter;
    filter.vtbl = g_TraceFilterVTable_141478F30;
    filter.ignore = ignore;
    ray.group = mode;
    Tracer* tracer = g_Trace_14D413E80;
    filter.group = group;
    ray.flags = zero;
    filter.flags = zero;
    filter.callback = callback;
    tracer->vtbl->Trace(tracer, &ray, mask, &filter, result);
    if (g_DebugTrace_14232E468->value != 0)
        DebugTrace_1405A9CA0(result, end);
}

// @decomp va=0x1405a9e30 symbol=TraceHull_1405A9E30 status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE void TraceHull_1405A9E30(
    const Vector* start, const Vector* end, const Vector* mins, const Vector* maxs,
    u32 group, u32 mask, TraceFilter* filter, u32 flags, void* result)
{
    Vector up = {0, 0, 1};
    Collision::Ray ray;
    ray.transform = nullptr;
    InitRay_140229510(&ray, start, end, mins, maxs, &up);
    Tracer* tracer = PrepareHull(ray, group, flags);
    tracer->vtbl->Trace(tracer, &ray, mask, filter, result);
    if (g_DebugTrace_14232E468->value != 0)
        DebugTrace_1405A9CA0(result, end);
}
