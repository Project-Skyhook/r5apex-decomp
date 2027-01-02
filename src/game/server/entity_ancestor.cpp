#include "game/server/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Entity
{
    byte reserved[0x310];
    u32 parent;
};
}

// @decomp va=0x140c410e0 size=122 symbol=HasEntityAncestor_140C410E0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool HasEntityAncestor_140C410E0(Entity* entity, const Entity* target)
{
    if (!entity || !target)
        return false;
    if (entity == target)
        return true;

    const auto* slots = ServerHandles::g_EntInfoList_14241F1A8;
    const u32& initial = entity->parent;
    if (!ServerHandles::IsAssigned(initial))
        return false;
    const auto& slot = slots[u16(_mm_cvtsi128_si32(_mm_cvtsi32_si128(initial)))];
    Entity* current;
    if (slot.serial == initial >> 16)
        current = reinterpret_cast<Entity*>(slot.entity);
    else
    {
    stale:
        current = nullptr;
    }
    for (;;)
    {
        current = PointerOps::ThroughCarry(current);
        if (!current)
            return false;
        if (current == target)
            return true;
        const u32& handle = current->parent;
        if (!ServerHandles::IsAssigned(handle))
            return false;
        const auto& entry = slots[u16(handle)];
        if (entry.serial != handle >> 16)
            goto stale;
        current = PointerOps::ThroughCarry(reinterpret_cast<Entity*>(entry.entity));
    }
}
