// VPhysics and VTF texture argument-forwarding thunk
#include "tier0/platform.h"
#include <intrin.h>

extern "C" u64 ForwardTo_1405A34A0(u64, u64, u64);

// @decomp va=0x1405a3560 symbol=ForwardArgs_5A3560 status=cleaned name=CVTFTexture::vfunc_38 subsys=physics
extern "C" DECOMP_NOINLINE u64 ForwardArgs_5A3560(u64 a, u64 b, u64, u64)
{
    return ForwardTo_1405A34A0(a, b, *reinterpret_cast<u32*>(a + 0x1c));
}
