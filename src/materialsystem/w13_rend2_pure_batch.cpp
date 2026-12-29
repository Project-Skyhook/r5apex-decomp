#include "tier0/platform.h"

namespace SortMedian
{

struct SortItem16
{
    unsigned long long key;
    unsigned long long val;
};

static __forceinline void SwapItem16(SortItem16* a, SortItem16* b)
{
    SortItem16 tmp = *a;
    *a = *b;
    *b = tmp;
}

static __forceinline void Med3Item16(SortItem16* first, SortItem16* mid, SortItem16* last)
{
    if (mid->key < first->key)
        SwapItem16(mid, first);
    if (last->key < mid->key)
    {
        SwapItem16(last, mid);
        if (mid->key < first->key)
            SwapItem16(mid, first);
    }
}

// Selects a pivot median for 16-byte key/value entries using ninther (>40 elements) or median-of-3.
// @decomp va=0x140443540 symbol=GuessMedian16_140443540 status=cleaned name=GuessMedian16 subsys=rendering
extern "C" void GuessMedian16_140443540(SortItem16* first, SortItem16* mid, SortItem16* last)
{
    long long count = last - first;
    if (count > 40)
    {
        long long step = (count + 1) >> 3;
        long long twoStep = step * 2;
        Med3Item16(first, first + step, first + twoStep);
        Med3Item16(mid - step, mid, mid + step);
        Med3Item16(last - twoStep, last - step, last);
        Med3Item16(first + step, mid, last - step);
    }
    else
    {
        Med3Item16(first, mid, last);
    }
}

} // namespace SortMedian
