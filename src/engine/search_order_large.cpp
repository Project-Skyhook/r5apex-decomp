// Source Engine: Substring-match-position introsort instantiation for 128-byte name tables.

#include "tier0/platform.h"
#include <algorithm>

namespace SearchOrder
{
extern "C" const char* Find_14047C870(const char*, const char*);
extern "C" int Compare_140466D30(const char*, const char*);

struct ByMatch
{
    const char* needle;
    const char* names;

    bool operator()(size_t left, size_t right) const
    {
        const char* a = names + left * 128;
        const char* b = names + right * 128;
        const char* x = Find_14047C870(a, needle);
        if (!x)
            return false;
        const char* y = Find_14047C870(b, needle);
        if (!y)
            return true;
        size_t first = x - a;
        size_t second = y - b;
        if (first == second)
            return Compare_140466D30(a, b) < 0;
        return first < second;
    }
};
}
using SearchPredicate = std::_Ref_fn<SearchOrder::ByMatch>;

// @decomp va=0x14026ab50 symbol=??$_Sort_unchecked@PEA_KU?$_Ref_fn@UByMatch@SearchOrder@@@std@@@std@@YAXPEA_K0_JU?$_Ref_fn@UByMatch@SearchOrder@@@0@@Z status=cleaned name=SearchOrder::SortUnchecked subsys=engine_core
template void std::_Sort_unchecked(size_t*, size_t*, ptrdiff_t, SearchPredicate);
