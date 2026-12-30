#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct AmmoPoolEnt
{
    byte pad[0x5e70];
    u32 m_nCapacity;
};
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void AmmoPoolSet_140BE84D0(AmmoPoolEnt*, s32, s32);

static FORCEINLINE s32 CopyAmmoType(s32 type)
{
    u32 value;
    _addcarry_u32(0, type, 0, &value);
    return value;
}
}

// @decomp va=0x140dc5850 size=112 symbol=AmmoPool_SetCount_140DC5850 status=cleaned name=AmmoPool_SetCount subsys=server_and_world
extern "C" DECOMP_NOINLINE void AmmoPool_SetCount_140DC5850(AmmoPoolEnt* self, s32 type, s32 count)
{
    if (static_cast<u32>(type) >= 8u)
    {
        Warning_1408DDB70("AmmoPool_SetCount: Invalid ammo pool type %d.", type);
        return;
    }
    if (count < 0)
    {
        Warning_1408DDB70("AmmoPool_SetCount: Cannot set a negative ammo pool count.");
        count = 0;
    }
    else if (static_cast<u32>(count) > self->m_nCapacity)
    {
        Warning_1408DDB70("AmmoPool_SetCount: Cannot set ammo pool count more than its capacity.");
        count = static_cast<s32>(self->m_nCapacity);
    }
    else
        return AmmoPoolSet_140BE84D0(self, type, count);
    auto* pool = reinterpret_cast<AmmoPoolEnt*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
    AmmoPoolSet_140BE84D0(pool, CopyAmmoType(type), count);
}
