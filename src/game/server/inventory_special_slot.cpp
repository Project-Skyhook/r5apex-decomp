#include "game/server/entity_handle_cast.h"
#include "game/server/entity_slot_handle.h"

namespace
{
struct InventorySettings
{
    u8 reserved[0x6a5];
    u8 special;
};
struct InventoryEntry
{
    u8 reserved[0x15a8];
    InventorySettings* settings;
};
struct InventoryOwner
{
    u8 reserved[0x16b4];
    ServerHandles::SlotHandle slots[6];
    ServerHandles::SlotHandle selected;
};
}

// @decomp va=0x140bf7f90 size=156 status=cleaned subsys=server_and_world symbol=InventoryOwner_HasSpecialSlot_140BF7F90
extern "C" DECOMP_NOINLINE bool InventoryOwner_HasSpecialSlot_140BF7F90(const InventoryOwner* self)
{
    const auto* selected = ServerHandles::ResolveByIndex<InventoryEntry>(self->selected.index);
    if (selected && selected->settings->special)
        return true;
    int index = 0;
    const auto* slot = self->slots;
    for (s64 position = index; position < 6; ++index, ++position, ++slot)
    {
        if (static_cast<u32>(index) >= 6u)
            continue;
        const auto* entry = reinterpret_cast<InventoryEntry*>(slot->Resolve<false>());
        if (entry && entry->settings->special)
            return true;
    }
    return false;
}
