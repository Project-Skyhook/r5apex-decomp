// @decomp-ltcg
#include "game/shared/physics_body_link.h"
#include "mathlib/vector.h"
#include <intrin.h>

static DECOMP_NOINLINE void WeaponListNode_UnlinkAndClear(u8* self)
{
    UnlinkPhysicsBody(self);
}

namespace
{
struct World
{
    byte pad[0x48];
    int lock;
};
struct PhysicsObject;
struct Entity
{
    void** methods;
    byte pad[0x50];
    s16 index;
    byte gap[0x310 - 0x5a];
    u32 parent;
    byte gap314[0x3b8 - 0x314];
    PhysicsObject* physics;
};
struct BodyLink
{
    byte pad[0x18];
    Entity* entity;
};
struct Body
{
    World* world;
    byte pad[0x38];
    u32 flags;
    byte gap[0xec - 0x44];
    float weight;
    byte gapf0[0x1d0 - 0xf0];
    Vector force;
    byte gap1dc[4];
    Vector torque;
    byte gap1ec[0x270 - 0x1ec];
    BodyLink* link;
};
struct Environment
{
    byte pad[0x10];
    World* world;
};
struct PhysicsObject
{
    void** methods;
    Body* body;
    byte pad[0x88];
    bool active;
};
struct Entry
{
    Entity* entity;
    u32 serial;
    byte pad[0x24];
};
extern "C" Entry g_entries_14241F1A8[];
extern "C" Environment* g_PhysEnv_14172C018;
extern "C" void Phys_StepBody_140F6E6D0(Body*);

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_entries_14241F1A8[static_cast<u16>(handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}
}

// @decomp va=0x140f63810 symbol=Server_WakeBodyIfReady_140F63810 status=cleaned name=Server_WakeBodyIfReady subsys=particles
extern "C" DECOMP_NOINLINE void Server_WakeBodyIfReady_140F63810(PhysicsObject* self)
{
    if (!self->active)
        return;
    Body* body = self->body;
    World* world = body->world;
    if (world != g_PhysEnv_14172C018->world)
    {
        if (Resolve(body->link->entity->parent))
            return;
        Phys_StepBody_140F6E6D0(body);
    }
    else if (!(body->flags & 4))
    {
        ++world->lock;
        WeaponListNode_UnlinkAndClear(reinterpret_cast<u8*>(body));
        --body->world->lock;
    }
}

extern "C" volatile s64 g_ActiveBits_165DB1D00[];

// @decomp va=0x140f63170 symbol=Server_MarkActiveBody_140F63170 status=cleaned name=Server_MarkActiveBody subsys=particles
extern "C" DECOMP_NOINLINE void Server_MarkActiveBody_140F63170(Entity* entity)
{
    PhysicsObject* obj = entity->physics;
    if (!obj || obj->body->world != g_PhysEnv_14172C018->world)
        return;
    u32 index = entity->index != -1 ? entity->index : 0;
    _InterlockedOr64(&g_ActiveBits_165DB1D00[size_t(index) >> 6], 1ULL << (index & 63));
}

extern "C" void Entity_AttachToParent_140B5FBA0(Entity*, const char*, Entity*, int, bool);

// @decomp va=0x140f61db0 symbol=Physics_BodyAttachToGround_140F61DB0 status=cleaned name=Physics_BodyAttachToGround subsys=particles
extern "C" DECOMP_NOINLINE void Physics_BodyAttachToGround_140F61DB0(Entity* self, Entity* ground)
{
    using Query = void* (*)(Entity*);
    using Wake = void (*)(PhysicsObject*);
    if (ground && reinterpret_cast<Query>(ground->methods[72])(ground))
    {
        PhysicsObject* obj = self->physics;
        if (obj)
            reinterpret_cast<Wake>(obj->methods[23])(obj);
        return;
    }

    Entity* current = ground;
    do
    {
        if (current == self)
            return;
        u32 handle = current->parent;
        if (handle == ~0u)
            break;
        current = Resolve(handle);
        _ReadBarrier();
    } while (current);

    Entity_AttachToParent_140B5FBA0(self, "CODE Physics_BodyAttachToGround()", ground, 0, true);
}
