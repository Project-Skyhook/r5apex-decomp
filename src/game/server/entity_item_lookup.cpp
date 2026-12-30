#include "game/server/entity_handle_lookup.h"

#include "tier1/utlvector.h"
static FORCEINLINE u8* ResolveOwner(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}


namespace
{
struct Item { u32 key; u32 handle; byte reserved[28]; };
}

// @decomp va=0x140e81060 symbol=FindEntityItem_140E81060 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int FindEntityItem_140E81060(const CUtlVector<Item>* items, u8* entity)
{
    for (int i = 0; i < items->Count(); ++i)
    {
        auto target = ResolveOwner((*items)[i].handle);
        if (entity == target)
            return i;
    }
    return -1;
}
