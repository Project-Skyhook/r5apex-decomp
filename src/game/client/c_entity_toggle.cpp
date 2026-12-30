// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1409261a0 symbol=ClientEntityToggle_1409261A0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientEntityToggle_1409261A0(u8* entity)
{
    u8 flags = entity[0x31e] >> 5;
    _ReadWriteBarrier();
    if (!(flags & 1))
        reinterpret_cast<void (*)(void*, int)>((*reinterpret_cast<void***>(entity))[0x8c8 / 8])(entity, 0);
}
