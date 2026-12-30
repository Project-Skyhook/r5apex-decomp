#include <intrin.h>
#include "tier0/platform.h"

// @decomp va=0x140736af0 symbol=MarkEffectActive_140736AF0 status=cleaned name=MarkEffectActive subsys=client_entities
extern "C" DECOMP_NOINLINE void MarkEffectActive_140736AF0(u8* self)
{
    if (*reinterpret_cast<u16*>(self + 0xa8) != 0 || *reinterpret_cast<int*>(self + 0x150) != 0)
        return;
    u32 flags = *reinterpret_cast<u32*>(self + 0x14c);
    if (!(flags & 2u))
        return;
    _ReadWriteBarrier();
    if (!(flags & 4u))
        *reinterpret_cast<u32*>(self + 0xc0) |= 1;
}

// @decomp va=0x1406183a0 symbol=GetEntityInterface_1406183A0 status=cleaned name=GetEntityInterface subsys=client_entities
extern "C" DECOMP_NOINLINE u8* GetEntityInterface_1406183A0(u8* self)
{
    if (!self[0x4f4])
        return nullptr;
    u8* entity = self - 0x10;
    return entity ? self + 0x18 : nullptr;
}
