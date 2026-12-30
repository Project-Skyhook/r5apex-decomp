// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/client: ClientSort::SortKeys implementation.
#include "tier0/platform.h"

#include <algorithm>

namespace ClientSort
{
struct Item { u64 value; };
struct GreaterKey
{
    bool operator()(Item a, Item b) const { return a.value > b.value; }
};
}
using namespace ClientSort;

// @decomp va=0x1406bca60 symbol=??$_Guess_median_unchecked@PEAUItem@ClientSort@@UGreaterKey@2@@std@@YAXPEAUItem@ClientSort@@00UGreaterKey@2@@Z status=cleaned name=ClientSort::GuessMedian subsys=client_entities
// @decomp va=0x1406b7ce0 symbol=??$_Sort_unchecked@PEAUItem@ClientSort@@UGreaterKey@2@@std@@YAXPEAUItem@ClientSort@@0_JUGreaterKey@2@@Z status=cleaned name=ClientSort::SortKeys subsys=client_entities
template void std::_Sort_unchecked(Item*, Item*, ptrdiff_t, GreaterKey);
