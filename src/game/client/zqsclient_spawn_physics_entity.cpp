// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct SpawnData
{
    byte reserved[4];
    int count;
    byte reserved8[0x418 - 8];
    const char* modelName;
};
struct Physics;
struct PhysicsVtable
{
    void* reserved[0x118 / sizeof(void*)];
    void (*setPosition)(Physics*, const Vector&, const Vector&, bool);
    void* gap[(0x140 - 0x120) / sizeof(void*)];
    void (*setVelocity)(Physics*, const Vector&, const Vector*);
};
struct Physics { PhysicsVtable* vtable; };
struct Collidable;
struct CollidableVtable
{
    void* reserved[2];
    void (*enable)(Collidable*);
};
struct Collidable { CollidableVtable* vtable; };
struct Entity
{
    byte reserved[0x18];
    Collidable collidable;
    byte reserved20[0x778 - 0x20];
    Physics* physics;
    byte reserved780[0x1310 - 0x780];
    int kind;
};
struct Player;
struct PlayerVtable
{
    void* reserved[0x4b8 / sizeof(void*)];
    bool (*hasCamera)(Player*);
};
struct Player
{
    PlayerVtable* vtable;
    byte reserved8[0x1ebc - sizeof(void*)];
    Vector angles;
    byte reserved1EC8[0x3a92 - 0x1ec8];
    bool camera, active;
};
struct EntityInfo
{
    void* entity;
    unsigned serial;
    byte reserved[20];
};
struct Handle { u16 index, serial; };
struct Models;
struct ModelVtable
{
    void* reserved[2];
    int (*index)(Models*, const char*);
};
struct Models { ModelVtable* vtable; };

extern "C"
{
    extern Models* g_Models_14D413E20;
    extern int g_PendingJob_16571040C;
    extern bool g_PendingFlag_14D4DD016;
    extern Handle g_Local_14172E9CC;
    extern EntityInfo g_EntityList_141F33F58[];

    Entity* CreateEntity_1407388A0(SpawnData*);
    void ApplyModel_1407DBE00(Entity*, int);
    void WaitJob_14045BF20(int, void*, u64);
    bool CanThrow_140738D30(Entity*);
    void GetCameraAngles_140856C10(Player*, Vector*);
    void AngleVectors_14042C3A0(const Vector&, Vector*, Vector*, Vector*);
    void GetEyePosition_140858710(Player*, Vector*, bool);
}
}

// @decomp va=0x1406245a0 symbol=SpawnClientPhysicsEntity_1406245A0 status=cleaned name=SpawnClientPhysicsEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void SpawnClientPhysicsEntity_1406245A0(SpawnData* source)
{
    auto* entity = CreateEntity_1407388A0(source);
    if (!entity)
        return;

    if (source->count > 1)
    {
        int model = 0;
        const char* name = source->modelName;
        if (name && *name)
        {
            const int index = g_Models_14D413E20->vtable->index(g_Models_14D413E20, name);
            model = index < 0 ? 0 : index;
        }
        ApplyModel_1407DBE00(entity, model);
    }

    if (g_PendingJob_16571040C)
    {
        WaitJob_14045BF20(g_PendingJob_16571040C, nullptr, ~0ull);
        g_PendingJob_16571040C = 0;
    }
    g_PendingFlag_14D4DD016 = false;
    if (entity->kind == 0)
        entity->kind = 3;

    if (CanThrow_140738D30(entity))
    {
        Player* player = nullptr;
        const unsigned raw = *reinterpret_cast<unsigned*>(&g_Local_14172E9CC);
        if (raw != ~0u)
        {
            const auto& entry = g_EntityList_141F33F58[static_cast<u16>(raw)];
            if (entry.serial == static_cast<volatile Handle&>(g_Local_14172E9CC).serial)
                player = static_cast<Player*>(entry.entity);
        }
        Vector origin;
        if (player && player->vtable->hasCamera(player) && player->camera && player->vtable->hasCamera(player) && player->active)
            GetCameraAngles_140856C10(player, &origin);
        else
        {
            const auto xy = _mm_load_sd(reinterpret_cast<const double*>(&player->angles.x));
            const auto z = *reinterpret_cast<const u32*>(&player->angles.z);
            _ReadWriteBarrier();
            _mm_store_sd(reinterpret_cast<double*>(&origin.x), xy);
            *reinterpret_cast<u32*>(&origin.z) = z;
        }
        Vector forward;
        AngleVectors_14042C3A0(origin, &forward, nullptr, nullptr);
        GetEyePosition_140858710(player, &origin, true);
        const Vector position{forward.x * 30.0f + origin.x, forward.y * 30.0f + origin.y, forward.z * 30.0f + origin.z};
        const Vector velocity{forward.x * 1000.0f, forward.y * 1000.0f, forward.z * 1000.0f};
        _ReadWriteBarrier();
        if (auto* physics = entity->physics)
        {
            auto* methods = physics->vtable;
            forward.z = forward.y = forward.x = 0.0f;
            methods->setPosition(physics, position, forward, true);
            physics->vtable->setVelocity(physics, velocity, nullptr);
            return;
        }
    }
    entity->collidable.vtable->enable(&entity->collidable);
}

