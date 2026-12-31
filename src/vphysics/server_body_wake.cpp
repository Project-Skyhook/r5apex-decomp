// @decomp-ltcg
#include "game/shared/physics_body_link.h"
#include "game/server/entity_handle_cast.h"

static DECOMP_NOINLINE void WeaponListNode_UnlinkAndClear_140AA66A0(u8* self)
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
struct Entity
{
    byte pad[0x310];
    u32 parent;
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
    byte pad44[0x270 - 0x44];
    BodyLink* link;
};
struct Environment
{
    byte pad[0x10];
    World* world;
};
extern "C" Environment* g_PhysEnv_14172C018;
extern "C" void Phys_StepBody_140F6E6D0(Body*);
}

// @decomp va=0x140f630e0 symbol=Server_TryWakeBody_140F630E0 status=cleaned name=Server_TryWakeBody subsys=particles
extern "C" DECOMP_NOINLINE bool Server_TryWakeBody_140F630E0(Body* body, bool checkWorld)
{
    if (checkWorld && body->world != g_PhysEnv_14172C018->world)
    {
        if (ServerHandles::ResolveByIndex<Entity>(body->link->entity->parent))
            return false;
        Phys_StepBody_140F6E6D0(body);
    }
    else if (!(body->flags & 4))
    {
        ++body->world->lock;
        WeaponListNode_UnlinkAndClear_140AA66A0(reinterpret_cast<u8*>(body));
        --body->world->lock;
    }
    return true;
}
