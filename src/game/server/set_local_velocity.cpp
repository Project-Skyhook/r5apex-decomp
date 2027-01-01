// @decomp-flags /fp:precise
#include <cstddef>
#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[0x788 / 8];
        void (*Notify)(Entity*, float*);
    }* methods;
    byte reserved08[0x460];
    Vector velocity;
};
static_assert(offsetof(Entity, velocity) == 0x468, "Local velocity offset");
extern "C" void Invalidate_140B5DFD0(Entity*, int);
}

// @decomp va=0x140d025e0 size=204 symbol=SetLocalVelocity_140D025E0 status=cleaned name=SetLocalVelocity subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLocalVelocity_140D025E0(Entity* self, const Vector* source)
{
    const Vector input = *source;
    auto& velocity = self->velocity;
    if (input.x != velocity.x || input.y != velocity.y || input.z != velocity.z)
    {
        Invalidate_140B5DFD0(self, 4);
        self = PointerOps::ThroughCarry(reinterpret_cast<Entity*>(reinterpret_cast<uintptr_t>(&velocity) - offsetof(Entity, velocity)));
        self->methods->Notify(self, &velocity.x);
        self->methods->Notify(self, &velocity.y);
        self->methods->Notify(self, &velocity.z);
        velocity.x = source->x;
        velocity.y = source->y;
        velocity.z = source->z;
    }
}
