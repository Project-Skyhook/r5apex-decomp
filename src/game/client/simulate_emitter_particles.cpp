#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include "tier0/memalloc.h"
#include "mathlib/vector.h"

namespace
{
struct Particle
{
    Particle* prev;
    Particle* next;
    void* material;
    Vector position;
    float size;
    Vector velocity;
    float rotation;
    float dieTime;
    float age;
};
struct ParticleList { void* material; Particle head; };
struct Emitter;
struct EmitterMethods
{
    void* pad[15];
    void (*Update)(Emitter*, Particle*, float);
    void (*Accelerate)(Emitter*, Particle*, float);
};
struct Emitter { EmitterMethods* methods; };
struct Listener;
struct ListenerMethods { void* pad[6]; void (*Notify)(Listener*, Particle*); };
struct Listener { ListenerMethods* methods; };
struct Manager { byte pad[0x48]; int count; };
struct Binding
{
    byte pad[0x98];
    u16 active;
    Listener* listener;
    Manager* manager;
};
struct Iterator
{
    Binding* binding;
    ParticleList* list;
    float delta;
    Particle* next;

    FORCEINLINE Particle* Visit(Particle* p)
    {
        if (p == &list->head)
            return nullptr;
        next = p->next;
        return p;
    }
};
}

// @decomp va=0x140736e70 symbol=SimulateEmitterParticles_140736E70 status=cleaned name=SimulateEmitterParticles subsys=client_entities
extern "C" DECOMP_NOINLINE void SimulateEmitterParticles_140736E70(Emitter* emitter, Iterator* iter)
{
    const float dt = iter->delta;
    for (Particle* p = iter->Visit(iter->list->head.next); p; p = iter->Visit(iter->next))
    {
        emitter->methods->Accelerate(emitter, p, dt);
        Vector step = { dt * PointerOps::ThroughCarry(p)->velocity.x, dt * PointerOps::ThroughCarry(p)->velocity.y, dt * PointerOps::ThroughCarry(p)->velocity.z };
        p->position.x += step.x;
        p->position.y += step.y;
        p->position.z += step.z;
        PointerOps::ThroughCarry(p)->age += dt;
        emitter->methods->Update(emitter, p, dt);
        if (p->age >= p->dieTime)
        {
            Binding* binding = iter->binding;
            p->prev->next = p->next;
            p->next->prev = p->prev;
            --binding->active;
            binding->listener->methods->Notify(binding->listener, p);
            --binding->manager->count;
            MemAlloc_Get()->FreeImpl(p);
        }
    }
}
