#include "game/client/entity_root_parent.h"

namespace
{
struct Collision
{
    byte reserved[8];
    u8* owner;
    byte pad[0x18];
    u32 flags;
    bool solid;
    byte unused[11];
    bool disabled;
    byte gap[5];
    u16 handle;
};
struct Bounds { float mins[4], maxs[4]; };
extern "C" byte g_Partition_14C01BAA0[];
extern "C" void GetBounds_1407F18B0(Collision*, Bounds*);
extern "C" void UpdatePartition_1402EEA50(byte*, u16, float*, float*);
}

// @decomp va=0x1407f17d0 symbol=RefreshCollisionPartition_1407F17D0 status=cleaned name=RefreshCollisionPartition subsys=animation
extern "C" DECOMP_NOINLINE void RefreshCollisionPartition_1407F17D0(Collision* self)
{
    if (self->disabled)
        return;
    u8* owner = self->owner;
    do
    {
        using Get = u8* (*)(u8*);
        u8* anim = (*reinterpret_cast<Get**>(owner))[0x110 / 8](owner);
        if (anim && anim[0xee8])
            return;
        u32 handle = *reinterpret_cast<u32*>(owner + 0x118);
        if (handle == ~0u)
            break;
        owner = ResolveClientHandle(handle);
        _ReadWriteBarrier();
    } while (owner);
    if (!self->handle)
        return;
    if ((!self->solid || (self->flags & 0x44)) && !(u8(self->flags >> 3) & 1)
        && !(u8(*reinterpret_cast<u32*>(self->owner + 0x58) >> 18) & 1))
        return;
    Bounds box;
    GetBounds_1407F18B0(self, &box);
    UpdatePartition_1402EEA50(g_Partition_14C01BAA0, self->handle, box.mins, box.maxs);
}
