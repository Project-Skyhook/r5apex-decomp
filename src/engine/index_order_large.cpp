// Source Engine: IndexOrder record introsort and median estimation helpers.

#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace IndexOrder
{
struct Record
{
    unsigned key;
    unsigned index;
};

struct Less
{
    bool operator()(const Record& a, const Record& b) const
    {
        return a.key < b.key;
    }
};
 }
using namespace IndexOrder;

// @decomp va=0x14026ae40 symbol=??$_Sort_unchecked@PEAURecord@IndexOrder@@ULess@2@@std@@YAXPEAURecord@IndexOrder@@0_JULess@2@@Z status=cleaned name=IndexOrder::SortUnchecked subsys=engine_core
// @decomp va=0x14026f180 symbol=??$_Guess_median_unchecked@PEAURecord@IndexOrder@@ULess@2@@std@@YAXPEAURecord@IndexOrder@@00ULess@2@@Z status=cleaned name=IndexOrder::GuessMedianUnchecked subsys=engine_core
template void std::_Sort_unchecked(Record*, Record*, ptrdiff_t, Less);
