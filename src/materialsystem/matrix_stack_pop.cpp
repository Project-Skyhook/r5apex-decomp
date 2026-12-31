#include "tier0/index_bits.h"

extern "C" u32 g_DirtyMask_14198a154;
extern "C" s32 g_StackTops_14198a158[];
extern "C" s32 g_ModelTop_14198a164;

// @decomp va=0x14040a120 size=44 status=cleaned symbol=MatStack_Pop_14040A120 subsys=rendering
extern "C" DECOMP_NOINLINE void MatStack_Pop_14040A120(s32 idx)
{
    const u32 mask = IndexOps::ThroughCarry(1u << idx);
    g_DirtyMask_14198a154 |= mask;
    --g_StackTops_14198a158[idx];
    _ReadWriteBarrier();
    if (idx == 0)
    {
        g_DirtyMask_14198a154 |= 8u;
        --g_ModelTop_14198a164;
    }
}
