// AI navigation bitvector minimum-value index search helper.

#include "tier0/platform.h"
#include <float.h>

struct CBitVec
{
    u8 pad_00[0x08];
    u32* m_pInts; // +0x08
};

// Scans indices [0, count) where the corresponding bit in mask is set and returns
// the index with the smallest float value in values[], or -1 if no bit is set.
// @decomp va=0x140f1b5a0 symbol=BitVec_FindMinFloatIndex status=cleaned name=BitVec_FindMinFloatIndex subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 BitVec_FindMinFloatIndex(CBitVec* mask, const f32* values, s32 count)
{
    s32 bestIdx = -1;
    f32 bestVal = FLT_MAX;
    for (s32 i = 0; i < count; ++i)
    {
        if (mask->m_pInts[i >> 5] & (1u << (i & 31)))
        {
            f32 v = values[i];
            if (bestVal > v)
            {
                bestIdx = i;
                bestVal = v;
            }
        }
    }
    return bestIdx;
}
