// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <algorithm>

namespace RenderSort
{
struct Record
{
    u64 key;
    u64 value;
};
struct Less
{
    bool operator()(const Record& a, const Record& b) const
    {
        return a.key < b.key;
    }
};
}
using namespace RenderSort;

// @decomp va=0x140442980 symbol=??$_Sort_unchecked@PEAURecord@RenderSort@@ULess@2@@std@@YAXPEAURecord@RenderSort@@0_JULess@2@@Z status=matched name=sub_140442980 subsys=rendering
template void std::_Sort_unchecked(Record*, Record*, ptrdiff_t, Less);
