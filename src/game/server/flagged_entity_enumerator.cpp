#include "game/server/entity_slot_handle.h"
#include "tier0/pointer_bits.h"

namespace
{
struct FlaggedEntity
{
    u8 reserved0[8];
    ServerHandles::SlotHandle handle;
    u8 reserved1[0x234 - 0xc];
    u32 flags;
};

struct FlaggedEntitiesEnumerator
{
    void* methods;
    FlaggedEntity** entries;
    int capacity;
    u32 mask;
    int count;
    const char* debugName;
};
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x140c429d0 size=135 status=cleaned subsys=server_and_world symbol=FlaggedEntitiesEnumerator_Add_140C429D0
extern "C" DECOMP_NOINLINE int FlaggedEntitiesEnumerator_Add_140C429D0(FlaggedEntitiesEnumerator* self, const FlaggedEntity* source)
{
    const auto handle = source->handle;
    auto* receiver = PointerOps::ThroughSimd(self);
    auto* entity = reinterpret_cast<FlaggedEntity*>(handle.Resolve<false>());
    entity = PointerOps::ThroughCarry(entity);
    if (!entity)
        return 0;
    const auto mask = self->mask;
    if (mask && !(entity->flags & mask))
        return 0;
    const int position = self->count;
    const int capacity = self->capacity;
    if (position >= capacity)
    {
        Warning_1408DDB70("Too many entities in %s (max %i; see console log for list). "
            "You may be gathering entities in too large of a radius, or creating too many entities in a small area. "
            "If not, ask a coder to increase the entity limit or optimize this functionality with entity flags.",
            self->debugName, capacity);
        return 1;
    }
    receiver->entries[static_cast<s64>(position)] = entity;
    ++receiver->count;
    return 0;
}
