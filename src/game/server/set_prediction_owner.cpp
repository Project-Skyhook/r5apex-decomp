#include "game/server/entity_slot_handle.h"

#include "tier0/index_bits.h"

namespace
{
struct TrackedEntity
{
    byte pad[8];
    u32 handle;
    byte reserved[0x230 - 12];
    u32 flags;
    byte gap[0x13d4 - 0x234];
    ServerHandles::SlotHandle owner;
};
struct EntityTracker
{
    byte pad[8];
    u32 handle;
    byte reserved[0x77d4 - 12];
    ServerHandles::SlotHandle slots[4];
    int count;
};
extern "C" void EntityTracker_Remove_140DDD200(EntityTracker*, TrackedEntity*);
}

// @decomp va=0x140b7a450 symbol=SetPredictionOwner_140B7A450 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPredictionOwner_140B7A450(TrackedEntity* self, EntityTracker* owner)
{
    const u32 previous = self->owner.index;
    if (previous != ~0u)
    {
        const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(previous)];
        if (entry.serial == previous >> 16 && entry.entity)
        {
            auto* previousOwner = entry.serial != IndexOps::ThroughCarry(previous >> 16) ? nullptr : entry.entity;
            EntityTracker_Remove_140DDD200(reinterpret_cast<EntityTracker*>(previousOwner), self);
        }
    }

    self->owner.index = owner ? owner->handle : ~0u;
    if (owner)
    {
        if (owner->count >= 4)
        {
            auto* oldest = reinterpret_cast<TrackedEntity*>(owner->slots[0].Resolve<false>());
            EntityTracker_Remove_140DDD200(owner, oldest);
        }
        self->flags |= 0x80000000u;
        owner->slots[owner->count].index = self->handle;
        ++owner->count;
    }
}
