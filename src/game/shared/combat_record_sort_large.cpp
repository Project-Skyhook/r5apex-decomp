// Explicit std::_Sort_unchecked instantiation for 16-byte combat sort records.
#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace CombatSort
{
struct Record
{
    byte data[16];
};
using Less = bool (*)(const Record&, const Record&);
}
using namespace CombatSort;

// @decomp va=0x140aa6f10 symbol=??$_Sort_unchecked@PEAURecord@CombatSort@@P6A_NAEBU12@0@Z@std@@YAXPEAURecord@CombatSort@@0_JP6A_NAEBU12@2@Z@Z status=cleaned name=CombatSort_SortUnchecked subsys=weapons_and_combat
// @decomp va=0x140aa72a0 symbol=??$_Partition_by_median_guess_unchecked@PEAURecord@CombatSort@@P6A_NAEBU12@0@Z@std@@YA?AU?$pair@PEAURecord@CombatSort@@PEAU12@@0@PEAURecord@CombatSort@@0P6A_NAEBU23@1@Z@Z status=cleaned name=CombatSort_PartitionByMedianGuess subsys=weapons_and_combat
// @decomp va=0x140aa74f0 symbol=??$_Pop_heap_hole_by_index@PEAURecord@CombatSort@@U12@P6A_NAEBU12@0@Z@std@@YAXPEAURecord@CombatSort@@_J1$$QEAU12@P6A_NAEBU12@3@Z@Z status=cleaned name=CombatSort_PopHeapHoleByIndex subsys=weapons_and_combat
template void std::_Sort_unchecked(Record*, Record*, ptrdiff_t, Less);
