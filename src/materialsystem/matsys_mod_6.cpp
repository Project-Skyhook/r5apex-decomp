// Explicit std::_Sort_unchecked instantiation for 8-byte render sort records.
#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace RenderSort
{
struct Record
{
    float x, y;
    Record(const Record& r) : x(r.x), y(r.y) {}
    Record& operator=(const Record& r) { x = r.x; y = r.y; return *this; }
};
using Less = bool (*)(const Record&, const Record&);
}
using namespace RenderSort;

// @decomp va=0x140416030 symbol=??$_Sort_unchecked@PEAURecord@RenderSort@@P6A_NAEBU12@0@Z@std@@YAXPEAURecord@RenderSort@@0_JP6A_NAEBU12@2@Z@Z status=cleaned name=RenderSort_SortUnchecked subsys=rendering
// @decomp va=0x1404163d0 symbol=??$_Partition_by_median_guess_unchecked@PEAURecord@RenderSort@@P6A_NAEBU12@0@Z@std@@YA?AU?$pair@PEAURecord@RenderSort@@PEAU12@@0@PEAURecord@RenderSort@@0P6A_NAEBU23@1@Z@Z status=cleaned name=RenderSort_PartitionByMedianGuess subsys=rendering
template void std::_Sort_unchecked(Record*, Record*, ptrdiff_t, Less);
