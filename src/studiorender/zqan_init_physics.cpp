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
        void* slots[8];
        const void* (*GetOrigin)(Entity*);
        const void* (*GetAngles)(Entity*);
        void* pad[54];
        void (*DestroyPhysics)(Entity*);
    }* methods;
    byte pad[0xa8 - 8];
    s16 model;
    byte padAA[0x484 - 0xaa];
    byte solid;
    byte pad485[0x778 - 0x485];
    PhysicsObject* physics;
};
extern "C" Environment* g_Environment_1417242E8;
extern "C" PhysicsObject* CreatePhysics_140852EC0(Entity*, int, const void*, const void*, const void*);
extern "C" void ClearBodyLinks_140AA5E90(Body*);
extern "C" void UnlinkBody_140AA66A0(Body*);

static FORCEINLINE void LinkBody(Body* body)
{
    for (unsigned i = 0; i < body->count; ++i)
    {
        void* shape = body->shapes[i];
        ShapeManager* first = g_Environment_1417242E8->first;
        first->methods[5](first, shape);
        ShapeManager* second = g_Environment_1417242E8->second;
        second->methods[4](second, shape);
    }
    ClearBodyLinks_140AA5E90(body);
    World* world = g_Environment_1417242E8->world;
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
        UnlinkBody_140AA66A0(body);
        World* current = reinterpret_cast<Body*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(body))))->world;
        --current->active;
    }
    body->flags |= 0x800;
}
}

// @decomp va=0x1407d7880 symbol=InitPhysicsBody_1407D7880 status=cleaned name=InitPhysicsBody subsys=animation
extern "C" DECOMP_NOINLINE PhysicsObject* InitPhysicsBody_1407D7880(Entity* self)
{
    self->methods->DestroyPhysics(self);
    byte solid = self->solid;
    if (solid)
    {
        _ReadWriteBarrier();
        if (solid != 8)
        {
            int model = self->model;
            PhysicsObject* obj = CreatePhysics_140852EC0(self, model, self->methods->GetOrigin(self), self->methods->GetAngles(self), nullptr);
            if (obj)
            {
                LinkBody(obj->body);
                self->physics = obj;
                if (!obj->methods->GetState(obj))
                    obj->methods->SetState(obj, 1);
            }
            return obj;
        }
    }
    return nullptr;
}
