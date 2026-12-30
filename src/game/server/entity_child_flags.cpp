#include "game/server/entity_handle_lookup.h"

namespace
{
struct ChildSlot
{
    u32 key;
    u32 handle;
};

static FORCEINLINE u8* ResolveHandle(u32 h)
{
    if (h != ~0u)
    {
        const auto& info = ServerHandles::g_EntInfoList_14241F1A8[u16(h)];
        if (info.serial == h >> 16)
            return info.entity;
    }
    return nullptr;
}
}

// @decomp va=0x140df9d90 size=189 symbol=Entity_SetChildrenFlag8_140DF9D90 status=cleaned name=shared_vfunc_df9d90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetChildrenFlag8_140DF9D90(u8* self, bool on)
{
    s32 count = *reinterpret_cast<s32*>(self + 0x12f8);
    // Child callbacks must preserve the slot array throughout this traversal.
    for (s32 i = 0; i < count; ++i)
    {
        ChildSlot* slot = (i >= 0 && i < *reinterpret_cast<s32*>(self + 0x12f8))
            ? *reinterpret_cast<ChildSlot**>(self + 0x1300) + i
            : nullptr;
        u8* child = ResolveHandle(slot->handle);
        if (child)
            reinterpret_cast<void (*)(u8*, bool)>((*reinterpret_cast<void***>(child))[0x5d8 / 8])(child, on);
    }
    u32* pFlags = reinterpret_cast<u32*>(self + 0x230);
    if (on)
        *pFlags |= (1u << 8);
    else
        *pFlags &= ~(1u << 8);
}
