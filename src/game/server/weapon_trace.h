#pragma once

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct alignas(4) TraceVector : Vector
{
    TraceVector() = default;
    FORCEINLINE TraceVector(float a, float b, float c) : Vector{a, b, c} {}
    FORCEINLINE TraceVector operator+(const TraceVector& b) const
    {
        return {x + b.x, y + b.y, z + b.z};
    }
};

struct alignas(16) Trace
{
    TraceVector start;
    float startW;
    TraceVector end;
    float endW;
    TraceVector normal;
    float distance;
    float fraction;
    int flags;
    u8 pad0;
    u8 startSolid;
    u8 pad[0x26];
    u8* entity;
    u8 tail[0x118];
};

struct TraceFilterSimple
{
    void* vtable;
    u32 pad08;
    u8* pEntity;
    u64 pad18;
    u32 pad20;
};

struct TraceFilterSkipViewer : TraceFilterSimple
{
    u8* pViewer;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    TraceVector start;
    int pad;
    TraceVector delta;
    s64 clear[2];
    float a, b, c, d, e;
    __m128 axis;
    void* transform;
    int flags;
    bool isRay, isSwept;
    short reserved;
    int type, mode;
};
#pragma pack(pop)

struct Engine
{
    virtual void R0() = 0;
    virtual void R1() = 0;
    virtual void R2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
};

struct Overlay
{
    virtual void R0() = 0;
    virtual void R1() = 0;
    virtual void R2() = 0;
    virtual void R3() = 0;
    virtual void R4() = 0;
    virtual void Line(const TraceVector*, const TraceVector*, int, int, int, bool, float) = 0;
};

static FORCEINLINE void Line(const TraceVector& a, const TraceVector& b, int red, int green, float duration,
                             Overlay* overlay)
{
    if (overlay)
        overlay->Line(&a, &b, red, green, 0, true, duration);
}

} // namespace

extern "C" void Cross3D_140B76E70(const Vector&, float, int, int, int, bool, float);

extern "C" u8* g_Debug_142394A18;
extern "C" float* g_Time_142394AB8;
extern "C" Engine* g_ServerTrace_14D4EC380;
extern "C" Overlay* g_Overlay_14D4ECC50;

static FORCEINLINE Overlay* TraceLineSrv(const TraceVector& a, const TraceVector& b, int red, int green, float duration,
                                         Overlay* overlay, TraceVector& hit, Trace& trace)
{
    if (overlay)
    {
        overlay->Line(&a, &b, red, green, 0, true, duration);
        hit.z = trace.end.z;
        hit.y = trace.end.y;
        hit.x = trace.end.x;
        _ReadBarrier();
        overlay = g_Overlay_14D4ECC50;
    }
    return overlay;
}

static FORCEINLINE void DrawTrace(Trace& tr, const TraceVector& worldCenter)
{
    if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6C))
    {
        float duration = g_Time_142394AB8[0x68 / 4];
        TraceVector offset = {0, 0, .1f};
        TraceVector hit = tr.end;
        Overlay* overlay = TraceLineSrv(tr.start + offset, tr.end + offset, 0, 255, duration, g_Overlay_14D4ECC50, hit, tr);
        if (tr.fraction < 1.f)
            Line(hit + offset, worldCenter + offset, 255, 0, duration, overlay);
        Cross3D_140B76E70(tr.start, 2.f, 0, 255, 0, true, duration);
    }
}
