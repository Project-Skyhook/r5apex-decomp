// @decomp-flags /GA
#include "tier0/platform.h"

namespace W10LeafBatch
{

extern "C" u64 g_FormatMasks_1413626D0[];

} // namespace W10LeafBatch

using namespace W10LeafBatch;

// Resolves supported DXGI format capability mask bits for fmtIdx and optionally writes the mode (0..3).
// @decomp va=0x14041b460 symbol=ResolveFormatMask_14041B460 status=cleaned name=ResolveFormatMask subsys=rendering
extern "C" DECOMP_NOINLINE u64 ResolveFormatMask_14041B460(u8 fmtIdx, u32 flags, u32* pOutMode)
{
    u64 mask = 3ULL;
    if (flags & 1)
        mask = 0xf000003ULL;
    if (flags & 2)
    {
        mask |= 0x300ULL;
        if (flags & 4)
            mask |= 0xc00ULL;
    }
    if (flags & 8)
        mask |= 0x7000ULL;
    mask &= g_FormatMasks_1413626D0[fmtIdx];
    if (pOutMode)
    {
        if ((mask & 0xf000000ULL) == 0x9000000ULL)
            *pOutMode = 3;
        else if ((mask & 3ULL) == 2ULL)
            *pOutMode = 1;
        else
            *pOutMode = ((mask & 0x300ULL) == 0x200ULL) ? 2u : 0u;
    }
    return mask;
}
