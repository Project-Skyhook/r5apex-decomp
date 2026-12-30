// @decomp-flags /fp:precise
#include "weapon_trace.h"

extern "C" void CollisionToWorld_140B37FC0(u8* pCol, const TraceVector* pLocal, TraceVector* pWorld);
struct C_CollisionProperty;
extern "C" bool C_CollisionProperty_IsPointInBounds(C_CollisionProperty* pCol, const Vector* pPoint);
extern "C" void* g_TraceFilterMethods_1414F16B0;

static FORCEINLINE void InitDelta(Ray& ray, const TraceVector& start, const TraceVector& worldCenter)
{
    float x = ray.delta.x = worldCenter.x - start.x;
    float y = ray.delta.y = worldCenter.y - start.y;
    float z = ray.delta.z = worldCenter.z - start.z;
    ray.isSwept = x * x + y * y + z * z != 0.f;
}

static FORCEINLINE void InitRayExtents(Ray& ray)
{
    ray.b = ray.c = ray.d = 0.f;
    ray.a = 0.f;
    ray.e = 0.f;
    ray.axis = _mm_set_ps(0, 1, 0, 0);
}

// Checks whether a server weapon has a clear line of sight from the viewer's eye position to its bounds center.
// @decomp va=0x140ffe220 symbol=CWeaponX_HasLOSFromViewer status=cleaned name=CWeaponX_HasLOSFromViewer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CWeaponX_HasLOSFromViewer(u8* self, u8* viewer, int mask, u8** ppHit)
{
    u8* col = self + 0x328;
    const TraceVector* mins = reinterpret_cast<const TraceVector*>(col + 0x10);
    const TraceVector* maxs = reinterpret_cast<const TraceVector*>(col + 0x1C);
    alignas(8) TraceVector start;
    alignas(8) TraceVector worldCenter;
    Trace tr;
    {
        alignas(8) TraceVector transformed;
        {
            alignas(8) TraceVector localCenter;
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
    InitDelta(ray, start, worldCenter);
    Engine*& engine = g_ServerTrace_14D4EC380;
    using TraceFn = void (*)(Engine*, Ray*, int, void*, Trace*);
    auto& __restrict table = *reinterpret_cast<TraceFn**>(engine);
    InitRayExtents(ray);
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
    alignas(8) TraceVector start, direction;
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
    InitRayExtents(ray);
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

extern "C" void* g_TraceFilterMethods_1414EDE28;

// @decomp va=0x140d66730 symbol=HasClearPathToViewer status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool HasClearPathToViewer(u8* self, u8* viewer)
{
    if (!self || !viewer)
        return false;
    alignas(8) TraceVector start, worldCenter;
    auto* physics = *reinterpret_cast<u8**>(self + 0x3b8);
    if (physics)
    {
        Vector angles;
        using GetPose = void (*)(u8*, TraceVector*, Vector*);
        (*reinterpret_cast<GetPose**>(physics))[0x130 / 8](physics, &start, &angles);
    }
    else
    {
        u8* col = self + 0x328;
        const Vector* mins = reinterpret_cast<const Vector*>(col + 0x10);
        const Vector* maxs = reinterpret_cast<const Vector*>(col + 0x1C);
        TraceVector local, global;
        local.x = (maxs->x - mins->x) * 0.5f + mins->x;
        local.y = (maxs->y - mins->y) * 0.5f + mins->y;
        local.z = (maxs->z - mins->z) * 0.5f + mins->z;
        CollisionToWorld_140B37FC0(col, &local, &global);
        start.x = global.x;
        start.y = global.y;
        start.z = global.z;
    }
    EyePosition_140BE1970(viewer, &worldCenter, true);
    TraceFilterSkipViewer filter;
    filter.pad08 = 0;
    filter.pEntity = viewer;
    filter.pad20 = 8;
    filter.pad18 = 0;
    filter.vtable = &g_TraceFilterMethods_1414EDE28;
    filter.pViewer = self;
    Trace tr;
    Ray ray;
    InitDelta(ray, start, worldCenter);
    Engine*& engine = g_ServerTrace_14D4EC380;
    using TraceFn = void (*)(Engine*, Ray*, int, void*, Trace*);
    auto& __restrict table = *reinterpret_cast<TraceFn**>(engine);
    InitRayExtents(ray);
    ray.transform = nullptr;
    ray.isRay = true;
    ray.type = 0;
    ray.clear[1] = 0;
    ray.clear[0] = 0;
    ray.pad = 0;
    ray.mode = 0;
    ray.flags = 0;
    ray.start.x = start.x;
    ray.start.y = start.y;
    ray.start.z = start.z;
    table[3](engine, &ray, 0x200420b, &filter, &tr);

    DrawTrace(tr, worldCenter);

    return !(tr.fraction < 1.f);
}
