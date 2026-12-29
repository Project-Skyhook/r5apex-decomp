// CDirtySpatialPartitionEntityList reset helper
#include "tier0/platform.h"

extern "C" u16 g_dirtyFlags_14235C8A0[];
extern "C" u64 g_dirtyHead_142364AD4;
extern "C" u32 g_dirtyIndices_14234C4A0[];
extern "C" u32 g_dirtyTail_142364ADC;
extern "C" u16 g_dirtyCount_142364AD0;

// @decomp va=0x140b71920 symbol=CDirtySpatialPartitionEntityList_Reset status=cleaned name=CDirtySpatialPartitionEntityList::vfunc_7 subsys=particles
extern "C" DECOMP_NOINLINE void CDirtySpatialPartitionEntityList_Reset()
{
    volatile u16* pFlg = g_dirtyFlags_14235C8A0;
    g_dirtyHead_142364AD4 = 0;
    volatile u32* pIdx = g_dirtyIndices_14234C4A0;
    g_dirtyTail_142364ADC = 0;
    for (u64 i = 0; i < 0x4100u; ++i)
    {
        *pIdx++ = 0xFFFFFFFFu;
        *pFlg++ = 0;
    }
    g_dirtyCount_142364AD0 = 0;
}
