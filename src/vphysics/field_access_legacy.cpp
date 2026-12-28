// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1405935a0 symbol=CVPhysicsParse_vfunc_1_5935A0 status=matched name=CVPhysicsParse::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE u64* CVPhysicsParse_vfunc_1_5935A0(u64* p)
{
    return p[1] ? p + 2 : nullptr;
}
