#include "game/server/entity_slot_handle.h"

namespace
{
struct TrackedEntity
{
    u8 reserved[0x230];
    u32 flags;
};
struct EntityTracker
{
    u8 reserved[0x77d4];
    ServerHandles::SlotHandle slots[4];
    int count;
};
}

// @decomp va=0x140ddd200 size=175 status=cleaned subsys=server_and_world symbol=EntityTracker_Remove_140DDD200
extern "C" DECOMP_NOINLINE void EntityTracker_Remove_140DDD200(EntityTracker* self, TrackedEntity* target)
{
    const int count = self->count;
    int index = 0;
    if (count <= 0)
        return;
    auto* slot = self->slots;
    for (s64 position = 0; index < count; ++index, ++position, ++slot)
    {
        if (slot->Resolve<false>() != reinterpret_cast<u8*>(target))
            continue;
        target->flags &= 0x7fffffffu;
        --self->count;
        if (index < self->count)
        {
            auto* cursor = self->slots + position;
            do
            {
                *cursor = cursor[1];
                ++cursor;
                ++index;
            } while (index < self->count);
        }
        return;
    }
}
