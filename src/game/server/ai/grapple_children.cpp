#include "game/server/entity_handle_lookup.h"

template<bool KeepHandle = false>
static FORCEINLINE u8* ResolveOwner(u32 handle)
{
    if (KeepHandle ? !ServerHandles::IsAssigned(handle) : handle == ~0u)
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    auto entity = slot.serial == handle >> 16 ? slot.entity : nullptr;
    if (KeepHandle)
        _ReadWriteBarrier();
    return entity;
}

extern "C" bool CheckGrapple_140F9EC30(u8*, u8*, bool);

// @decomp va=0x140b91bd0 symbol=CheckGrappleChildren_140B91BD0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE bool CheckGrappleChildren_140B91BD0(u8* self)
{
    auto root = *reinterpret_cast<u8**>(self + 8);
    auto child = ResolveOwner<true>(*reinterpret_cast<u32*>(root + 0x314));
    while (child)
    {
        using Query = bool(*)(u8*);
        if ((*reinterpret_cast<Query**>(child))[0x380 / 8](child))
        {
            auto owner = ResolveOwner(*reinterpret_cast<u32*>(child + 0x3a0));
            if (CheckGrapple_140F9EC30(*reinterpret_cast<u8**>(self + 8), owner, false))
                return true;
        }
        child = ResolveOwner<true>(*reinterpret_cast<u32*>(child + 0x318));
    }
    return false;
}
