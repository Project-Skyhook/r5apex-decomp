// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <emmintrin.h>
#include <math.h>
#include <float.h>
#include <string.h>

// --- Merged from ce1_ambient_setters.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetAmbientRadius, SetAmbientController.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct AmbientEntity
{
    struct Methods
    {
        void* reserved[8];
        const Vector3* (*Origin)(AmbientEntity*);
    }* methods;
    byte reserved08[0xa00 - 8];
    float radius;
    byte reservedA04[0x24];
    unsigned controller;
};

struct ControllerEntity
{
    byte reserved[8];
    unsigned reference;
};

extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1405e2f00 symbol=SetAmbientRadius_1405E2F00 status=cleaned name=SetAmbientRadius subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAmbientRadius_1405E2F00(AmbientEntity* entity, float radius)
{
    if (radius < 0.0f)
        return Warning_1408DDB70("Negative radius set for AmbientGeneric at ( %g %g %g ).\n",
            entity->methods->Origin(entity)->x, entity->methods->Origin(entity)->y, entity->methods->Origin(entity)->z);

    entity->radius = radius;
}

// @decomp va=0x1405e2f90 symbol=SetAmbientController_1405E2F90 status=cleaned name=SetAmbientController subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAmbientController_1405E2F90(AmbientEntity* entity, const ControllerEntity* controller)
{
    if (!controller)
        return Warning_1408DDB70("Invalid entity set as CodeValue controller entity for AmbientGeneric at ( %g %g %g ).\n",
            entity->methods->Origin(entity)->x, entity->methods->Origin(entity)->y, entity->methods->Origin(entity)->z);

    entity->controller = controller->reference;
}
} // namespace src_u0

// --- Merged from ce1_angle_component.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetAngleComponent.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    byte reserved[0x164];
    float angles[3];
};

extern "C" float Mod_141201D94(float, float);
extern "C" void InvalidatePhysics_1407D7E40(ClientEntity*, int);
}

// @decomp va=0x14061f350 symbol=SetAngleComponent_14061F350 status=cleaned name=SetAngleComponent subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAngleComponent_14061F350(ClientEntity* entity, int axis, float value)
{
    float angle = Mod_141201D94(value, 360.0f);
    if (angle > 180.0f)
        angle += -360.0f;
    else if (angle < -180.0f)
        angle += 360.0f;

    if (entity->angles[axis] != angle)
    {
        InvalidatePhysics_1407D7E40(entity, 2);
        entity->angles[axis] = angle;
    }
}
} // namespace src_u1

// --- Merged from ce1_clip_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClipScreenPositionToBox.
// ---------------------------------------------------------------------------

// @decomp va=0x1405c4ca0 symbol=ClipScreenPositionToBox status=cleaned name=ClipScreenPositionToBox subsys=client_entities
extern "C" DECOMP_NOINLINE bool ClipScreenPositionToBox(int& x, int& y, int left, int right, int top, int bottom)
{
    float centerX = (left + right) * 0.5f;
    float centerY = (top + bottom) * 0.5f;
    float dx = x - centerX;
    float dy = y - centerY;
    float xMin = left - centerX;
    float xMax = right - centerX;
    float yMin = top - centerY;
    float yMax = bottom - centerY;
    bool clipped = false;
    if (dx < xMin)
    {
        dy *= xMin / dx;
        dx = xMin;
        clipped = true;
    }
    else if (dx > xMax)
    {
        dy *= xMax / dx;
        dx = xMax;
        clipped = true;
    }
    if (dy < yMin)
    {
        dx *= yMin / dy;
        dy = yMin;
        clipped = true;
    }
    else if (dy > yMax)
    {
        dx *= yMax / dy;
        dy = yMax;
        clipped = true;
    }
    if (clipped)
    {
        x = int(dx + centerX + 0.5f);
        y = int(dy + centerY + 0.5f);
    }
    return clipped;
}
} // namespace src_u2

// --- Merged from ce1_compare_render_records.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CompareRenderRecords.
// ---------------------------------------------------------------------------

namespace
{
struct RenderRecord
{
    byte reserved[0x1c];
    float depth;
    bool priority;
};
}

// @decomp va=0x1405ca730 symbol=CompareRenderRecords_1405CA730 status=cleaned name=CompareRenderRecords subsys=client_entities
extern "C" DECOMP_NOINLINE int CompareRenderRecords_1405CA730(const RenderRecord* const* lhs, const RenderRecord* const* rhs)
{
    const RenderRecord* left = *lhs;
    const RenderRecord* right = *rhs;
    if (left->priority != right->priority)
        return left->priority ? -1 : 1;

    if (left->depth < right->depth)
        return -1;
    return left->depth > right->depth;
}
} // namespace src_u3

// --- Merged from ce1_entity_axes.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetEntityAxes.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct ClientEntity
{
    byte reserved[0x870];
    float orientation[3][4];
};

extern "C" void ComputeOrigin_14061F810(ClientEntity*);

FORCEINLINE void GetColumn(const ClientEntity* entity, Vector3* out, int column)
{
    out->x = entity->orientation[0][column];
    out->y = entity->orientation[1][column];
    out->z = entity->orientation[2][column];
}
}

// @decomp va=0x140617b60 symbol=GetEntityAxes_140617B60 status=cleaned name=GetEntityAxes subsys=client_entities
extern "C" DECOMP_NOINLINE void GetEntityAxes_140617B60(ClientEntity* entity, Vector3* forward, Vector3* right, Vector3* up)
{
    ComputeOrigin_14061F810(entity);
    if (forward)
        GetColumn(entity, forward, 0);

    if (right)
    {
        GetColumn(entity, right, 1);
        right->x *= -1.0f;
        right->y *= -1.0f;
        right->z *= -1.0f;
    }

    if (up)
        GetColumn(entity, up, 2);
}
} // namespace src_u4

// --- Merged from ce1_health_fraction.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetHealthFraction.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    byte reserved[0x3e0];
    int health;
    byte reserved3E4[0x510 - 0x3e4];
    int maxHealth;
};
}

// @decomp va=0x140617b20 symbol=GetHealthFraction_140617B20 status=cleaned name=GetHealthFraction subsys=client_entities
extern "C" DECOMP_NOINLINE float GetHealthFraction_140617B20(const ClientEntity* entity)
{
    if (!entity->maxHealth)
        return 1.0f;
    const float fraction = static_cast<float>(entity->health) / static_cast<float>(entity->maxHealth);
    if (fraction < 0.0f)
        return 0.0f;
    return 1.0f < fraction ? 1.0f : fraction;
}
} // namespace src_u5

