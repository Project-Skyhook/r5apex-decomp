// @decomp-flags /fp:precise
#include <algorithm>

// MSVC 14.13 float sort helpers. The partition returns the equal-key range.
// @decomp va=0x1402287e0 symbol=??$_Guess_median_unchecked@PEAMU?$less@M@std@@@std@@YAXPEAM00U?$less@M@0@@Z status=matched name=sub_1402287e0 subsys=engine_core
template void std::_Guess_median_unchecked(float*, float*, float*, std::less<float>);

// @decomp va=0x140227170 symbol=??$_Partition_by_median_guess_unchecked@PEAMU?$less@M@std@@@std@@YA?AU?$pair@PEAMPEAM@0@PEAM0U?$less@M@0@@Z status=matched name=sub_140227170 subsys=engine_core
template std::pair<float*, float*> std::_Partition_by_median_guess_unchecked(float*, float*, std::less<float>);
