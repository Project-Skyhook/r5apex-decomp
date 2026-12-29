// @decomp-flags /d2SSAOptimizer-
// Source Engine: Legacy CModelLoader field pointer accessor (vfunc_4).
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x140253520 symbol=CModelLoader_vfunc_4_253520 status=cleaned name=CModelLoader::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE u8* CModelLoader_vfunc_4_253520(void*, u8* p)
{
    return p ? p + 4 : nullptr;
}