// --- Merged from ce1_offset_proxy.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ApplyVelocityProxy.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct ProxyData
{
    byte reserved[0x20];
    Vector3 value;
};

struct ClientEntity
{
    byte reserved[0x41c];
    Vector3 velocity;
};

extern "C" void InvalidatePhysics_1407D7E40(ClientEntity*, int);
}

// @decomp va=0x14060a010 symbol=ApplyVelocityProxy_14060A010 status=cleaned name=ApplyVelocityProxy subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyVelocityProxy_14060A010(const ProxyData* data, ClientEntity* entity)
{
    const float z = data->value.z;
    const float y = data->value.y;
    const float x = data->value.x;

    if (x != entity->velocity.x || y != entity->velocity.y || z != entity->velocity.z)
    {
        InvalidatePhysics_1407D7E40(entity, 4);
        entity->velocity.x = x;
        entity->velocity.y = y;
        entity->velocity.z = z;
    }
}
} // namespace src_u6

// --- Merged from ce1_perform_large.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: PerformThinkFunction.
// ---------------------------------------------------------------------------

namespace
{
struct Node
{
    unsigned handle;
    float nextTime;
    int lastTime;
    int iteration;
    u16 prev;
    u16 next;
};
struct List
{
    Node* nodes;
    byte storage[16];
    u16 head, tail;
    u16 freeHead, count;
};
struct Request
{
    int key;
    u16 index;
    float time;
};
struct Manager
{
    void* vtable;
    List list;
    byte reserved[16];
    Request* pending;
    byte padding[28];
    bool iterating;
};
struct Target
{
    struct Methods
    {
        void* slots[2];
        void (*ClientThink)(Target*);
        u16 (*GetIndex)(Target*);
        void (*SetIndex)(Target*, u16);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* slots[7];
        Target* (*GetTarget)(Entity*);
    }* methods;
};
struct Registry
{
    struct Methods
    {
        void* slots[3];
        Entity* (*Find)(Registry*, const unsigned*);
    }* methods;
};
extern "C" Registry g_Registry_1421B3FA8;
extern "C" int Append_1406987A0(Request**);
extern "C" void Unlink_1406B66E0(List*, u16);
}

extern "C" void RemoveThinkable_1405D6C30(Manager*, unsigned*);
extern "C" u16 AllocateNode_1406B6780(List*);
struct Globals
{
    byte reserved[16];
    int curtime;
};
extern "C" Globals* g_Globals_14171F448;

static FORCEINLINE Target* GetThinkable(unsigned& handle)
{
    Entity* entity = g_Registry_1421B3FA8.methods->Find(&g_Registry_1421B3FA8, &handle);
    return entity ? entity->methods->GetTarget(entity) : nullptr;
}

// @decomp va=0x1405d6ca0 symbol=PerformThinkFunction_1405D6CA0 status=cleaned name=PerformThinkFunction subsys=client_entities
extern "C" DECOMP_NOINLINE void PerformThinkFunction_1405D6CA0(Manager* mgr, Node* entry)
{
    unsigned handle = entry->handle;
    Target* target = GetThinkable(handle);
    if (!target)
    {
        handle = entry->handle;
        RemoveThinkable_1405D6C30(mgr, &handle);
        return;
    }
    if (entry->nextTime == -1293.0f)
        target->methods->ClientThink(target);
    else if (entry->nextTime == 3.402823466e+38F)
    {
        handle = entry->handle;
        RemoveThinkable_1405D6C30(mgr, &handle);
    }
    else
    {
        entry->nextTime = 3.402823466e+38F;
        target->methods->ClientThink(target);
    }
    entry->lastTime = g_Globals_14171F448->curtime;
}
} // namespace src_u7

// --- Merged from ce1_physics_invalidation.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetOrigin, SetAngles, SetVelocity, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct ClientEntity
{
    struct Methods
    {
        void* reserved[101];
        void (*Update)(ClientEntity*);
    }* methods;
    byte reserved08[0x150];
    Vector3 origin;
    Vector3 angles;
    byte reserved170[0x3ec - 0x170];
    unsigned flags;
    byte reserved3F0[0x41c - 0x3f0];
    Vector3 velocity;
    Vector3 networkAngles;
};

extern "C" void InvalidatePhysics_1407D7E40(ClientEntity*, int);

template<Vector3 ClientEntity::*Member, int Change>
FORCEINLINE void SetVector(ClientEntity* entity, const Vector3& value)
{
    Vector3& current = entity->*Member;
    if (value.x != current.x || value.y != current.y || value.z != current.z)
    {
        InvalidatePhysics_1407D7E40(entity, Change);
        current.x = value.x;
        current.y = value.y;
        current.z = value.z;
    }
}
}

// @decomp va=0x14061f270 symbol=SetOrigin_14061F270 status=cleaned name=SetOrigin subsys=client_entities
extern "C" DECOMP_NOINLINE void SetOrigin_14061F270(ClientEntity* entity, const Vector3& value)
{
    SetVector<&ClientEntity::origin, 1>(entity, value);
}

// @decomp va=0x14061f2e0 symbol=SetAngles_14061F2E0 status=cleaned name=SetAngles subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAngles_14061F2E0(ClientEntity* entity, const Vector3& value)
{
    SetVector<&ClientEntity::angles, 2>(entity, value);
}

// @decomp va=0x14061f3e0 symbol=SetVelocity_14061F3E0 status=cleaned name=SetVelocity subsys=client_entities
extern "C" DECOMP_NOINLINE void SetVelocity_14061F3E0(ClientEntity* entity, const Vector3& value)
{
    SetVector<&ClientEntity::velocity, 4>(entity, value);
}



// @decomp va=0x14061f450 symbol=SetTransforms_14061F450 status=cleaned name=SetTransforms subsys=client_entities
extern "C" DECOMP_NOINLINE void SetTransforms_14061F450(ClientEntity* entity, const Vector3* origin,
    const Vector3* networkAngles, const Vector3* velocity)
{
    unsigned flags = entity->flags;
    if (origin)
    {
        SetOrigin_14061F270(entity, *origin);
        flags |= 8;
    }
    if (networkAngles)
    {
        flags |= 8;
        entity->networkAngles.x = networkAngles->x;
        entity->networkAngles.y = networkAngles->y;
        entity->networkAngles.z = networkAngles->z;
    }
    if (velocity)
    {
        SetVelocity_14061F3E0(entity, *velocity);
        flags |= 8;
    }
    if (flags != entity->flags)
    {
        entity->flags = flags;
        entity->methods->Update(entity);
    }
}
} // namespace src_u8

