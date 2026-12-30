#include <intrin.h>
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

extern "C" void CEnvLight_On_140C94D80(u8*);
extern "C" void CEnvLight_Off_140C94E00(u8*);

// @decomp va=0x140c94d30 size=71 status=cleaned symbol=CEnvLight_vfunc_128 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CEnvLight_vfunc_128(u8* self, void*, void*, s32 useType, u32 flags)
{
    if (!(flags & 1u))
        return;
    if (*reinterpret_cast<s32*>(self + 0xB10) < 0x20)
        return;
    u32 entFlags = *reinterpret_cast<u32*>(self + 0x5B4);
    u32 isOffInput = _mm_cvtsi128_si32(_mm_cvtsi32_si128(~entFlags & 1u));
    unsigned isOffBits;
    _addcarry_u32(0, static_cast<unsigned>(isOffInput), 0, &isOffBits);
    u32 isOff = static_cast<u32>(isOffBits);
    if (useType != 2 && useType != 3)
    {
        if (isOff)
        {
            if (useType == 1)
                return;
        }
        else if (useType == 0)
            return;
    }
    if (entFlags & 1u)
        CEnvLight_On_140C94D80(self);
    else
        CEnvLight_Off_140C94E00(self);
}
