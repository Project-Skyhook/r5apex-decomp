// Particles: sorts raw particle byte records using a bounded introsort.
#include "tier0/platform.h"
#include <algorithm>

namespace ParticleByteSort
{
struct Less
{
    bool operator()(u8 a, u8 b) const { return a < b; }
};
extern "C" void ByteInsertionSort(u8*, u8*);

// @decomp va=0x140f41260 symbol=SortParticleBytes_140F41260 status=cleaned name=SortParticleBytes subsys=particles
extern "C" DECOMP_NOINLINE void SortParticleBytes_140F41260(u8* begin, u8* end, ptrdiff_t budget, Less less)
{
    ptrdiff_t size;
    while ((size = end - begin) > 32 && budget > 0)
    {
        auto equal = std::_Partition_by_median_guess_unchecked(begin, end, less);
        budget = (budget >> 1) + (budget >> 2);
        if (equal.first - begin < end - equal.second)
        {
            SortParticleBytes_140F41260(begin, equal.first, budget, less);
            begin = equal.second;
        }
        else
        {
            SortParticleBytes_140F41260(equal.second, end, budget, less);
            end = equal.first;
        }
    }
    if (size > 32)
    {
        std::_Make_heap_unchecked(begin, end, less);
        std::_Sort_heap_unchecked(begin, end, less);
    }
    else if (size >= 2)
        ByteInsertionSort(begin, end);
}
}