// --- Merged from ce1_remove_large.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RemoveThinkable.
// ---------------------------------------------------------------------------

namespace
{
struct Node
{
    unsigned handle;
    float nextTime;
    int lastTime;
    int iteration;
    u16 prev;
    u16 next;
};
struct List
{
    Node* nodes;
    byte storage[16];
    u16 head, tail;
    u16 freeHead, count;
};
struct Request
{
    int key;
    u16 index;
    float time;
};
struct Manager
{
    void* vtable;
    List list;
    byte reserved[16];
    Request* pending;
    byte padding[28];
    bool iterating;
};
struct Target
{
    struct Methods
    {
        void* slots[2];
        void (*ClientThink)(Target*);
        u16 (*GetIndex)(Target*);
        void (*SetIndex)(Target*, u16);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* slots[7];
        Target* (*GetTarget)(Entity*);
    }* methods;
};
struct Registry
{
    struct Methods
    {
        void* slots[3];
        Entity* (*Find)(Registry*, const unsigned*);
    }* methods;
};
extern "C" Registry g_Registry_1421B3FA8;
extern "C" int Append_1406987A0(Request**);
extern "C" void Unlink_1406B66E0(List*, u16);
}

extern "C" void RemoveEntry_1405D6B40(Manager*, u16);
extern "C" u16 AllocateNode_1406B6780(List*);
struct Globals
{
    byte reserved[16];
    int curtime;
};
extern "C" Globals* g_Globals_14171F448;

static FORCEINLINE Target* GetThinkable(unsigned handle)
{
    Entity* entity = g_Registry_1421B3FA8.methods->Find(&g_Registry_1421B3FA8, &handle);
    return entity ? entity->methods->GetTarget(entity) : nullptr;
}

// @decomp va=0x1405d6c30 symbol=RemoveThinkable_1405D6C30 status=cleaned name=RemoveThinkable subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveThinkable_1405D6C30(Manager* mgr, unsigned* handle)
{
    Target* target = GetThinkable(*handle);
    if (target)
    {
        u16 index = target->methods->GetIndex(target);
        if (index != 0xffff)
            RemoveEntry_1405D6B40(mgr, index);
    }
}
} // namespace src_u9

// --- Merged from ce1_shadow_params.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CClientShadowMgr::vfunc_25 (GetShadowParams).
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x, y, z;
};

struct Matrix
{
    float m[16];
};

struct ShadowParams
{
    Matrix projection;
    Vector minimum;
    Vector maximum;
    float falloff;
    byte reserved5C[4];
    float textureBounds[4];
};

struct Shadow
{
    byte reserved00[0x28];
    unsigned tile;
    Vector minimum;
    Vector maximum;
    byte reserved44[4];
    float falloff;
    byte reserved4C[0x24];
    Matrix projection;
    byte reservedB0[0x90];
};

struct ShadowManager
{
    byte reserved[8];
    unsigned atlas;
    byte reserved0C[0x1c4];
    Shadow* shadows;
};

struct ShadowAtlas
{
    unsigned width;
    unsigned height;
    byte reserved[0x8020];
};

extern "C" ShadowAtlas g_Atlases_164734D00[];
extern "C" void GetTileRect_1407453A0(ShadowAtlas*, unsigned, unsigned*, unsigned*, unsigned*);
}

// @decomp va=0x1405d2790 symbol=GetShadowParams_1405D2790 status=cleaned name=CClientShadowMgr::vfunc_25 subsys=client_entities
extern "C" DECOMP_NOINLINE void GetShadowParams_1405D2790(ShadowManager* manager, u16 handle, ShadowParams* out)
{
    const Shadow& shadow = manager->shadows[handle];
    _mm_storeu_ps(&out->projection.m[0], _mm_loadu_ps(&shadow.projection.m[0]));
    _mm_storeu_ps(&out->projection.m[4], _mm_loadu_ps(&shadow.projection.m[4]));
    _mm_storeu_ps(&out->projection.m[8], _mm_loadu_ps(&shadow.projection.m[8]));
    _mm_storeu_ps(&out->projection.m[12], _mm_loadu_ps(&shadow.projection.m[12]));
    out->falloff = shadow.falloff;
    __m128 bounds;
    if (manager->atlas != 0xffffffff && shadow.tile != 0xffffffff)
    {
        ShadowAtlas& atlas = g_Atlases_164734D00[manager->atlas & 15];
        unsigned x, y, size;
        GetTileRect_1407453A0(&atlas, shadow.tile, &x, &y, &size);
        const float width = static_cast<float>(atlas.width);
        const float height = static_cast<float>(atlas.height);
        const float pixels = static_cast<float>(size - 1);
        const float x0 = static_cast<float>(x) / width + 0.5f / width;
        const float y0 = static_cast<float>(y) / height + 0.5f / height;
        bounds = _mm_setr_ps(x0, y0, pixels / width, pixels / height);
    }
    else
    {
        bounds = _mm_setzero_ps();
    }

    _mm_storeu_si128(reinterpret_cast<__m128i*>(out->textureBounds), _mm_castps_si128(bounds));
    out->minimum.x = shadow.minimum.x;
    out->minimum.y = shadow.minimum.y;
    out->minimum.z = shadow.minimum.z;
    out->maximum.x = shadow.maximum.x;
    out->maximum.y = shadow.maximum.y;
    out->maximum.z = shadow.maximum.z;
}
} // namespace src_u10

// --- Merged from ce2_camorigin_large.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetOrigin.
// ---------------------------------------------------------------------------

struct Vec3
{
    float x, y, z;

    FORCEINLINE bool CloseTo(const Vec3& v) const
    {
        if ((float)fabs((double)(x - v.x)) > 0.001f) return false;
        if ((float)fabs((double)(y - v.y)) > 0.001f) return false;
        return (float)fabs((double)(z - v.z)) <= 0.001f;
    }

    FORCEINLINE void Copy(const Vec3& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};

struct CameraPosition
{
    void *vtable[1];
    byte pad[0xA00];
    int easing, direction;
    float elapsed, duration;
    Vec3 start, delta;

