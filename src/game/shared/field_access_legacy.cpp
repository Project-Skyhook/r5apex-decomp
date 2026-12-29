// @decomp-flags /d2SSAOptimizer-
// Source Engine: Legacy viewmodel field pointer accessor (vfunc_230).
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1407e8360 symbol=C_BaseViewModel_vfunc_230_7E8360 status=cleaned name=C_BaseViewModel::vfunc_230 subsys=animation
extern "C" DECOMP_NOINLINE u8* C_BaseViewModel_vfunc_230_7E8360(u8* p)
{
    return p[0x4c00] ? p + 0x4c04 : nullptr;
}
