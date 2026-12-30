#include "game/server/entity_handle_lookup.h"

namespace
{
struct Entity
{
    byte pad[0x310];
    u32 owner;
    byte gap[0x11f0 - 0x314];
    u32 fallback;
};

static FORCEINLINE byte* Lookup(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}
}

// @decomp va=0x140f9c7d0 symbol=GetOwnerOrFallback_140F9C7D0 status=cleaned name=GetOwnerOrFallback subsys=server_and_world
extern "C" DECOMP_NOINLINE byte* GetOwnerOrFallback_140F9C7D0(Entity* self)
{
    u32 handle = self->owner;
    if (handle != ~0u)
    {
        byte* owner = Lookup(handle);
        _ReadWriteBarrier();
        if (owner)
            return owner;
    }
    return Lookup(self->fallback);
}
