// @decomp-flags /fp:precise
// Source Engine: Unchecked introsort instantiation for float arrays.
#include <algorithm>

// @decomp va=0x140225aa0 symbol=??$_Sort_unchecked@PEAMU?$less@M@std@@@std@@YAXPEAM0_JU?$less@M@0@@Z status=cleaned name=FloatSort::SortUnchecked subsys=engine_core
template void std::_Sort_unchecked(float*, float*, std::ptrdiff_t, std::less<float>);
