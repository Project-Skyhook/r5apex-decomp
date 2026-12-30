#include "game/server/entity_handle_lookup.h"

static FORCEINLINE bool HasFirst(u32 handle)
{
    if (handle == ~0u)
        return false;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == (handle >> 16) && slot.entity;
}

static FORCEINLINE u8* ResolveSecond(u32 handle)
{
    if (!ServerHandles::IsAssigned(handle))
        return nullptr;
    if (ServerHandles::g_EntInfoList_14241F1A8[u16(handle)].serial == (handle >> 16))
        return ServerHandles::g_EntInfoList_14241F1A8[u16(handle)].entity;
    return nullptr;
}

// @decomp va=0x140b55660 symbol=CheckSecondSlot_140B55660 status=cleaned name=CheckSecondSlot subsys=animation
extern "C" DECOMP_NOINLINE bool CheckSecondSlot_140B55660(void* self)
{
    using GetSlots = u32* (*)(void*);
    u32* slots = (*reinterpret_cast<GetSlots**>(self))[0xa60 / 8](self);
    if (!HasFirst(slots[0x44 / 4]))
        return false;
    u8* entity = ResolveSecond(slots[0x48 / 4]);
    if (!entity)
        return false;
    u32 value = *reinterpret_cast<const u32*>(entity + 0x2750);
    return value - 1 > 4;
}
