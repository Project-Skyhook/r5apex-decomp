// Server trace world hull.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    u32 startPadding;
    Vector delta;
    u32 deltaPadding;
    u32 offsetX;
    u64 offsetYZ;
    u32 offsetPadding;
    u32 extentX;
    u64 extentYZ;
    u64 extentPaddingAndAxisX;
    u32 axisY;
    volatile u64 axisZAndPadding;
    void* transform;
    u32 flags;
    volatile bool isRay;
    bool isSwept;
    u16 reserved;
    union
    {
        void* user;
        struct { u32 low, tail; };
    };
};
#pragma pack(pop)
struct Trace
{
    u8 prefix[0x30];
    float fraction;
    u8 reserved[5];
    bool startSolid;
    u8 gap[0x16];
    float fractionLeftSolid;
    u8 padding[0x12c];
};

struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
    virtual void TraceWorld(Ray*, int, Trace*) = 0;
};

extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" byte* g_Debug_142394A18;
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);

extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
}

// @decomp va=0x140c41ed0 symbol=TraceWorldHull_140C41ED0 status=cleaned name=TraceWorldHull subsys=server_and_world
extern "C" DECOMP_NOINLINE void TraceWorldHull_140C41ED0(Vector* start, Vector* end, Vector* mins, Vector* maxs,
    int mask, Trace* trace)
{
    Vector up = {0, 0, 1.0f};
    Ray ray;
    ray.transform = nullptr;
    InitHullRay_140229510(&ray, start, end, mins, maxs, &up);
    g_EngineTrace_14D4EC380->TraceWorld(&ray, mask, trace);
    if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
        DrawTrace_140B37D60(trace, end);
}
