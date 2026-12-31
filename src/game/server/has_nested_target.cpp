#include "game/server/entity_handle_lookup.h"

namespace
{
static FORCEINLINE u8* ResolveHandle(const u32& handle)
{
    if (ServerHandles::IsAssigned(handle))
    {
        using ServerHandles::g_EntInfoList_14241F1A8;
        if (g_EntInfoList_14241F1A8[u16(handle)].serial == (handle >> 16))
            return g_EntInfoList_14241F1A8[u16(handle)].entity;
    }
    return nullptr;
}
}

// @decomp va=0x140bfea40 size=104 status=cleaned symbol=ParticleEnt_HasNestedTarget_140BFEA40 name=HasNestedTarget subsys=particles
extern "C" DECOMP_NOINLINE bool ParticleEnt_HasNestedTarget_140BFEA40(u8* self)
{
    if (!self[0x67B8])
        return false;
    u8* target = ResolveHandle(*reinterpret_cast<u32*>(self + 0x6340));
    if (!target)
        return false;
    if (ResolveHandle(*reinterpret_cast<u32*>(target + 0x11F0)))
        goto found;
    return false;
found:
    return true;
}
