// @decomp-flags /d2SSAOptimizer-
#include "game/server/entity_slot_handle.h"
#include "tier0/pointer_bits.h"

namespace
{
struct FilterEntity
{
    u8 reserved0[0x350];
    u32 flags;
    u8 reserved1[0x3a0 - 0x354];
    ServerHandles::SlotHandle owner;
};
struct BulletTraceFilter
{
    u8 reserved0[0x28];
    FilterEntity** ignoredEntity;
    u8 reserved1[0xc8 - 0x30];
    void* ownerFilter;
};

extern "C" bool TraceFilter_ShouldHit_140C41580(BulletTraceFilter*, FilterEntity*, s32);
}

// @decomp va=0x140b564b0 size=106 status=cleaned subsys=server_and_world symbol=BulletTraceFilter_ShouldHit_140B564B0
extern "C" DECOMP_NOINLINE bool BulletTraceFilter_ShouldHit_140B564B0(BulletTraceFilter* self, FilterEntity* entity, s32 contentsMask)
{
    if (self->ownerFilter)
    {
        const auto* ignored = PointerOps::ThroughCarry(*self->ignoredEntity);
        if (entity && ignored)
        {
            const auto* owner = reinterpret_cast<FilterEntity*>(entity->owner.Resolve<false>());
            if (owner == ignored && (ignored->flags & 7u) == 7u)
                return false;
        }
    }
    contentsMask = static_cast<s32>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<u32>(contentsMask))));
    return TraceFilter_ShouldHit_140C41580(self, entity, contentsMask);
}