    FORCEINLINE void Begin(const Vec3& from, const Vec3& to, float seconds)
    {
        start.Copy(from);
        delta.Copy(Vec3{to.x - from.x, to.y - from.y, to.z - from.z});
        elapsed = 0.0f;
        duration = seconds;
        direction = 1;
    }
};

extern "C" void SetAbsOrigin_14061E9A0(CameraPosition*, const Vec3&);

// @decomp va=0x14068fbe0 symbol=SetOrigin_14068FBE0 status=cleaned name=SetOrigin subsys=client_entities
extern "C" void SetOrigin_14068FBE0(CameraPosition *camera, const Vec3& pos, bool interpolate, int easing, float duration)
{
    if (interpolate)
    {
        if (pos.CloseTo(camera->start) && camera->elapsed < camera->duration)
        {
            camera->direction = -1;
            return;
        }
        using OriginFn = const Vec3&(*)(CameraPosition*);
        const Vec3& current = reinterpret_cast<OriginFn*>(camera->vtable[0])[8](camera);
        camera->Begin(current, pos, duration);
        camera->easing = easing;
        return;
    }
    else
    {
        SetAbsOrigin_14061E9A0(camera, pos);
        camera->Begin(pos, pos, 0.0f);
    }
    camera->easing = easing;
}
} // namespace src_u11

// --- Merged from ce2_drone4_large.cpp ---
namespace src_u12 {
// ---------------------------------------------------------------------------
// Source Engine client entities: UpdateDroneSound.
// ---------------------------------------------------------------------------

namespace DroneAudio
{
struct Vector { float x,y,z; };
struct Settings
{
    byte pad[0xf8c];
    int type;
    byte pad2[0x13fd-0xf90];
    char sound[0x1ac8-0x13fd];
};
struct Drone
{
    struct Table
    {
        void *pad[8];
        const Vector &(*GetOrigin)(Drone*);
        void *pad2[170];
        bool (*IsDrone)(Drone*);
    } *vt;
    unsigned handle;
    byte pad[0x1a34-12];
    int settings;
};
struct Entry { Drone *entity; unsigned serial; byte pad[20]; };
struct Globals { byte pad[16]; float time; };
struct List
{
    Drone **data;
    s64 capacity,growth;
    int count;
    Drone **Base() const { return count > 0 ? data : nullptr; }
};
struct Handle
{
    unsigned value;
    Drone *Get() const;
};
extern "C"
{
    extern Globals *gpGlobals_14171F448;
    extern Entry g_Entities_141F33F58[];
    extern Handle g_Active_14173DAA4;
    extern float g_NextUpdate_14D413E40;
    extern List g_Drones_14231EB30;
    extern Settings *g_Settings_16570C5C0;
    extern Vector g_Listener_164323548;
    void Stop_1409A7690(Drone*,const char*);
    void Start_1409A7570(Drone*,const char*);
}
FORCEINLINE Drone *Handle::Get() const
{
    if (value == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[value & 0xffff];
    return entry.serial == value >> 16 ? entry.entity : nullptr;
}

// @decomp va=0x14063e100 symbol=UpdateDroneSound_14063E100 status=cleaned name=UpdateDroneSound subsys=client_entities
extern "C" void UpdateDroneSound_14063E100(Drone *self)
{
    if (g_Active_14173DAA4.Get() && g_Active_14173DAA4.Get() != self)
        return;

    if (g_NextUpdate_14D413E40 > gpGlobals_14171F448->time)
        return;
    g_NextUpdate_14D413E40 = gpGlobals_14171F448->time + 0.5f;
    Drone *closest = nullptr;
    float best = FLT_MAX;
    int count = g_Drones_14231EB30.count;
    for (int i = 0; i < count; ++i)
    {
        Drone *drone = g_Drones_14231EB30.Base()[i];
        auto &data = g_Settings_16570C5C0[drone->settings];
        if (data.type == 4 && *data.sound)
        {
            auto &origin = drone->vt->GetOrigin(drone);
            float x = origin.x - g_Listener_164323548.x;
            float y = origin.y - g_Listener_164323548.y;
            float z = origin.z - g_Listener_164323548.z;
            float distance = x*x + y*y + z*z;
            if (distance < best)
            {
                closest = drone;
                best = distance;
            }
        }
    }
    if (closest && closest != g_Active_14173DAA4.Get())
    {
        if (g_Active_14173DAA4.Get())
        {
            auto previous = g_Active_14173DAA4.Get();
            auto drone = previous->vt->IsDrone(previous) ? previous : nullptr;
            Stop_1409A7690(drone,g_Settings_16570C5C0[drone->settings].sound);
        }
        g_Active_14173DAA4.value = closest->handle;
        Start_1409A7570(closest,g_Settings_16570C5C0[closest->settings].sound);
    }
}
}
} // namespace src_u12

// --- Merged from ce2_dronefx3_large.cpp ---
namespace src_u13 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_NPC_Drone::vfunc_94 (DroneEffects).
// ---------------------------------------------------------------------------

namespace DroneEffects
{
struct Vector
{
    float x,y,z;
};
struct Entry
{
    byte pad[32];
    void *particle;
};
struct Effects
{
    byte pad[16];
    Entry *entries;
    byte pad2[16];
    int count;

