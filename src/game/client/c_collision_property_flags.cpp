#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CollisionEntity
{
    byte reserved[0x4d8];
    s32 mode;
};
struct CollisionProperty
{
    byte reserved[8];
    const CollisionEntity* entity;
    byte pad10[0x18];
    u32 flags;
};
}

// @decomp va=0x1407ef860 symbol=GetCollisionFlags_1407EF860 status=cleaned name=C_CollisionProperty::vfunc_26 subsys=animation
extern "C" DECOMP_NOINLINE u32 GetCollisionFlags_1407EF860(const CollisionProperty* self)
{
    if (self->entity->mode == 1)
        return 0x200;
    const u8 inverse = u8(~(self->flags >> 3));
    return (_mm_cvtsi128_si32(_mm_cvtsi32_si128(u32(inverse))) & 1u) << 3;
}
