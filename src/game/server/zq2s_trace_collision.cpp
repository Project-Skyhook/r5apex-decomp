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
    u8 prefix[0x10];
    Vector end;
    u8 gap1[0x14];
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
extern "C" void Particles_ApplyFade_140B37D60(Trace*, Vector*);

extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
}


// @decomp va=0x140c41f70 symbol=TraceCollision_140C41F70 status=cleaned name=sub_140c41f70 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TraceCollision_140C41F70(byte* entity, Vector* start, Vector* end,
    int mask, void* filter, Trace* trace)
{
    byte* collision;
    if (entity[0x308] == 7 && (collision = *reinterpret_cast<byte**>(entity + 0x3b8)) != nullptr)
    {
        auto owner = *reinterpret_cast<byte**>(collision + 8);
        auto* __restrict body = **reinterpret_cast<byte***>(owner + 0xd0);
        Vector center = *reinterpret_cast<Vector*>(body + 0x2e9c);
        auto* __restrict pos = *reinterpret_cast<Vector**>(body + 0x80);
        Vector origin = *pos;
        Vector offset = {center.x - origin.x, center.y - origin.y, center.z - origin.z};
        float radius = *reinterpret_cast<float*>(body + 0x2ea8);
        radius = radius >= 1.0f ? radius * 0.9f : 0.0f;
        int flags = entity[0x354];
        Vector mins = {-radius, -radius, -radius};
        Vector maxs = {radius, radius, radius};
        Vector first = {offset.x + start->x, offset.y + start->y, offset.z + start->z};
        Vector last = {offset.x + end->x, offset.y + end->y, offset.z + end->z};
        Vector up = {0, 0, 1};
        Ray ray;
        ray.transform = nullptr;
        InitHullRay_140229510(&ray, &first, &last, &mins, &maxs, &up);
        ray.low = flags;
        ray.tail = 0;
        g_EngineTrace_14D4EC380->TraceRay(&ray, mask, filter, trace);
        if (*reinterpret_cast<int*>(g_Debug_142394A18 + 0x6c))
            Particles_ApplyFade_140B37D60(trace, &last);
        trace->end.x -= offset.x;
        trace->end.y -= offset.y;
        trace->end.z -= offset.z;
        return true;
    }
    return false;
}