    FORCEINLINE bool Contains(void *particle) const
    {
        if (particle)
            for (int i = 0; i < count; ++i)
                if (particle == entries[i].particle)
                    return true;
        return false;
    }
};

struct Player { byte pad[0x3f0]; int team; };
struct Slot { Player *entity; unsigned serial; byte pad[20]; };
struct Globals { byte pad[0x30]; float frameTime; };
struct Settings { byte pad[0x1a10]; char effect[0x1ac8 - 0x1a10]; };
struct Drone
{
    struct Table
    {
        void *pad[88];
        int (*Team)(Drone*);
    } *vt;
    byte pad[0x820-8];
    Effects effects;
    byte pad2[0x1042 - 0x820 - sizeof(Effects)];
    byte flags;
    byte pad3[0x1a34-0x1043];
    int settings;
    byte pad4[8];
    bool active;
    byte pad5[15];
    void *effect;
};
struct Handle
{
    unsigned value;
    Player *Get() const;
};
extern "C"
{
    extern Globals *gpGlobals_14171F448;
    extern Handle g_LocalPlayer_14172E9CC;
    extern Slot g_Entities_141F33F58[];
    extern Settings *g_Settings_16570C5C0;
    extern Vector g_Zero_167215060;
    extern Vector g_Ally_141F117A0, g_Enemy_1422B4C30;
    extern void **g_Particles_14D4E6D68;
    void Stop_1409048D0(Effects*, void*);
    u16 Find_140B1C900(void*, const char*);
    void *Get_140B1C8A0(void*, u16);
    void *Create_140903FC0(Effects*, void*, int, int, Vector, u64, bool, void*);
    void Sound_14063E100(Drone*);
    bool Friendly_14082D9C0(int,int);
    void SetControl_1405A8B20(void*,int,const Vector&);
    void Update_14063E5A0(Drone*);
    int Base_1405DDAE0(Drone*);
}
FORCEINLINE Player *Handle::Get() const
{
    if (value == ~0u)
        return nullptr;
    Slot &entry = g_Entities_141F33F58[value & 0xffff];
    return entry.serial == value >> 16 ? entry.entity : nullptr;
}

// @decomp va=0x14063e340 symbol=DroneEffects_14063E340 status=cleaned name=C_NPC_Drone::vfunc_94 subsys=client_entities
extern "C" int DroneEffects_14063E340(Drone *self)
{
    if (gpGlobals_14171F448->frameTime == 0.0f)
        return Base_1405DDAE0(self);
    Sound_14063E100(self);
    if (self->effect && !self->effects.Contains(self->effect))
        self->effect = nullptr;
    if (self->effect && (self->flags & 1))
    {
        Stop_1409048D0(&self->effects,self->effect);
        self->effect = nullptr;
    }
    if (self->active)
    {
        if (!self->effect)
        {
            const char *name = g_Settings_16570C5C0[self->settings].effect;
            if (*name)
            {
                void *library = g_Particles_14D4E6D68[32];
                u16 id = Find_140B1C900(library,name);
                if (id != 0xffff)
                {
                    if (void *definition = Get_140B1C8A0(library,id))
                    {
                        self->effect = Create_140903FC0(&self->effects,definition,3,0,g_Zero_167215060,~0ull,false,nullptr);
                        int team = self->vt->Team(self);
                        int localTeam = 2;
                        if (auto local = g_LocalPlayer_14172E9CC.Get())
                            localTeam = local->team;
                        Vector color = !Friendly_14082D9C0(localTeam,team) ? g_Enemy_1422B4C30 : g_Ally_141F117A0;
                        SetControl_1405A8B20(self->effect,1,color);
                    }
                }
            }
        }
        if (self->effect)
            Update_14063E5A0(self);
    }
    else if (self->effect)
    {
        Stop_1409048D0(&self->effects,self->effect);
        self->effect = nullptr;
    }
    return Base_1405DDAE0(self);
}
}
} // namespace src_u13

// --- Merged from ce2_fov_large.cpp ---
namespace src_u14 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetFOV.
// ---------------------------------------------------------------------------

struct CameraZoom
{
    byte pad[0xA30];
    int easing, direction;
    float elapsed, duration;
    float start, delta;
    byte pad2[0x18];
    float fov;
};

// @decomp va=0x14068fd80 symbol=SetFOV_14068FD80 status=cleaned name=SetFOV subsys=client_entities
extern "C" void SetFOV_14068FD80(CameraZoom *camera, float fov, bool interpolate, int easing, float duration)
{
    if (interpolate)
    {
        if ((float)fabs((double)(camera->fov - fov)) <= 0.001f && camera->elapsed < camera->duration)
        {
            camera->direction = -1;
            return;
        }
        camera->start = camera->fov;
        camera->duration = duration;
        camera->elapsed = 0.0f;
        camera->direction = 1;
        camera->easing = easing;
        camera->delta = fov - camera->start;
    }
    else
    {
        camera->fov = fov;
        camera->start = camera->fov;
        camera->duration = 0.0f;
        camera->elapsed = 0.0f;
        camera->direction = 1;
        camera->easing = easing;
        camera->delta = fov - camera->start;
    }
}
} // namespace src_u14

// --- Merged from ce2_origin_large.cpp ---
namespace src_u15 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CheckOrigin.
// ---------------------------------------------------------------------------

extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x140624960 symbol=CheckOrigin_140624960 status=cleaned name=CheckOrigin subsys=client_entities
extern "C" bool CheckOrigin_140624960(const float* origin)
{
    const char* axes[] = {"X", "Y", "Z"};
    for (int i = 0; i < 3; ++i)
    {
        if (!(origin[i] < 65536.0f))
        {
            ScriptError_1408DDB70("SetOrigin to outside the map on %s axis. (%f) > (1<<16).\n", axes[i], origin[i]);
            return false;
        }
        if (!(origin[i] >= -65536.0f))
        {
            ScriptError_1408DDB70("SetOrigin to outside the map on -%s axis. (%f) < (-(1<<16)).\n", axes[i], origin[i]);
            return false;
        }
    }
    return true;
}
} // namespace src_u15

// --- Merged from ce2_particleattach3_large.cpp ---
namespace src_u16 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CreateParticle.
// ---------------------------------------------------------------------------

namespace ParticleAttach
{
struct Vector { float x,y,z; };
struct Matrix { float values[3][4]; };
struct Link;
struct Particle
{
    byte pad[0x6f0];
    unsigned options;
    byte pad2[0x778-0x6f4];
    Link *head;
    byte pad3[0x20];
    byte flags;
};
struct Link
{
    Link *next, *prev;
    Particle *particle;
    FORCEINLINE void Detach()
    {
        if (!particle)
            return;
        if (prev)
        {
            prev->next = next;
            if (next)
                next->prev = prev;
        }
        else if (particle->head == this)
        {
            auto head = next;
            particle->head = head;
            if (head)
                head->prev = nullptr;
        }
        prev = nullptr;
        next = nullptr;
        particle = nullptr;
    }
    FORCEINLINE void Set(Particle *effect)
    {
        if (particle != effect)
        {
            Detach();
            particle = effect;
            if (effect)
            {
                next = effect->head;
                if (effect->head)
                    effect->head->prev = this;
                prev = nullptr;
                effect->head = this;
            }
        }
    }
};
struct System
{
    byte pad[0x164];
    Vector angles;
    byte pad2[0x820-0x170];
    byte property[0x9e8-0x820];
    u64 visibility;
    byte pad3[0xa0c-0x9f0];
    float start,delay;
    byte mode,quality;
    bool visible,active;
    byte pad4[0xaa0-0xa18];
    const char *name;
    Link link;
};
struct Manager { byte pad[0x100]; void *defs; };
struct Globals { byte pad[0x10]; float time; };
extern "C"
{
    extern Manager *g_Manager_14D4E6D68;
    extern Globals *g_Globals_14171F448;
    extern Vector g_Zero_167215060;
    void AngleMatrix_14042CFC0(const Vector&, Matrix&);
    u16 Find_140B1C900(void*,const char*);
    void *Lookup_140B1C8A0(void*,u16);
    Particle *Create_140903FC0(void*,void*,int,int,Vector,u64,bool,Matrix*);
    void SetQuality_1405A8AA0(Particle*,byte);
    void Delay_140B1C6F0(Particle*,float,byte);
    void Refresh_140642CD0(System*);
    void Attach_140904C60(void*,Particle*);
    void Advance_140B158F0(Particle*,float);
}

static FORCEINLINE Particle *Create(void *owner,const char *name,Vector origin,u64 visibility,Matrix *matrix)
{
    auto defs = g_Manager_14D4E6D68->defs;
    u16 index = Find_140B1C900(defs,name);
    if (index != 0xffff)
        if (auto def = Lookup_140B1C8A0(defs,index))
            return Create_140903FC0(owner,def,1,-1,origin,visibility,false,matrix);
    return nullptr;
}

// @decomp va=0x140643460 symbol=CreateParticle_140643460 status=cleaned name=CreateParticle subsys=client_entities
extern "C" void CreateParticle_140643460(System *self)
{
    Matrix matrix;
    AngleMatrix_14042CFC0(self->angles,matrix);
    auto effect = Create(self->property,self->name,g_Zero_167215060,self->visibility,&matrix);
    self->link.Set(effect);
    if (!effect)
        return;
    SetQuality_1405A8AA0(effect,self->quality);
    byte flags = !self->visible ? 4 : 0;
    effect->flags = flags | (effect->flags & ~4);
    if (self->delay > 0.0f)
        Delay_140B1C6F0(effect,self->delay,self->mode);
    if (!self->active)
        effect->options &= ~4;
    Refresh_140642CD0(self);
    Attach_140904C60(self->property,effect);
    float elapsed = g_Globals_14171F448->time - self->start;
    if (elapsed > 0.01f)
        Advance_140B158F0(effect,elapsed);
}
}
} // namespace src_u16

