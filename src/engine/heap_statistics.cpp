#include "tier0/platform.h"
namespace
{
struct Heap
{
    byte reserved[0x40];
    size_t magic;
};
extern "C" Heap* g_Large_14D40B940;
extern "C" size_t g_Magic_167F4F510;
extern "C" __declspec(noreturn) void Abort_1411BEAF0();
extern "C" void GetHeapStats_1404697F0(void* stats, Heap* heap);
}

// @decomp va=0x140462470 symbol=CStdMemAlloc_GetHeapStats status=cleaned name=CStdMemAlloc::vfunc_36 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStdMemAlloc_GetHeapStats(void*, u64* used, u64* freeBytes)
{
    if (used && freeBytes)
    {
        Heap* heap = g_Large_14D40B940;
        if (heap->magic != g_Magic_167F4F510)
            Abort_1411BEAF0();
        u64 stats[10];
        GetHeapStats_1404697F0(stats, heap);
        *freeBytes = 0;
        *used = 0;
    }
}
