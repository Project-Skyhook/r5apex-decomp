#include "game/server/entity_handle_cast.h"
#include "game/server/entity_slot_handle.h"

namespace
{
using ServerHandles::SlotHandle;

struct MoveEntity
{
    u8 reserved[0xdc0];
    u8 enabled;
};
struct MoveState
{
    u8 reserved0[0x633c];
    SlotHandle linked;
    u8 reserved1[0x6783 - 0x6340];
    bool alternate;
    u8 reserved2[0x67b8 - 0x6784];
    bool active;
    u8 reserved3[0x6878 - 0x67b9];
    SlotHandle target;
    u8 reserved4[0x6914 - 0x687c];
    int mode;
};
}

// @decomp va=0x140f9ccd0 size=144 status=cleaned subsys=server_and_world symbol=MoveState_CanUseLinked_140F9CCD0
extern "C" DECOMP_NOINLINE bool MoveState_CanUseLinked_140F9CCD0(const MoveState* self)
{
    if (self->mode != 5)
        return false;
    auto* linked = reinterpret_cast<const MoveEntity*>(self->linked.Resolve<false>());
    if (ServerHandles::ResolveByIndex<MoveEntity>(self->target.index) != linked)
        return false;
    if (!self->active && !self->alternate)
        return false;
    return linked->enabled;
}