// --- Merged from ce2_playerdraw_large.cpp ---
namespace src_u17 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_Player::vfunc_12 (PlayerDrawModel).
// ---------------------------------------------------------------------------

namespace PlayerRender
{
struct Angles
{
    float pitch, yaw, roll;
};

struct Player
{
    byte pad[0x164];
    Angles angles;
};

extern "C" void Invalidate_1407D7E40(Player*, int);
extern "C" int DrawModel_1405F1050(byte*, void*, int, void*);
extern "C" int *g_DrawPlayers_141F1A908;

static FORCEINLINE void SetAngles(Player *self, float pitch, float yaw, float roll)
{
    if (pitch != self->angles.pitch || yaw != self->angles.yaw || roll != self->angles.roll)
    {
        Invalidate_1407D7E40(self, 2);
        self->angles.pitch = pitch;
        self->angles.yaw = yaw;
        self->angles.roll = roll;
    }
}

// @decomp va=0x140681360 symbol=PlayerDrawModel_140681360 status=cleaned name=C_Player::vfunc_12 subsys=client_entities
extern "C" int PlayerDrawModel_140681360(byte *renderable, void *context, int flags, void *data)
{
    auto self = reinterpret_cast<Player*>(renderable - 0x10);
    Angles saved = *reinterpret_cast<Angles*>(renderable + 0x154);
    SetAngles(self, 0.0f, saved.yaw, saved.roll);
    if (!g_DrawPlayers_141F1A908[27])
        return 0;

    int result = DrawModel_1405F1050(renderable, context, flags, data);
    SetAngles(self, saved.pitch, saved.yaw, saved.roll);
    return result;
}
}
} // namespace src_u17

// --- Merged from ce2_project_large.cpp ---
namespace src_u18 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ProjectAngle.
// ---------------------------------------------------------------------------

struct Viewport
{
    struct Functions
    {
        void *pad[53];
        void (*GetSize)(Viewport*, int&, int&);
    } *vt;
};

extern "C" Viewport *g_Viewport_14D40B3B0;
extern "C" float GetFov_140861560(void*);
extern "C" float Tan_1412042B0(float);

// @decomp va=0x14067afc0 symbol=ProjectAngle_14067AFC0 status=cleaned name=ProjectAngle subsys=client_entities
extern "C" float ProjectAngle_14067AFC0(void *player, float angle)
{
    int width, height;
    g_Viewport_14D40B3B0->vt->GetSize(g_Viewport_14D40B3B0, width, height);
    const float radians = 0.017453292f;
    float scale = Tan_1412042B0(GetFov_140861560(player) * 0.5f * radians);
    float value = Tan_1412042B0(angle * 0.5f * radians);
    return (value / scale) * (height * 0.5f);
}
} // namespace src_u18

// --- Merged from ce2_sequence2_large.cpp ---
namespace src_u19 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_Player::vfunc_74 (ResetPlayerSequence).
// ---------------------------------------------------------------------------

namespace PlayerSequence
{
struct Renderable
{
    struct Table
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct Header { byte pad[0xc0]; int sequences; };
struct VirtualSequence { void *data,*sequence,*group; };
struct VirtualModel
{
    void *vt;
    VirtualSequence *entries;
    byte pad[16];
    int count;
};
struct Studio
{
    void *vt;
    Header *header;
    VirtualModel *model;
    bool Valid(int i) const
    {
        if (i < 0)
            return false;
        if (!model)
            return i < header->sequences;
        if (i >= model->count)
            return false;
        return model->entries[i].sequence != nullptr;
    }
};
struct SequenceData { byte pad[0x1c]; int sequence; };
struct ModelData { byte pad[0x80]; SequenceData *data; };
struct Player
{
    byte pad[16];
    Renderable render;
    byte pad2[0xc4-24];
    float cycle;
    byte pad3[0xe0-0xc8];
    ModelData *state;
    byte pad4[0x520-0xe8];
    bool reset;
    byte pad5[0x7fc-0x521];
    bool dormant;
    byte pad6[0xa2e-0x7fd];
    bool skip;
    byte pad7[0xf18-0xa2f];
    float start,previous;
    byte pad8[0x10e0-0xf20];
    Studio *studio;
    FORCEINLINE Studio *GetStudio();
};
struct Globals { byte pad[16]; float time; };
extern "C"
{
    extern Globals *gpGlobals_14171F448;
    void BaseReset_1405EC360(Player*);
    void ResetLayer_1407C0BE0(Player*,int);
    void ResetSlot_1407C1360(Player*,int);
    void UpdateStudio_1407CA870(Player*);
    int SelectSequence_1405FA240(Player*,int);
    void SetSequence_1407C9A70(Player*,int);
    Studio *GetStudio_1405A7500(Player*);
    void Changed_1407D7E40(Player*,int);
}
FORCEINLINE Studio *Player::GetStudio()
{
    if (!studio && render.vt->GetModel(&render))
        UpdateStudio_1407CA870(this);
    return studio;
}

// @decomp va=0x140680ac0 symbol=ResetPlayerSequence_140680AC0 status=cleaned name=C_Player::vfunc_74 subsys=client_entities
extern "C" void ResetPlayerSequence_140680AC0(Player *self)
{
    BaseReset_1405EC360(self);
    if (self->dormant || self->reset)
        for (int i = 0; i < 9; ++i)
            ResetLayer_1407C0BE0(self,i);
    for (int i = 0; i < 4; ++i)
        ResetSlot_1407C1360(self,i);

    if (self->GetStudio())
    {
        int sequence = SelectSequence_1405FA240(self,2);
        SetSequence_1407C9A70(self,sequence < 0 ? 0 : sequence);
    }
    int index = self->state->data->sequence;
    if (self->skip || self->dormant || !GetStudio_1405A7500(self))
        return;
    Studio *studio = self->GetStudio();
    if (!studio || !studio->Valid(index))
        return;
    SetSequence_1407C9A70(self,index);
    if (self->cycle != 0.0f)
    {
        self->cycle = 0.0f;
        Changed_1407D7E40(self,8);
    }
    self->start = gpGlobals_14171F448->time;
    self->previous = self->cycle;
}
}
} // namespace src_u19

