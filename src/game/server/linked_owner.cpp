#include "game/server/entity_handle_lookup.h"

template<bool KeepHandle = false>
static FORCEINLINE u8* ResolveOwner(u32 handle)
{
    if (KeepHandle ? !ServerHandles::IsAssigned(handle) : handle == ~0u)
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

// @decomp va=0x140b3fd40 symbol=IsServerLinkedOwner_140B3FD40 status=cleaned name=IsServerLinkedOwner subsys=animation
extern "C" DECOMP_NOINLINE bool IsServerLinkedOwner_140B3FD40(u8* self)
{
    u32 handle = *reinterpret_cast<u32*>(self + 0xd00);
    if (!ResolveOwner<true>(handle))
        return false;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(handle)];
    u8* link = slot.serial == (handle >> 16) ? slot.entity : nullptr;
    u8* entity = ResolveOwner<true>(*reinterpret_cast<u32*>(link + 0x1770));
    if (entity && entity == self)
        return true;
    return false;
}
