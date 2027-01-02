#include "game/server/entity_handle_cast.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Entity
{
    byte reserved[0x3a4];
    int type;
};
struct EntityRef
{
    byte reserved[8];
    u32 handle;
};
struct Enumerator
{
    void* methods;
    Entity** entities;
    int count;
    int capacity;
};
}

// @decomp va=0x140b88f40 size=91 symbol=PushAwayEnumerator_Visit_140B88F40 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE int PushAwayEnumerator_Visit_140B88F40(Enumerator* self, const EntityRef* item)
{
    Enumerator* output = PointerOps::ThroughCarry(self);
    const u32 handle = item->handle;
    Entity* entity = PointerOps::ThroughCarry(ServerHandles::ResolveEntity<Entity>(handle));
    if (entity && entity->type == 17)
    {
        const int index = self->count;
        if (index < self->capacity)
        {
            output->entities[index] = entity;
            ++output->count;
        }
    }
    return 0;
}
