#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "game/server/entity_handle_lookup.h"

namespace
{

struct Weapon
{
    u8 pad00[0x1244];
    int state;
    u8 pad1248[0xc];
    u8 flags;
};

struct Holder
{
    struct Methods
    {
        void* reserved[0xa60 / 8];
        u8* (*GetInventory)(Holder*);
    }* methods;
    u8 pad08[0x16fc];
    s32 allSlots;
    u8 pad1708[4];
    u8 marked;
};
}

// @decomp va=0x140b55030 symbol=Entity_CanUseSlot_140B55030 status=cleaned name=Entity_CanUseSlot subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_CanUseSlot_140B55030(Holder* self, int index)
{
    // The caller supplies a valid inventory slot.
    const ptrdiff_t slot = index;
    if (PointerOps::ThroughCarry(self)->marked & u8(1u << static_cast<u8>(slot)))
        return true;
    if (self->allSlots)
        return true;
    const u8* inventory = self->methods->GetInventory(self);
    const u32 handle = reinterpret_cast<const u32*>(inventory + 0x44)[slot];
    if (IndexOps::ThroughSimd(handle) == ~0u)
        return false;
    const auto& entry = PointerOps::ThroughCarry(ServerHandles::g_EntInfoList_14241F1A8)[static_cast<u16>(handle)];
    if (entry.serial != handle >> 16)
        return false;
    const Weapon* weapon = reinterpret_cast<const Weapon*>(entry.entity);
    if (weapon && weapon->state != -1 && (PointerOps::ThroughCarry(weapon)->flags & 4))
        return true;
    return false;
}
