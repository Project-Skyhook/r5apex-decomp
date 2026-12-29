// @decomp-flags /fp:precise
// Source Engine networksystem: std::_Pop_heap_hole_by_index instantiation for NetworkPriority::Record min-heap.
#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace NetworkPriority
{
struct Record
{
    float key;
    byte data[12];
};

struct Less
{
    bool operator()(const Record& a, const Record& b) const
    {
        return a.key < b.key;
    }
};
 }
using namespace NetworkPriority;

// @decomp va=0x1402baa40 symbol=??$_Pop_heap_hole_by_index@PEAURecord@NetworkPriority@@U12@ULess@2@@std@@YAXPEAURecord@NetworkPriority@@_J1$$QEAU12@ULess@2@@Z status=cleaned name=NetworkPriority::PopHeapHoleByIndex subsys=network
template void std::_Pop_heap_hole_by_index(Record*, ptrdiff_t, ptrdiff_t, Record&&, Less);
