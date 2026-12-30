#include "game/server/entity_handle_lookup.h"

template<bool KeepHandle = false>
static FORCEINLINE u8* ResolveOwner(u32 handle)
{
    if (KeepHandle ? !ServerHandles::IsAssigned(handle) : handle == ~0u)
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

// @decomp va=0x140ee2ba0 symbol=CheckLinkedPlayerState_140EE2BA0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckLinkedPlayerState_140EE2BA0(u8* self)
{
    u32 handle = *reinterpret_cast<u32*>(self + 0x50);
    if (!ResolveOwner<true>(handle))
        return false;
    auto& info = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    u8* entity = info.serial == handle >> 16 ? info.entity : nullptr;
    using Check = bool(*)(u8*);
    if (!(*reinterpret_cast<Check**>(entity))[0x2e8 / 8](entity))
        return false;
    u8* owner = *reinterpret_cast<u8**>(self + 8);
    u8 flags = u8(*reinterpret_cast<u32*>(owner + 0x5a38) >> 28);
    if (flags & 1)
    {
        _ReadBarrier();
        return true;
    }
    return false;
}
