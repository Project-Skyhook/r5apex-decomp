// Rendering: implements SortHighWeights, SortLowWeights.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace
{
struct Weight { int index; float weight; };
extern "C" Weight g_Weights_1699EF320[];
extern "C" Weight g_Weights_169BEF320[];
}

// @decomp va=0x1403ebb80 symbol=SortHighWeights_1403EBB80 status=cleaned name=SortHighWeights subsys=rendering
extern "C" DECOMP_NOINLINE void SortHighWeights_1403EBB80(Weight* first, Weight* mid, Weight* last)
{
    first = g_Weights_1699EF320;
    auto less = [](const Weight& a, const Weight& b) { return a.weight > b.weight; };
    if (first == mid)
        return;
    std::_Make_heap_unchecked(first, mid, less);
    for (Weight* next = mid; next < last; ++next)
    {
        if (less(*next, *first))
        {
            Weight value = *next;
            std::_Pop_heap_hole_unchecked(first, mid, next, std::move(value), less);
        }
    }
    std::_Sort_heap_unchecked(first, mid, less);
}

// @decomp va=0x1403ebe50 symbol=SortLowWeights_1403EBE50 status=cleaned name=SortLowWeights subsys=rendering
extern "C" DECOMP_NOINLINE void SortLowWeights_1403EBE50(Weight* first, Weight* mid, Weight* last)
{
    first = g_Weights_169BEF320;
    auto less = [](const Weight& a, const Weight& b) { return a.weight < b.weight; };
    if (first == mid)
        return;
    std::_Make_heap_unchecked(first, mid, less);
    for (Weight* next = mid; next < last; ++next)
    {
        if (less(*next, *first))
        {
            Weight value = *next;
            std::_Pop_heap_hole_unchecked(first, mid, next, std::move(value), less);
        }
    }
    std::_Sort_heap_unchecked(first, mid, less);
}

