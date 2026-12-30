// @decomp-ltcg
// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace PlayerHullCheck
{
static FORCEINLINE float LengthSquared(const Vector& v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

struct AlignedVector : Vector { float w; };

struct alignas(16) Ray
{
    AlignedVector start, delta, offset, extents, axis;
    void* transform;
    int flags;
    bool ray, swept;
    void* user;
};

static DECOMP_NOINLINE void InitRay_1401F9730(Ray& ray, const Vector& start, const Vector& end, const Vector& mins, const Vector& maxs)
{
    ray.delta.x = end.x - start.x;
    ray.delta.y = end.y - start.y;
    ray.delta.z = end.z - start.z;
    ray.transform = nullptr;
    ray.swept = LengthSquared(ray.delta) != 0;
    ray.extents.x = (maxs.x - mins.x) * 0.5f;
    ray.extents.y = (maxs.y - mins.y) * 0.5f;
    ray.extents.z = (maxs.z - mins.z) * 0.5f;
    ray.extents.w = ray.extents.z - ray.extents.x;
    ray.axis.x = ray.axis.y = ray.axis.w = 0;
    ray.axis.z = 1;
    ray.flags = 0;
    ray.user = nullptr;
    ray.ray = LengthSquared(ray.extents) < 1e-6;
    ray.offset.x = (mins.x + maxs.x) * 0.5f;
    ray.offset.y = (mins.y + maxs.y) * 0.5f;
    ray.offset.z = (mins.z + maxs.z) * 0.5f;
    ray.start.x = start.x + ray.offset.x;
    ray.start.y = start.y + ray.offset.y;
    ray.start.z = start.z + ray.offset.z;
    ray.offset.x *= -1.0f;
    ray.offset.y *= -1.0f;
    ray.offset.z *= -1.0f;
    ray.start.w = ray.delta.w = ray.offset.w = 0;
}

struct Player
{
    byte pad[0x234];
    unsigned flags;
    char gap[0x5a74 - 0x238];
    unsigned mask;
    char gap2[0x5f08 - 0x5a78];
    char* data;
    char gap3[0x6280 - 0x5f10];
    int mode;
    char gap4[0x65fc - 0x6284];
    Vector mins, maxs, duckMins, duckMaxs;
};

struct Trace
{
    AlignedVector start, end;
    char plane[16];
    float fraction;
    unsigned contents;
    bool allSolid, startSolid;
    char gap[0x60 - 0x3a];
    void* entity;
    char tail[0x180 - 0x68];
};

struct Filter { void* methods; int group; Player* ignore; Player* owner; int flags; };

struct Engine
{
    struct Methods { void* pad[3]; void (*TraceRay)(Engine*, Ray*, unsigned, Filter*, Trace*); };
    Methods* methods;
};

struct Overlay
{
    struct Methods { void* pad[5]; void (*Line)(Overlay*, const Vector&, const Vector&, int, int, int, bool, float); };
    Methods* methods;
};

struct ConVar { char pad[0x68]; float duration; int enabled; };
extern "C" unsigned g_Base_1423864AC;
extern "C" unsigned g_Mins_142387D60, g_Maxs_142387E38;
extern "C" Engine* g_Engine_14D4EC380;
extern "C" void* g_Filter_1414F5BE0[];
extern "C" Overlay* g_Overlay_14D4ECC50;
extern "C" ConVar* g_Debug_142394A18;
extern "C" ConVar* g_Duration_142394AB8;
inline const Vector* Bounds(Player* self, bool upper, unsigned base)
{
    if (self->mode != 0 && self->mode != 5)
    {
        unsigned offset = upper ? g_Maxs_142387E38 : g_Mins_142387D60;
        return reinterpret_cast<Vector*>(self->data + offset + base);
    }
    if (static_cast<unsigned char>(self->flags >> 1) & 1)
        return upper ? &self->duckMaxs : &self->duckMins;
    return upper ? &self->maxs : &self->mins;
}
}
using namespace PlayerHullCheck;

// @decomp va=0x140dd4e70 size=511 symbol=IsPlayerHullClear status=cleaned name=IsPlayerHullClear subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsPlayerHullClear(Player* self, const Vector& point)
{
    const unsigned base = g_Base_1423864AC;
    const Vector* mins = Bounds(self, false, base);
    const Vector* maxs = Bounds(self, true, base);
    Ray ray;
    ray.transform = nullptr;
    InitRay_1401F9730(ray, point, point, *mins, *maxs);
    Trace trace;
    Filter filter;
    filter.group = 0;
    filter.methods = g_Filter_1414F5BE0;
    filter.ignore = self;
    filter.flags = 8;
    filter.owner = self;
    g_Engine_14D4EC380->methods->TraceRay(g_Engine_14D4EC380, &ray, self->mask & ~0x2000000, &filter, &trace);
    if (g_Debug_142394A18->enabled)
    {
        Vector line[2] = {
            {trace.end.x + 0, trace.end.y + 0, trace.end.z + 0.1f},
            {trace.start.x + 0, trace.start.y + 0, trace.start.z + 0.1f}
        };
        if (g_Overlay_14D4ECC50)
            g_Overlay_14D4ECC50->methods->Line(g_Overlay_14D4ECC50, line[1], line[0], 255, 0, 0, true, g_Duration_142394AB8->duration);
    }
    return !trace.startSolid && !trace.allSolid && trace.fraction >= 1.0f && !trace.entity;
}
