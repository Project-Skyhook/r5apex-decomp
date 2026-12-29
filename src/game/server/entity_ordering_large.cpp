// @decomp-flags /fp:precise
// std::_Sort_unchecked template instantiations for ordering server entity pointers by float fields.
#include "tier0/platform.h"
#include <algorithm>

namespace EntityOrdering
{
struct AscendingB10
{
    bool operator()(const u8* a, const u8* b) const
    {
        return *reinterpret_cast<const float*>(a + 0xb10) < *reinterpret_cast<const float*>(b + 0xb10);
    }
};
struct DescendingB3C
{
    bool operator()(const u8* a, const u8* b) const
    {
        return *reinterpret_cast<const float*>(a + 0xb3c) > *reinterpret_cast<const float*>(b + 0xb3c);
    }
};
}
using namespace EntityOrdering;

// @decomp va=0x140d27910 symbol=??$_Sort_unchecked@PEAPEAEUAscendingB10@EntityOrdering@@@std@@YAXPEAPEAE0_JUAscendingB10@EntityOrdering@@@Z status=cleaned name=EntityOrdering::SortAscendingB10 subsys=server_and_world
// @decomp va=0x140e7d350 symbol=??$_Sort_unchecked@PEAPEAEUDescendingB3C@EntityOrdering@@@std@@YAXPEAPEAE0_JUDescendingB3C@EntityOrdering@@@Z status=cleaned name=EntityOrdering::SortDescendingB3C subsys=server_and_world
// @decomp va=0x140d28ca0 symbol=??$_Partition_by_median_guess_unchecked@PEAPEAEUAscendingB10@EntityOrdering@@@std@@YA?AU?$pair@PEAPEAEPEAPEAE@0@PEAPEAE0UAscendingB10@EntityOrdering@@@Z status=cleaned name=EntityOrdering::PartitionMedianAscendingB10 subsys=server_and_world
// @decomp va=0x140e7ebf0 symbol=??$_Partition_by_median_guess_unchecked@PEAPEAEUDescendingB3C@EntityOrdering@@@std@@YA?AU?$pair@PEAPEAEPEAPEAE@0@PEAPEAE0UDescendingB3C@EntityOrdering@@@Z status=cleaned name=EntityOrdering::PartitionMedianDescendingB3C subsys=server_and_world
// @decomp va=0x140d299b0 symbol=??$_Guess_median_unchecked@PEAPEAEUAscendingB10@EntityOrdering@@@std@@YAXPEAPEAE00UAscendingB10@EntityOrdering@@@Z status=cleaned name=EntityOrdering::GuessMedianAscendingB10 subsys=server_and_world
// @decomp va=0x140e7ff10 symbol=??$_Guess_median_unchecked@PEAPEAEUDescendingB3C@EntityOrdering@@@std@@YAXPEAPEAE00UDescendingB3C@EntityOrdering@@@Z status=cleaned name=EntityOrdering::GuessMedianDescendingB3C subsys=server_and_world

template void std::_Sort_unchecked(u8**, u8**, ptrdiff_t, AscendingB10);
template void std::_Sort_unchecked(u8**, u8**, ptrdiff_t, DescendingB3C);
