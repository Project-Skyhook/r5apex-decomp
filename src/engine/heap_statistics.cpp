#include "tier0/heap_stats.h"
using namespace HeapStats;

namespace
{
extern "C" Heap* g_MSpaces_14D40B940[2];
extern "C" size_t g_MSpaceMagic_167F4F510;
extern "C" __declspec(noreturn) void Abort_1411BEAF0();
}

// @decomp va=0x140462470 symbol=CStdMemAlloc_GetHeapStats status=cleaned name=CStdMemAlloc::vfunc_36 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStdMemAlloc_GetHeapStats(void*, u64* used, u64* freeBytes)
{
    if (used && freeBytes)
    {
        Heap* heap = g_MSpaces_14D40B940[0];
        if (heap->magic != g_MSpaceMagic_167F4F510)
            Abort_1411BEAF0();
        Heap_MallInfo(heap);
        *freeBytes = 0;
        *used = 0;
    }
}
