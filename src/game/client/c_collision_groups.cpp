#include "tier0/index_bits.h"
#include <intrin.h>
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
    u8 reserved[0x18];
    u32 flags;
    u8 pad2c[0x0a];
    bool enabled;
    u8 gap;
    u8 lockCount;
    u8 align;
    s16 group;
    u8 padding[2];
    u16 pending;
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

struct AnimatedCollisionOwner
{
    u8 reserved[0x458];
    Collision collision;
};

static_assert(offsetof(Collision, flags) == 0x28, "Collision flags");
static_assert(offsetof(Collision, pending) == 0x3e, "Pending group");

extern "C" void Anim_OnDirtyFlags_1407F12F0(Collision*);

static FORCEINLINE void AddCollisionFlags(Collision* c, u32 bits)
{
    const u32 prev = IndexOps::ThroughCarry(c->flags);
    const u32 flags = prev | bits;
    if (flags == prev)
        return;
    const u32 diff = flags ^ prev;
    c->flags = flags;
    if (diff & 0x80u)
        Anim_OnDirtyFlags_1407F12F0(c);
}

// @decomp va=0x1407d9f20 symbol=Anim_AcquireSubObj status=cleaned name=Anim_AcquireSubObj subsys=animation
extern "C" DECOMP_NOINLINE void Anim_AcquireSubObj(AnimatedCollisionOwner* self)
{
    if (static_cast<u8>(self->collision.flags >> 14) & 1)
        return;
    Collision* c = &self->collision;
    u8 lock = c->lockCount;
    c->lockCount = lock + 1;
    if (!lock && c->pending)
        UpdateCollisionGroup_1407F15D0(c, 0);
    AddCollisionFlags(c, 1u << 14);
}
