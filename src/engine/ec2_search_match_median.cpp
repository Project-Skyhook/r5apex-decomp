// Source Engine engine: OrderSearchMatchMedian implementation.
#include "tier0/platform.h"
#include <utility>

namespace
{
struct Search
{
    const char* needle;
    const char* entries;
};
}

extern "C" bool CompareSearchMatches_14026D140(const Search**, const size_t*, const size_t*);

// @decomp va=0x14026fc90 symbol=OrderSearchMatchMedian_14026FC90 status=cleaned name=OrderSearchMatchMedian subsys=engine_core
extern "C" DECOMP_NOINLINE void OrderSearchMatchMedian_14026FC90(size_t* first, size_t* middle, size_t* last, const Search* search)
{
    if (CompareSearchMatches_14026D140(&search, middle, first))
        std::swap(*middle, *first);
    if (CompareSearchMatches_14026D140(&search, last, middle))
    {
        const size_t oldMiddle = *middle;
        const size_t newMiddle = *last;
        *last = oldMiddle;
        *middle = newMiddle;
        if (CompareSearchMatches_14026D140(&search, middle, first))
        {
            *middle = *first;
            *first = newMiddle;
        }
    }
}
