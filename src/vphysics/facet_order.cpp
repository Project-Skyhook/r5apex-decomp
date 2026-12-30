#include "tier0/platform.h"

namespace
{
struct FacetOrder
{
    byte pad[0x68];
    int visit, id;
    unsigned merges : 9;
};
}

// @decomp va=0x140567610 size=26 symbol=CompareMerge_140567610 status=cleaned
extern "C" DECOMP_NOINLINE int CompareMerge_140567610(const void* left, const void* right)
{
    auto a = *static_cast<const FacetOrder* const*>(left);
    auto b = *static_cast<const FacetOrder* const*>(right);
    return int(a->merges) - int(b->merges);
}

// @decomp va=0x140567630 size=37 symbol=CompareVisit_140567630 status=cleaned
extern "C" DECOMP_NOINLINE int CompareVisit_140567630(const void* left, const void* right)
{
    auto a = *static_cast<const FacetOrder* const*>(left);
    auto b = *static_cast<const FacetOrder* const*>(right);
    return (a->visit ? a->visit : -a->id) - (b->visit ? b->visit : -b->id);
}
