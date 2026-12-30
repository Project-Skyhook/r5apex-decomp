#include "game/server/entity_handle_lookup.h"


static FORCEINLINE u8* ResolveOwner(u32 handle)
{
    if (!ServerHandles::IsAssigned(handle))
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    auto entity = slot.serial == handle >> 16 ? slot.entity : nullptr;
    _ReadWriteBarrier();
    return entity;
}

// @decomp va=0x140b61dd0 symbol=CheckParentFlags_140B61DD0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE bool CheckParentFlags_140B61DD0(u8* self)
{
    do
    {
        u8 first = u8(*reinterpret_cast<u32*>(self + 0xd8) >> 7);
        if (first & 1)
            return true;
        u8 second = u8(*reinterpret_cast<u32*>(self + 0x350) >> 17);
        if (second & 1)
            return true;
        self = ResolveOwner(*reinterpret_cast<u32*>(self + 0x310));
    } while (self);
    return false;
}
