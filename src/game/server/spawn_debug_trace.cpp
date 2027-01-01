extern "C" const float g_Scale_1415BBB70;
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace TraceDebugOverlayNs
{
struct Vec3
{
    float x, y, z;
};

struct Entity
{
    struct Methods
    {
        void* slots[276];
        void (*GetBounds)(Entity*, Vec3*, Vec3*);
        void* reserved;
        u32 (*GetMask)(Entity*);
    }* methods;
    u8 pad[0x230 - sizeof(void*)];
    u32 flags;
    u8 beforeOrigin[0x450 - 0x234];
    Vec3 origin;
};

struct ConVarInt
{
    u8 pad[0x6c];
    int value;
};

struct ConVarFloat
{
    u8 pad[0x68];
    float value;
};

struct DebugOverlay
{
    struct VTable
    {
        void* pad[5];
        void (*Line)(DebugOverlay*, const Vec3&, const Vec3&, int, int, int, bool, float);
    }* vt;
};

struct TraceFilter
{
    void* vt;
    int skip;
    u32 pad0c;
    u64 p10;
    u64 p18;
    int type;
};

#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vec3 start;
    u32 startPadding;
    Vec3 delta;
    u32 deltaPadding;
    Vec3 offset;
    u32 offsetPadding;
    Vec3 extent;
    u32 extentPadding;
    Vec3 axis;
    u32 axisPadding;
    void* transform;
    u32 flags;
    bool isRay;
    bool isSwept;
    u16 reserved;
    u32 low, tail;
};
#pragma pack(pop)

struct Trace
{
    Vec3 startpos;
    u8 pad0c[4];
    Vec3 endpos;
    u8 pad1c[0x14];
    float fraction;
    u8 pad34[5];
    bool startsolid;
    u8 pad3a[0x16];
    float fractionLeftSolid;
    u8 pad54[0x12c];
};

struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, u32, void*, Trace*) = 0;
};

extern "C"
{
    extern TraceEngine* g_trace_14D4EC380;
    extern ConVarInt* g_debugFlag_142394A18;
    extern ConVarFloat* g_debugDur_142394AB8;
    extern DebugOverlay* g_overlay_14D4ECC50;
    extern void* g_filterVtbl_1414F5BE0;

    void CalcAbsPosition_140D00790(Entity* self);
    void RayInit_140229510(Ray* ray, const Vec3& start, const Vec3& end, const Vec3& mins, const Vec3& maxs, const Vec3& offset);
    void DrawProbe_140B76E70(const Vec3* position, float scale, int r, int g, int b, bool noDepth, float duration);
}

static FORCEINLINE void OverlayLine(const Vec3& start, const Vec3& end, int r, int g, int b, bool noDepth, float duration)
{
    if (DebugOverlay* o = g_overlay_14D4ECC50)
        o->vt->Line(o, start, end, r, g, b, noDepth, duration);
}

}
using namespace TraceDebugOverlayNs;

static FORCEINLINE void Sum(Vec3& dst, const Vec3& v, const Vec3& off)
{
    dst.x = v.x + off.x;
    dst.y = v.y + off.y;
    dst.z = v.z + off.z;
}

// @decomp va=0x140e18c00 size=720 symbol=TraceEntityDebug_140E18C00 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool TraceEntityDebug_140E18C00(Entity* self)
{
    // The overlay reuses the ray scale and origin once the trace is complete.
    struct TracePoints
    {
        Vec3 origin;
        float padding;
        Vec3 scale, begin, end;
    } p;
    Vec3 maxs, mins;
    self->methods->GetBounds(self, &mins, &maxs);

    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);
    Vec3& origin = p.origin;
    origin = self->origin;

    u32 mask = self->methods->GetMask(self);

    TraceFilter filter;
    Trace tr;
    Vec3& scale = p.scale;
    scale.x = 0;
    scale.y = 0;
    scale.z = 1;
    Ray ray;
    ray.transform = nullptr;
    RayInit_140229510(&ray, origin, origin, mins, maxs, scale);
    ray.low = 0;
    ray.tail = 0;
    filter.skip = 0;
    filter.vt = &g_filterVtbl_1414F5BE0;
    filter.p10 = 0;
    filter.type = 8;
    filter.p18 = 0;
    g_trace_14D4EC380->TraceRay(&ray, mask, &filter, &tr);

    if (g_debugFlag_142394A18->value)
    {
        Vec3 off = { 0.0f, 0.0f, 0.1f };
        Vec3* out = &p.scale;
        const ConVarFloat* __restrict cv = g_debugDur_142394AB8;
        float dur = cv->value;
        Sum(*out, tr.endpos, off);
        Sum(p.begin, tr.startpos, off);
        OverlayLine(p.begin, *out, 0, 255, 0, true, dur);

        if (tr.fraction < 1.0f)
        {
            Sum(p.end, origin, off);
            Sum(origin, tr.endpos, off);
            OverlayLine(origin, p.end, 255, 0, 0, true, dur);
        }

        DrawProbe_140B76E70(&tr.startpos, g_Scale_1415BBB70, 0, 255, 0, true, dur);
    }

    return tr.startsolid;
}
