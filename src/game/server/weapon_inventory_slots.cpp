#include "game/server/entity_handle_lookup.h"

namespace
{
template<int Count>
static FORCEINLINE u8* ResolveSlot(const u32* handles, s32 i)
{
    if (u32(i) >= Count)
        return nullptr;
    u32 handle = handles[i];
    if (handle == ~0u)
        return nullptr;
    auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

template<int Count>
static FORCEINLINE s32 FindSlot(const u32* handles, u8* entity)
{
    for (s64 i = 0; i < Count; ++i)
    {
        auto weapon = ResolveSlot<Count>(handles, int(i));
        if (entity == weapon)
            return int(i);
    }
    return -1;
}
}

// @decomp va=0x140b54680 symbol=FindWeaponSlot_140B54680 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE s32 FindWeaponSlot_140B54680(u8* self, u8* entity)
{
    return FindSlot<9>(reinterpret_cast<const u32*>(self + 8), entity);
}

// @decomp va=0x140b546e0 symbol=FindWeaponSlot_140B546E0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE s32 FindWeaponSlot_140B546E0(u8* self, u8* entity)
{
    return FindSlot<6>(reinterpret_cast<const u32*>(self + 0x2c), entity);
}
