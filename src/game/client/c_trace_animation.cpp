// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

#include <intrin.h>
extern "C" bool ShouldHitLinkedEntity_1408AE4B0(u8*, u8*, int);

// @decomp va=0x1408ae6d0 symbol=ShouldHitAnimationTarget_1408AE6D0 status=cleaned name=ShouldHitAnimationTarget subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldHitAnimationTarget_1408AE6D0(u8* self, u8* target, int mask)
{
    u8* owner = *reinterpret_cast<u8**>(self + 0xd8);
    if (!owner)
        return true;
    using Query = bool (*)(u8*);
    if ((*reinterpret_cast<Query**>(owner))[0x530 / 8](owner))
    {
        using Get = u8* (*)(u8*);
        u8* entity = (*reinterpret_cast<Get**>(target))[0x30 / 8](target);
        u32 flags = *reinterpret_cast<u32*>(owner + 0x394) >> 18;
        _ReadBarrier();
        if (flags & 1)
        {
            if ((*reinterpret_cast<Query**>(entity))[0x4b8 / 8](entity))
                return false;
            u32 other = *reinterpret_cast<u32*>(entity + 0x394) >> 7;
            _ReadBarrier();
            if (other & 1)
                return true;
        }
    }
    return ShouldHitLinkedEntity_1408AE4B0(self, target, mask);
}
