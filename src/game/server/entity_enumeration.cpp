#include "tier0/pointer_bits.h"
#include "tier0/platform.h"
#include <cstddef>

namespace
{
struct Entity
{
    struct Methods
    {
        void* pad[0x398 / 8];
        bool (*ShouldEnum)(Entity*);
    }* methods;
    s32 index;
};

struct Slot
{
    u32 a, b, c, d;
};

struct State
{
    s32 indices[8];
    Slot slots[8];
    s32 count;
};

struct Enumerator
{
    void* methods;
    void* context;
    State* state;
};

extern "C" bool Entity_TestSlot_140B7D0E0(Entity*, void*, u32*, u32*);
}

// @decomp va=0x140ba8f20 symbol=EntityEnum_Collect8_140BA8F20 status=cleaned name=EntityEnum_Collect8 subsys=particles
extern "C" DECOMP_NOINLINE s32 EntityEnum_Collect8_140BA8F20(Enumerator* self, Entity* ent)
{
    if (!ent->methods->ShouldEnum(ent))
        return 0;
    State* state = self->state;
    if (state->count >= 8)
        return 1;
    const s64 offset = static_cast<s64>(state->count) * sizeof(Slot);
    auto* outB = reinterpret_cast<u32*>(reinterpret_cast<byte*>(state) + offsetof(State, slots) + offsetof(Slot, b) + offset);
    auto* outA = reinterpret_cast<u32*>(reinterpret_cast<byte*>(state) + offsetof(State, slots) + offsetof(Slot, a) + offset);
    if (Entity_TestSlot_140B7D0E0(ent, self->context, outA, outB))
    {
        auto& entry = self->state->indices[self->state->count];
        const auto* checked = PointerOps::ThroughCarry(ent);
        entry = checked ? checked->index : -1;
        ++self->state->count;
    }
    return 0;
}
