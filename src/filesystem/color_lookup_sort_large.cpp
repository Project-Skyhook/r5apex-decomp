// @decomp-flags /fp:precise
// Source Engine filesystem: std::_Pop_heap_hole_by_index instantiation for ColorSort weight lookup table.
#include "tier0/platform.h"
#include <algorithm>

namespace ColorSort
{
struct Lookup
{
    u8 pad[0x20];
    float weight;
    float nextWeight;
    u16 texture;
    u16 flags;
};
struct Lookups
{
    void* vtable;
    int active[32];
    Lookup entries[32];
    u16 indices[32];
    u32 count;
};

extern "C" Lookups g_Lookups_14C199FC0;

struct HigherWeight
{
    bool operator()(u16 a, u16 b) const
    {
        return g_Lookups_14C199FC0.entries[a].weight > g_Lookups_14C199FC0.entries[b].weight;
    }
};
}

template void std::partial_sort(u16*, u16*, u16*, ColorSort::HigherWeight);

// @decomp va=0x1403ab260 symbol=??$_Pop_heap_hole_by_index@PEAGGUHigherWeight@ColorSort@@@std@@YAXPEAG_J1$$QEAGUHigherWeight@ColorSort@@@Z status=cleaned name=ColorSort::PopHeapHoleByIndex subsys=files_and_rpak
