// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Facet
{
    byte pad00[0x20];
    double area;
    byte pad28[0x48];
    u32 flags;
};
}

// @decomp va=0x1405675c0 symbol=CompareFacetArea status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE int CompareFacetArea(Facet** a, Facet** b)
{
    auto left = *a;
    auto right = *b;
    if (!(left->flags & 0x80000))
        return -1;
    if (!(right->flags & 0x80000))
        return 1;
    if (left->area > right->area)
        return 1;
    if (left->area == right->area)
        return 0;
    return -1;
}
