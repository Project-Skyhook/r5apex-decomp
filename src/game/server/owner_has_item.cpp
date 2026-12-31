#include "game/server/entity_handle_cast.h"

namespace
{
struct Owner
{
    byte reserved[0x11f0];
    u32 owner;
    byte pad[4];
    u32 items[4];
    u32 count;
};
}

// @decomp va=0x140c448d0 size=139 symbol=OwnerHasItem_140C448D0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool OwnerHasItem_140C448D0(const Owner* self, const void* item)
{
    if (item == ServerHandles::ResolveEntity<void>(self->owner))
        return true;
    u32 index = 0;
    const u32 count = self->count;
    for (; index < count; ++index)
    {
        const s64 position = static_cast<int>(index);
        if (ServerHandles::ResolveEntity<void>(self->items[position]) == item)
            return true;
    }
    return false;
}
