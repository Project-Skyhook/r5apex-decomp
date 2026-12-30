#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct RangeList
{
    // Each pair contains a starting index followed by a count.
    u32 entries[32768 * 2];
    u32 size;
};
extern "C" RangeList g_RangeLists_164EB4700[28];
extern "C" const u32* g_Indices_1693B4C20;
extern "C" u64* g_Marked_164C7CAA0;
}

// @decomp va=0x140912e80 symbol=MarkNewRanges_140912E80 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE void MarkNewRanges_140912E80(u32* positions)
{
    for (size_t i = 0; i < 28; ++i)
    {
        size_t end = g_RangeLists_164EB4700[i].size;
        size_t start = positions[i];
        positions[i] = u32(end);
        if (start != end)
        {
            const u32* cursor = &g_RangeLists_164EB4700[i].entries[start * 2 + 1];
            size_t remaining = end - start;
            do
            {
                u32 first = cursor[-1];
                size_t count = *cursor;
                _ReadBarrier();
                const u32* index = g_Indices_1693B4C20 + first;
                do
                {
                    size_t bit = *index++;
                    g_Marked_164C7CAA0[bit >> 6] |= 1ull << (bit & 63);
                } while (--count);
                cursor += 2;
            } while (--remaining);
        }
    }
}
