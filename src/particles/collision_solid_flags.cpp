#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntitySmall { byte pad[0x3a4]; u32 prop3A4; };
struct CollisionPropSmall
{
    u8 pad_00[0x08];
    EntitySmall* owner; // +0x08
    float mins[3];      // +0x10
    float maxs[3];      // +0x1c
    u32 solidFlags;     // +0x28
    u8 pad_2c[0x04];
    u8 dirty;           // +0x30
};
}

// @decomp va=0x140b72610 symbol=CCollisionProperty_vfunc26_140B72610 status=cleaned name=sub_140b72610 subsys=particles
extern "C" DECOMP_NOINLINE u32 CCollisionProperty_vfunc26_140B72610(CollisionPropSmall* self)
{
    if (self->owner->prop3A4 == 1)
        return 0x200;
    u8 bit = static_cast<u8>(~static_cast<u8>(self->solidFlags >> 3));
    u32 state;
    _addcarry_u32(0, bit, 0, &state);
    return (state & 1) << 3;
}
