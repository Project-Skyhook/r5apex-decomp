// @decomp-flags /fp:precise
// Source Engine networksystem: std::sort median-guess partitioning helpers for priority records.
#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace NetworkSort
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
using namespace NetworkSort;

extern "C" void PopNetworkPriorityHeap_1402BAA40(Record*, ptrdiff_t, ptrdiff_t, Record&&, Less);

// Keep heap removal out of line while heap construction can inline.
template <>
inline void std::_Pop_heap_hole_unchecked<Record*, Record, Less>(Record* first, Record* last, Record* dest, Record&& value, Less less)
{
    *dest = std::move(*first);
    PopNetworkPriorityHeap_1402BAA40(first, 0, last - first, std::move(value), less);
}

// @decomp va=0x1402ba5b0 symbol=??$_Partition_by_median_guess_unchecked@PEAURecord@NetworkSort@@ULess@2@@std@@YA?AU?$pair@PEAURecord@NetworkSort@@PEAU12@@0@PEAURecord@NetworkSort@@0ULess@3@@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<NetworkSort::Record> subsys=network
// @decomp va=0x1402ba880 symbol=??$_Guess_median_unchecked@PEAURecord@NetworkSort@@ULess@2@@std@@YAXPEAURecord@NetworkSort@@00ULess@2@@Z status=cleaned name=std::_Guess_median_unchecked<NetworkSort::Record> subsys=network
// @decomp va=0x1402ba2d0 symbol=??$_Sort_unchecked@PEAURecord@NetworkSort@@ULess@2@@std@@YAXPEAURecord@NetworkSort@@0_JULess@2@@Z status=cleaned name=std::_Sort_unchecked<NetworkSort::Record> subsys=network
template void std::_Sort_unchecked(Record*, Record*, ptrdiff_t, Less);
