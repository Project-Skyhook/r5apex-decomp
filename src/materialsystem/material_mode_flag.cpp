// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1403b4370 symbol=MaterialModeFlag_1403B4370 status=cleaned name=CMaterialGlue::vfunc_42 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u8 MaterialModeFlag_1403B4370(const u8* material, int mode)
{
    int enabled = 0;
    if (mode == 1)
    {
        enabled = mode;
        _ReadWriteBarrier();
    }
    return material[0x88] & enabled;
}
