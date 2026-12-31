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
extern "C" Environment* g_PhysEnv_14172C018;
extern "C" void Phys_StepBody_140F6E6D0(Body*);
}
