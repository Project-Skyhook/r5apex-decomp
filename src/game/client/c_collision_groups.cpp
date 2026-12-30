#include "game/shared/collision_group_update.h"

namespace
{
struct Owner
{
    u8 pad[8];
    u32 handle;
};

struct Collision
{
    u8 pad[8];
    Owner* owner;
    u8 reserved[0x26];
    bool enabled;
    u8 gap;
    u8 lockCount;
    u8 align;
    s16 group;
    u8 padding[4];
    u16 mask;
};
}

extern "C" DirtyList g_Dirty_1422EA3E0;

extern "C"
{
// @decomp va=0x1407f15d0 symbol=UpdateCollisionGroup_1407F15D0 status=cleaned name=sub_1407f15d0 subsys=animation
static DECOMP_NOINLINE void UpdateCollisionGroup_1407F15D0(Collision* self, u16 mask)
{
    UpdateGroup(g_Dirty_1422EA3E0, self, mask);
}
}

// @decomp va=0x1407f1670 symbol=UnlockCollisionGroup_1407F1670 status=cleaned name=UnlockCollisionGroup subsys=animation
extern "C" DECOMP_NOINLINE void UnlockCollisionGroup_1407F1670(Collision* self)
{
    if (--self->lockCount != 0)
        return;
    UpdateCollisionGroup_1407F15D0(self, self->mask);
    if (self->lockCount)
        return;
    u32 handle = self->owner->handle;
    if (handle == 0xffffffff || !self->mask)
        return;
    if (_InterlockedExchange8(reinterpret_cast<volatile char*>(&self->enabled), 1))
        return;

    u16 mask = self->mask;
    auto& list = g_Dirty_1422EA3E0;
    u32 index = static_cast<u32>(_InterlockedExchangeAdd(&list.queuedCount, 1));
    list.groups[index] = mask;
    list.handles[index] = handle;
    u16 updated = self->mask;
    self->group = static_cast<s16>(index);
    _InterlockedOr16(&list.combined, static_cast<s16>(updated));
}
