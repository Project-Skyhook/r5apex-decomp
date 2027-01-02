// @decomp-ltcg
#include "game/server/entity_root_parent.h"

static DECOMP_NOINLINE u8* EntGetRoot_140B5E5F0(u8* entity)
{
    return FindRootParent(entity);
}

static FORCEINLINE u8* Lookup(u32 h)
{
    if (!ServerHandles::IsAssigned(h))
        return nullptr;
    auto& entry = ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(h)];
    return entry.serial == (h >> 16) ? entry.entity : nullptr;
}

// @decomp va=0x140c416b0 symbol=Ent_IsRootOrParentRoot_140C416B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Ent_IsRootOrParentRoot_140C416B0(u8* target, u8* ent)
{
    if (target)
    {
        if (target == EntGetRoot_140B5E5F0(ent))
            return true;
        const u32 handle = *reinterpret_cast<u32*>(ent + 0x3a0);
        if (ServerHandles::IsAssigned(handle))
        {
            const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(handle)];
            const auto* owner = Lookup(handle);
            if (owner)
            {
                u8* resolved = entry.serial == (handle >> 16) ? entry.entity : nullptr;
                if (target == EntGetRoot_140B5E5F0(resolved))
                    return true;
            }
        }
    }
    return false;
}
