// Animation: sets and clears collision flag bits.
#include "decomp_types.h"

struct CollisionFlags_7D1EE0
{
    u8 pad[0x28];
    u32 flags;
};

extern "C" void SolidChanged_1407F12F0(CollisionFlags_7D1EE0*);

static DECOMP_FORCEINLINE void UpdateFlags(CollisionFlags_7D1EE0* collision, u32 flags)
{
    const u32 oldFlags = collision->flags;
    if (flags != oldFlags)
    {
        collision->flags = flags;
        if ((oldFlags ^ flags) & 0x80)
            SolidChanged_1407F12F0(collision);
    }
}

// @decomp va=0x1407d1ee0 symbol=Anim_SetCollisionFlag_7D1EE0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void Anim_SetCollisionFlag_7D1EE0(u8* self)
{
    auto* collision = reinterpret_cast<CollisionFlags_7D1EE0*>(self + 0x458);
    UpdateFlags(collision, collision->flags | 0x40000);
}

// @decomp va=0x1407d1f10 symbol=Anim_ClearCollisionFlag_7D1F10 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void Anim_ClearCollisionFlag_7D1F10(u8* self)
{
    auto* collision = reinterpret_cast<CollisionFlags_7D1EE0*>(self + 0x458);
    UpdateFlags(collision, collision->flags & ~0x40000);
}