// --- Merged from ce2_sortprio_large.cpp ---
namespace src_u20 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SortByPriority.
// ---------------------------------------------------------------------------

namespace
{
struct SortItem
{
    byte pad[0x1C];
    float value;
    bool priority;
};

struct ItemList
{
    SortItem** entries;
    byte pad[16];
    int count;
};

static int CompareItems(SortItem* const* lhs, SortItem* const* rhs)
{
    const SortItem* a = *lhs;
    const SortItem* b = *rhs;
    if (a->priority != b->priority)
        return a->priority ? -1 : 1;
    if (a->value < b->value)
        return -1;
    if (a->value > b->value)
        return 1;
    return 0;
}

extern "C" void Sort_1411BBEE0(SortItem**, size_t, size_t, int (*)(SortItem* const*, SortItem* const*));
}

// @decomp va=0x1406973f0 symbol=SortByPriority status=cleaned name=SortByPriority subsys=client_entities
extern "C" void SortByPriority(ItemList* list)
{
    if (list->count <= 1)
        return;

    if (list->entries)
    {
        Sort_1411BBEE0(list->entries, list->count, sizeof(SortItem*), CompareItems);
        return;
    }

    for (int i = list->count - 1; i >= 0; --i)
    {
        for (int j = 1; j <= i; ++j)
        {
            SortItem*& previous = list->entries[j - 1];
            SortItem*& current = list->entries[j];
            if (CompareItems(&previous, &current) < 0)
            {
                SortItem* temp = previous;
                previous = current;
                current = temp;
            }
        }
    }
}
} // namespace src_u20

// --- Merged from ce2_status_large.cpp ---
namespace src_u21 {
// ---------------------------------------------------------------------------
// Source Engine client entities: HasPassive, GetPlayerStat, C_Player::SetSafeHealthFrac.
// ---------------------------------------------------------------------------

struct PlayerStatus
{
    byte pad[0x38];
    int index;
    byte pad2[0x2328 - 0x3c];
    u64 passives[2];
    byte pad3[0x3bdc - 0x2338];
    float safeHealthFrac;
};

struct PlayerStatTable
{
    byte pad[0x1410];
    int stats[14][129];
};

extern "C"
{
    void ScriptError_1408DDB70(const char*, ...);
    extern bool g_useLocalStats_167F507EC;
    extern int g_localStats_1641FF7F0[14][129];
    extern PlayerStatTable *g_playerStats_14D414740;
}

// @decomp va=0x14066f9a0 symbol=HasPassive_14066F9A0 status=cleaned name=HasPassive subsys=client_entities
extern "C" bool HasPassive_14066F9A0(PlayerStatus *player, int passive)
{
    if (passive < 0 || passive >= 128)
    {
        ScriptError_1408DDB70("Passive %d out of max range [0-%d)\n", passive, 128);
        return false;
    }
    return (player->passives[u64(unsigned(passive)) >> 6] & (1ull << (passive & 63))) != 0;
}

// @decomp va=0x14067e540 symbol=GetPlayerStat_14067E540 status=cleaned name=GetPlayerStat subsys=client_entities
extern "C" int GetPlayerStat_14067E540(PlayerStatus *player, int stat)
{
    if (stat < 0 || stat >= 14)
    {
        ScriptError_1408DDB70("Stat index %i is invalid", stat);
        return 0;
    }
    int client = player->index;
    return g_useLocalStats_167F507EC ? g_localStats_1641FF7F0[stat][client]
                                    : g_playerStats_14D414740->stats[stat][client];
}

// @decomp va=0x14067e5a0 symbol=SetSafeHealthFrac_14067E5A0 status=cleaned name=C_Player::SetSafeHealthFrac subsys=client_entities
extern "C" void SetSafeHealthFrac_14067E5A0(PlayerStatus *player, float fraction)
{
    if (fraction <= 0.0f)
        ScriptError_1408DDB70("Safe health fraction must be greater than zero.");
    player->safeHealthFrac = fraction;
}
} // namespace src_u21

// --- Merged from ce2_trs_large.cpp ---
namespace src_u22 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Entity_ScriptSetAngles, Entity_ScriptSetLocalAngles, Entity_ScriptSetOrigin, and 3 more.
// ---------------------------------------------------------------------------

