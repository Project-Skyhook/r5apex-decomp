#include "tier0/pointer_bits.h"
#include "tier0/heap_stats.h"
#include "memory_report.h"

using namespace HeapStats;
using namespace MemoryReport;

namespace
{
extern "C"
{
    extern Heap* g_MSpaces_14D40B940[2];
    extern size_t g_MSpaceMagic_167F4F510;
    __declspec(noreturn) void Abort_1411BEAF0();
    int Format_1401B5A10(char*, size_t, const char*, ...);
    int WriteString_1411AC6DC(const char*, void*);
    void Warning(int, const char*, ...);
}

template<unsigned pageSize, unsigned offset>
FORCEINLINE void ReportPools(Output* out, byte* allocator, const char* label,
                            const s64& committed, const s64& allocated)
{
    for (int i = 0; i < 34; ++i)
    {
        // The page counters only track committed memory.
        int allocatedBlocks = 0, freeBlocks = 0;
        const PageBucket& pool = reinterpret_cast<const PagePools*>(allocator + offset)->buckets[i];
        Output_Print_14045E9A0(out, "Pool %2i: (size: %4u) blocks: allocated:%5i free:%5i committed:%5i (committed size:%4u kb)\n", i, pool.blockSize, allocatedBlocks, freeBlocks,
                             int(pageSize / pool.blockSize * pool.count), pool.count * (pageSize / 1024));
    }
    Output_Print_14045E9A0(out, "Totals (%s): Committed:%5u kb Allocated:%5u kb\n", label, unsigned(u64(committed) >> 10), unsigned(u64(allocated) >> 10));
}

FORCEINLINE Heap* CheckedSpace(int index)
{
    Heap* heap = g_MSpaces_14D40B940[index];
    if (heap->magic != g_MSpaceMagic_167F4F510)
        Abort_1411BEAF0();
    return heap;
}
}

// @decomp va=0x140461690 symbol=ReportPrivateMemoryInfo status=cleaned name=CStdMemAlloc::ReportPrivateMemoryInfo subsys=engine_core
extern "C" DECOMP_NOINLINE void ReportPrivateMemoryInfo(byte* allocator, Output* out)
{
    out = PointerOps::ThroughSimd(out);

    s64 committed, allocated;
    CountPoolBytes_14045F9C0(reinterpret_cast<PagePools*>(allocator + 0x10), &committed, &allocated);
    ReportPools<16384, 0x10>(out, allocator, "Fixed Page SBH", committed, allocated);
    auto* fallback = reinterpret_cast<PagePools*>(allocator + 0x10e0);
    auto* commitOut = PointerOps::ThroughSimd(&committed);
    auto* allocOut = PointerOps::ThroughSimd(&allocated);
    CountPoolBytes_14045F3C0(fallback, commitOut, allocOut);
    ReportPools<65536, 0x10e0>(out, allocator, "Fallback SBH", committed, allocated);
    for (int i = 0; i < 2; ++i)
    {
        alignas(16) MallInfo info = Heap_MallInfo(CheckedSpace(i));
        Heap* heap = CheckedSpace(i);
        char text[1024];
        Format_1401B5A10(text, sizeof(text),
            "\n"
            "dlmalloc mspace %d (%s)\n"
            "     %d:footprint     -%10zd (total space used by the mspace)\n"
            "     %d:footprint_max -%10zd (maximum total space used by the mspace)\n"
            "     %d:arena         -%10zd (non-mmapped space allocated from system)\n"
            "     %d:ordblks       -%10zd (number of free chunks)\n"
            "     %d:hblkhd        -%10zd (space in mmapped regions)\n"
            "     %d:usmblks       -%10zd (maximum total allocated space)\n"
            "     %d:uordblks      -%10zd (total allocated space)\n"
            "     %d:fordblks      -%10zd (total free space)\n"
            "     %d:keepcost      -%10zd (releasable (via malloc_trim) space)\n",
            i, i ? "medium-block" : "large-block",
            i, ptrdiff_t(heap->footprint), i, ptrdiff_t(heap->maxFootprint), i, ptrdiff_t(info.arena),
            i, ptrdiff_t(info.ordblks), i, ptrdiff_t(info.hblkhd), i, ptrdiff_t(info.usmblks),
            i, ptrdiff_t(info.uordblks), i, ptrdiff_t(info.fordblks), i, ptrdiff_t(info.keepcost));
        text[sizeof(text) - 1] = 0;
        if (out->stream)
            WriteString_1411AC6DC(text, out->stream);
        if (out->echo)
            Warning(1, "%s", text);
    }
}
