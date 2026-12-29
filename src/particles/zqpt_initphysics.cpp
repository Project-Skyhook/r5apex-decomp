// Particles: creates and attaches a physics body to an entity.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Body;
struct World
{
    Body* first;
    void* reserved;
    int count;
    byte pad[0x48 - 0x14];
    int active;
};
struct Body
{
    World* world;
    Body* next;
    void* previous;
    void* owner;
    int tag;
    byte pad24[0x40 - 0x24];
    int flags;
    byte pad44[0xd0 - 0x44];
    void** shapes;
    unsigned count;
};
struct ShapeManager { void (**methods)(ShapeManager*, void*); };
struct Environment
{
    void* reserved;
    ShapeManager* first;
    World* world;
    ShapeManager* second;
};
struct PhysicsObject
{
    struct Methods
    {
        void* slots[32];
        int (*GetState)(PhysicsObject*);
        void (*SetState)(PhysicsObject*, int);
    }* methods;
    Body* body;
};
struct Entity
{
    struct Methods
    {
        void* slots[0x570 / 8];
        void (*DestroyPhysics)(Entity*);
    }* methods;
    byte pad[0x58 - 8];
    s16 index;
    byte pad5a[0xde - 0x5a];
    s16 model;
    byte padE0[0x230 - 0xe0];
    int flags;
    byte pad234[0x354 - 0x234];
    byte solid;
};
extern "C" const void* Entity_AbsAngles(Entity*);
extern "C" const void* Entity_AbsOrigin(Entity*);
extern "C" void CBaseEntity_SetTriggerCallback(Entity*, PhysicsObject*);
extern "C" Environment* g_Environment_14172C018;
extern "C" PhysicsObject* CreatePhysics_140BD60B0(Entity*, int, const void*, const void*, const void*);
extern "C" void ClearBodyLinks_140F6E540(Body*);
extern "C" void WeaponListNode_UnlinkAndClear(Body*);

static FORCEINLINE void LinkBody(Body* body)
{
    for (unsigned i = 0; i < body->count; ++i)
    {
        void* shape = body->shapes[i];
        ShapeManager* first = g_Environment_14172C018->first;
        first->methods[5](first, shape);
        ShapeManager* second = g_Environment_14172C018->second;
        second->methods[4](second, shape);
    }
    ClearBodyLinks_140F6E540(body);
    World* world = g_Environment_14172C018->world;
    body->world = world;
    body->next = nullptr;
    body->previous = nullptr;
    body->owner = nullptr;
    body->tag = 0;
    body->next = world->first;
    body->previous = world;
    if (world->first)
        world->first->previous = &body->next;
    world->first = body;
    _ReadWriteBarrier();
    ++world->count;
    if (!(body->flags & 4))
    {
        ++body->world->active;
        WeaponListNode_UnlinkAndClear(body);
        World* current = reinterpret_cast<Body*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(body))))->world;
        --current->active;
    }
    body->flags |= 0x800;
}
}

// @decomp va=0x140b5d9a0 symbol=InitPhysicsBody_140B5D9A0 status=cleaned name=InitPhysicsBody subsys=particles
extern "C" DECOMP_NOINLINE PhysicsObject* InitPhysicsBody_140B5D9A0(Entity* self, const void* params)
{
    if (self->index == -1 || (self->flags & 1))
        return nullptr;
    self->methods->DestroyPhysics(self);
    byte solid = self->solid;
    if (solid)
    {
        _ReadWriteBarrier();
        if (solid != 8)
        {
            int model = self->model;
            PhysicsObject* obj = CreatePhysics_140BD60B0(self, model, Entity_AbsOrigin(self), Entity_AbsAngles(self), params);
            if (obj)
            {
                LinkBody(obj->body);
                CBaseEntity_SetTriggerCallback(self, obj);
                if (!obj->methods->GetState(obj))
                    obj->methods->SetState(obj, 1);
            }
            return obj;
        }
    }
    return nullptr;
}
