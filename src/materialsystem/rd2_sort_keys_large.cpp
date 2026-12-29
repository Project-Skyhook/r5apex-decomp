// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine materialsystem: RenderSort::SortKeys implementation.
#include "tier0/platform.h"

#include <algorithm>

namespace RenderSort
{
struct LessKey
{
    bool operator()(u64 a, u64 b) const { return a < b; }
};
}
using namespace RenderSort;

// @decomp va=0x1404375b0 symbol=??$_Sort_unchecked@PEA_KULessKey@RenderSort@@@std@@YAXPEA_K0_JULessKey@RenderSort@@@Z status=cleaned name=RenderSort::SortKeys subsys=rendering
template void std::_Sort_unchecked(u64*, u64*, ptrdiff_t, LessKey);
