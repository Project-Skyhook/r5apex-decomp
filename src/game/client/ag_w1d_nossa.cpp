// @decomp-flags /d2SSAOptimizer-
// Client entities (< 200 B): sort comparator matched under /d2SSAOptimizer-.
#include "tier0/platform.h"

namespace AgW1dNossa
{

struct SortEntry
{
    s32 a;
    s32 b;
    s16 c;
    u16 d;
    u8 pad0C[0x54];
    u64 e;
    u8 pad68[0x3f];
    u8 flags;
};

} // namespace AgW1dNossa

using namespace AgW1dNossa;

// @decomp va=0x1407291e0 symbol=CompareSortEntries_1407291E0 status=cleaned name=sub_1407291e0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CompareSortEntries_1407291E0(const SortEntry* lhs, const SortEntry* rhs)
{
    u32 lf = lhs->flags;
    u32 rf = rhs->flags;
    if ((lf ^ rf) & 1)
        return !(lf & 1);
    if (lhs->c != rhs->c)
        return lhs->c > rhs->c;
    if (lhs->d != rhs->d)
        return lhs->d > rhs->d;
    if (lhs->e != rhs->e)
        return lhs->e > rhs->e;
    if (lhs->a != rhs->a)
        return lhs->a > rhs->a;
    return lhs->b > rhs->b;
}
