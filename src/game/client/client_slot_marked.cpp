#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "game/shared/entity_handle.h"

#include "game/client/entity_root_parent.h"

namespace
{
static FORCEINLINE u8* LookupEntity(u32 handle)
{
    if (!EntityHandles::IsAssigned(handle))
        return nullptr;
    const EntSlot& slot = g_entList_141f33f58[u16(handle)];
    return slot.serial == (handle >> 16) ? slot.ent : nullptr;
}

struct Entity
{
    struct Methods
    {
        void* reserved[0x850 / 8];
        u32* (*GetSlots)(Entity*);
    }* methods;
    byte base[0x1724 - 8];
    int allSlots;
    byte pad[0x1751 - 0x1728];
    u8 marked;
};
}

// @decomp va=0x1407d12c0 symbol=IsClientSlotMarked_1407D12C0 status=cleaned name=IsClientSlotMarked subsys=animation
extern "C" DECOMP_NOINLINE bool IsClientSlotMarked_1407D12C0(Entity* self, u32 index)
{
    if (self->marked & u8(1u << static_cast<u8>(index)))
        return true;
    if (self->allSlots)
        return true;
    u32* slots = self->methods->GetSlots(self);
    u8* entity = LookupEntity(slots[0x44 / 4 + size_t(index)]);
    if (entity && *reinterpret_cast<int*>(entity + 0x1354) != -1 && (PointerOps::ThroughCarry(entity)[0x1364] & 4))
        return true;
    return false;
}
