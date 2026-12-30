// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "mathlib/vmatrix.h"

namespace
{
extern "C" VMatrix g_Matrices_14198A170[];
extern "C" u32 g_Mask_14198A154;
extern "C" u32 g_Depth_14198A158[];
extern "C" void Multiply_1404092D0(VMatrix*, const VMatrix*, const VMatrix*);
}

// @decomp va=0x1403d0cf0 symbol=RenderContext_PushTransform status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void RenderContext_PushTransform(void*, int slot, const VMatrix* transform)
{
    g_Mask_14198A154 |= 1 << slot;
    u32& index = g_Depth_14198A158[slot];
    size_t base = size_t(slot) * 16;
    VMatrix* last = &g_Matrices_14198A170[base + index++];
    Multiply_1404092D0(&g_Matrices_14198A170[base + index], transform, last);
}