namespace
{
struct ScriptVector
{
    float x, y, z;
    void operator=(const ScriptVector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};
struct ScriptEntity
{
    struct Functions
    {
        void* pad[120];
        bool (*allowChanges)(ScriptEntity*);
    } *vtable;
    byte pad[0x58 - 8];
    int flags;
    byte pad1[0x118 - 0x5C];
    unsigned parent;
    byte pad2[0x158 - 0x11C];
    ScriptVector origin;
    ScriptVector angles;
    byte pad3[0x520 - 0x170];
    bool clientOnly;
};

struct ScriptSlot
{
    ScriptEntity* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" ScriptSlot g_Entities_141F33F58[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" __declspec(noalias) void SetAngles_14061ECA0(ScriptEntity*, const ScriptVector& __restrict);
extern "C" void InvalidatePhysics_1407D7E40(ScriptEntity*, int);
extern "C" void SetOrigin_14061E9A0(ScriptEntity*, const ScriptVector&);
extern "C" void SetLocalOrigin_14061F270(ScriptEntity*, const ScriptVector&);
extern "C" bool CheckOrigin_140624960(const ScriptVector&);

FORCEINLINE bool IsClientOnly(ScriptEntity* entity)
{
    if (!entity)
    {
        ScriptError_1408DDB70("IsClientOnly called on a null entity.\n");
        return false;
    }
    return entity->clientOnly;
}

FORCEINLINE bool HasParent(unsigned handle)
{
    if (handle == ~0u)
        return false;
    ScriptSlot& slot = g_Entities_141F33F58[(u16)handle];
    return slot.serial == (handle >> 16) && slot.entity;
}
}

// @decomp va=0x1406247d0 symbol=Entity_ScriptSetAngles status=cleaned name=Entity_ScriptSetAngles subsys=client_entities
extern "C" void Entity_ScriptSetAngles(ScriptEntity* entity, const ScriptVector& value)
{
    ScriptVector angles = {value.x, value.y, value.z};
    if (!IsClientOnly(entity) && !entity->vtable->allowChanges(entity))
        return ScriptError_1408DDB70("You cannot change the angles of a server entity in client script");
    SetAngles_14061ECA0(entity, angles);
}

// @decomp va=0x140624850 symbol=Entity_ScriptSetLocalAngles status=cleaned name=Entity_ScriptSetLocalAngles subsys=client_entities
extern "C" void Entity_ScriptSetLocalAngles(ScriptEntity* entity, const ScriptVector& value)
{
    ScriptVector angles = {value.x, value.y, value.z};
    if (!IsClientOnly(entity) && !entity->vtable->allowChanges(entity))
        return ScriptError_1408DDB70("You cannot change the angles of a server entity in client script");
    if (angles.x != entity->angles.x || angles.y != entity->angles.y || angles.z != entity->angles.z)
    {
        InvalidatePhysics_1407D7E40(entity, 2);
        entity->angles = angles;
    }
}

// @decomp va=0x1406249f0 symbol=Entity_ScriptSetOrigin status=cleaned name=Entity_ScriptSetOrigin subsys=client_entities
extern "C" void Entity_ScriptSetOrigin(ScriptEntity* entity, const ScriptVector& value)
{
    if (!CheckOrigin_140624960(value))
        return;
    if (!IsClientOnly(entity) && !entity->vtable->allowChanges(entity))
        return ScriptError_1408DDB70("You cannot change the origin of a server entity in client script");
    SetOrigin_14061E9A0(entity, value);
}

// @decomp va=0x140624a70 symbol=Entity_ScriptSetLocalOrigin status=cleaned name=Entity_ScriptSetLocalOrigin subsys=client_entities
extern "C" void Entity_ScriptSetLocalOrigin(ScriptEntity* entity, const ScriptVector& value)
{
    if (!CheckOrigin_140624960(value))
        return;
    if (!IsClientOnly(entity) && !entity->vtable->allowChanges(entity))
        return ScriptError_1408DDB70("You cannot change the origin of a server entity in client script");
    SetLocalOrigin_14061F270(entity, value);
}

// @decomp va=0x140624af0 symbol=Entity_ScriptSetParentOrigin status=cleaned name=Entity_ScriptSetParentOrigin subsys=client_entities
extern "C" void Entity_ScriptSetParentOrigin(ScriptEntity* entity, const ScriptVector& value)
{
    if (!IsClientOnly(entity))
        return ScriptError_1408DDB70("Only valid with client-only entities.");
    if (!HasParent(entity->parent))
        return ScriptError_1408DDB70("This entity is not parented.");
    entity->origin = value;
    entity->flags |= 0x800;
}

// @decomp va=0x140624ba0 symbol=Entity_ScriptSetParentAngles status=cleaned name=Entity_ScriptSetParentAngles subsys=client_entities
extern "C" void Entity_ScriptSetParentAngles(ScriptEntity* entity, const ScriptVector& value)
{
    if (!IsClientOnly(entity))
        return ScriptError_1408DDB70("Only valid with client-only entities.");
    if (!HasParent(entity->parent))
        return ScriptError_1408DDB70("This entity is not parented.");
    ScriptVector angles = {value.x, value.y, value.z};
    entity->angles = angles;
    entity->flags |= 0x800;
}
} // namespace src_u22

// --- Merged from ce2_velocity_large.cpp ---
namespace src_u23 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RecvProxy_VelocityX, RecvProxy_VelocityY, RecvProxy_VelocityZ.
// ---------------------------------------------------------------------------

namespace
{
struct Velocity
{
    float x, y, z;
};

struct VelocityEntity
{
    byte pad[0x41C];
    Velocity velocity;
};

struct VelocityProxyData
{
    byte pad[0x20];
    float value;
};

extern "C" void InvalidatePhysics_1407D7E40(VelocityEntity*, int);

FORCEINLINE void SetVelocity(VelocityEntity* self, const Velocity& value)
{
    if (value.x != self->velocity.x || value.y != self->velocity.y || value.z != self->velocity.z)
    {
        InvalidatePhysics_1407D7E40(self, 4);
        self->velocity.x = value.x;
        self->velocity.y = value.y;
        self->velocity.z = value.z;
    }
}
}

// @decomp va=0x140678590 symbol=RecvProxy_VelocityX status=cleaned name=RecvProxy_VelocityX subsys=client_entities
extern "C" void RecvProxy_VelocityX(const VelocityProxyData* data, VelocityEntity* self, void*)
{
    Velocity value = self->velocity;
    if (value.x != data->value)
    {
        value.x = data->value;
        SetVelocity(self, value);
    }
}

// @decomp va=0x140678640 symbol=RecvProxy_VelocityY status=cleaned name=RecvProxy_VelocityY subsys=client_entities
extern "C" void RecvProxy_VelocityY(const VelocityProxyData* data, VelocityEntity* self, void*)
{
    Velocity value = self->velocity;
    if (value.y != data->value)
    {
        value.y = data->value;
        SetVelocity(self, value);
    }
}

// @decomp va=0x1406786f0 symbol=RecvProxy_VelocityZ status=cleaned name=RecvProxy_VelocityZ subsys=client_entities
extern "C" void RecvProxy_VelocityZ(const VelocityProxyData* data, VelocityEntity* self, void*)
{
    Velocity value = self->velocity;
    if (value.z != data->value)
    {
        value.z = data->value;
        SetVelocity(self, value);
    }
}
} // namespace src_u23
