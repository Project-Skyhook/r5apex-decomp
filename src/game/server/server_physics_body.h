#pragma once
#include "game/server/entity_handle_lookup.h"
#include "mathlib/vector.h"

namespace ServerPhysics
{
struct World
{
    byte pad[0x48];
    int lock;
};
struct PhysicsObject;
struct Entity;
struct Collision
{
    void (**methods)(Collision*, unsigned*);
    Entity* owner;
    byte pad[0x18];
    unsigned flags;
    byte type;
    byte pad2[3];
    byte changed;
    byte deferred;
    byte gap[4];
    u16 handle, group;
};
struct Entity
{
    void** methods;
    byte pad[0x50];
    s16 index;
    byte gap[0x230 - 0x5a];
    u32 flags;
    byte gap234[0x310 - 0x234];
    u32 parent;
    byte gap314[0x328 - 0x314];
    Collision collision;
    byte gapAfterCollision[0x3b8 - 0x328 - sizeof(Collision)];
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

    FORCEINLINE void SetGameData(void* data)
    {
        using SetData = void (*)(PhysicsObject*, void*);
        reinterpret_cast<SetData>(methods[13])(this, data);
    }
};
extern "C" Environment* g_PhysEnv_14172C018;
extern "C" void Phys_StepBody_140F6E6D0(Body*);
}

static_assert(offsetof(ServerPhysics::Entity, flags) == 0x230, "Entity flags offset");
static_assert(offsetof(ServerPhysics::Entity, physics) == 0x3b8, "Physics object offset");
extern "C" void PhysObj_Unlink_140BD6260(ServerPhysics::PhysicsObject*, ServerPhysics::Entity*);
static_assert(offsetof(ServerPhysics::Entity, collision) + offsetof(ServerPhysics::Collision, flags) == 0x350, "Collision flags offset");
