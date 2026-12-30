#include "game/server/entity_handle_lookup.h"

template<bool KeepHandle = false>
static FORCEINLINE u8* ResolveOwner(u32 handle)
{
    if (KeepHandle ? !ServerHandles::IsAssigned(handle) : handle == ~0u)
        return nullptr;
    const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == handle >> 16 ? slot.entity : nullptr;
}

extern "C" u8 GetEntityState_140B550F0(u8*);

// @decomp va=0x140bfd450 symbol=CheckParentAndOwner_140BFD450 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE bool CheckParentAndOwner_140BFD450(u8* self)
{
    if (*reinterpret_cast<int*>(self + 0x6914) != 4)
        return false;
    if (!ResolveOwner<true>(*reinterpret_cast<u32*>(self + 0x310)))
        return false;
    if (GetEntityState_140B550F0(self) != 3)
        return false;
    auto owner = ResolveOwner(*reinterpret_cast<u32*>(self + 0x6338));
    if (owner[0xdc0] || self[0xdc0])
        return true;
    return false;
}
