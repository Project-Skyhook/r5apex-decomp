// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace NetworkSort
{
struct Record
{
    float key;
    byte data[12];
};

struct Less
{
    bool operator()(const Record& a, const Record& b) const
    {
        return a.key < b.key;
    }
};
 }
using namespace NetworkSort;

// @decomp va=0x1402ba5b0 symbol=??$_Partition_by_median_guess_unchecked@PEAURecord@NetworkSort@@ULess@2@@std@@YA?AU?$pair@PEAURecord@NetworkSort@@PEAU12@@0@PEAURecord@NetworkSort@@0ULess@3@@Z status=matched name=sub_1402ba5b0 subsys=network
// @decomp va=0x1402ba880 symbol=??$_Guess_median_unchecked@PEAURecord@NetworkSort@@ULess@2@@std@@YAXPEAURecord@NetworkSort@@00ULess@2@@Z status=matched name=sub_1402ba880 subsys=network
template void std::_Sort_unchecked(Record*, Record*, ptrdiff_t, Less);
