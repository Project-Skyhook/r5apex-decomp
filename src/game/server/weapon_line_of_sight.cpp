// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct TraceVector : Vector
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

extern "C" void CollisionToWorld_140B37FC0(u8* pCol, const TraceVector* pLocal, TraceVector* pWorld);
struct C_CollisionProperty;
extern "C" bool C_CollisionProperty_IsPointInBounds(C_CollisionProperty* pCol, const Vector* pPoint);
extern "C" void Cross3D_140B76E70(const Vector&, float, int, int, int, bool, float);

extern "C" void* g_TraceFilterMethods_1414F16B0;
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

// Checks whether a server weapon has a clear line of sight from the viewer's eye position to its bounds center.
// @decomp va=0x140ffe220 symbol=CWeaponX_HasLOSFromViewer status=cleaned name=CWeaponX_HasLOSFromViewer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CWeaponX_HasLOSFromViewer(u8* self, u8* viewer, int mask, u8** ppHit)
{
    u8* col = self + 0x328;
    const TraceVector* mins = reinterpret_cast<const TraceVector*>(col + 0x10);
    const TraceVector* maxs = reinterpret_cast<const TraceVector*>(col + 0x1C);
    TraceVector start;
    TraceVector worldCenter;
    Trace tr;
    {
        TraceVector transformed;
        {
            TraceVector localCenter;
            localCenter.x = (maxs->x - mins->x) * 0.5f + mins->x;
            localCenter.y = (maxs->y - mins->y) * 0.5f + mins->y;
            localCenter.z = (maxs->z - mins->z) * 0.5f + mins->z;

            CollisionToWorld_140B37FC0(col, &localCenter, &transformed);
        }

        using EyePosFn = void(__fastcall*)(u8*, TraceVector*);
        (*reinterpret_cast<EyePosFn**>(viewer))[0x4A8 / 8](viewer, &start);

        worldCenter = transformed;
    }
    TraceFilterSkipViewer filter;
    filter.pad08 = 0;
    filter.pEntity = self;
    filter.pad20 = 0;
    filter.pad18 = 0;
    filter.pViewer = viewer;
    filter.vtable = &g_TraceFilterMethods_1414F16B0;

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
    ray.type = 0;
    ray.clear[1] = 0;
    ray.clear[0] = 0;
    ray.pad = 0;
    ray.mode = 2;
    ray.flags = 0;
    ray.start.x = start.x;
    ray.start.y = start.y;
    ray.start.z = start.z;
    table[3](engine, &ray, mask, &filter, &tr);

    DrawTrace(tr, worldCenter);

    if ((tr.fraction == 1.f && !tr.startSolid) || tr.entity == self ||
        C_CollisionProperty_IsPointInBounds(reinterpret_cast<C_CollisionProperty*>(col), &tr.end))
        return true;
    if (ppHit)
        *ppHit = tr.entity;
    return false;
}

extern "C" void* g_TraceFilterMethods_1414F5BE0;
extern "C" u8* g_World_14D4ECEF8;
extern "C" void EyePosition_140BE1970(u8*, TraceVector*, bool);
extern "C" void EyeAngles_140BE0A20(u8*, TraceVector*);
extern "C" void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);

// @decomp va=0x140dc2000 symbol=FindEntityAlongView status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* FindEntityAlongView(u8* player)
{
    TraceVector start, direction;
    using CameraFn = bool (*)(Overlay*, TraceVector*, TraceVector*);
    auto* overlay = g_Overlay_14D4ECC50;
    if (!overlay || !(*reinterpret_cast<CameraFn**>(overlay))[31](overlay, &start, &direction))
    {
        TraceVector origin;
        EyePosition_140BE1970(player, &origin, true);
        start.x = origin.x;
        start.y = origin.y;
        start.z = origin.z;
        TraceVector angles;
        EyeAngles_140BE0A20(player, &angles);
        AngleVectors_14042C3A0(angles, &direction, nullptr, nullptr);
    }
    TraceVector worldCenter(direction.x * 65536.f + start.x, direction.y * 65536.f + start.y, direction.z * 65536.f + start.z);
    TraceFilterSimple filter;
    filter.pEntity = player;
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
    table[3](engine, &ray, 0x200420b, &filter, &tr);

    DrawTrace(tr, worldCenter);

    if (tr.fraction == 1.f || !tr.entity || tr.entity == g_World_14D4ECEF8)
        return nullptr;
    return tr.entity;
}
