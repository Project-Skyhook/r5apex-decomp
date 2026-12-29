// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientRecordPartition
{
struct Record {
    byte reserved[0xea0];
    uint64_t key;
};
struct DescendingKey {
    bool operator()(const Record* first, const Record* second) const
    {
        return first->key > second->key;
    }
};
}

using ClientRecordPointerArray = ClientRecordPartition::Record**;
using ClientRecordPointerCompare = ClientRecordPartition::DescendingKey;
namespace ClientRecordPartition {
struct SecondaryDescendingKey : DescendingKey {};
}
namespace std
{
// Keep partitioning out of line for the record-pointer sort.
template<> DECOMP_NOINLINE pair<ClientRecordPointerArray, ClientRecordPointerArray>
_Partition_by_median_guess_unchecked<ClientRecordPointerArray, ClientRecordPointerCompare>(
    ClientRecordPointerArray first, ClientRecordPointerArray last, ClientRecordPointerCompare)
{
    return _Partition_by_median_guess_unchecked(first, last, ClientRecordPartition::SecondaryDescendingKey{});
}
}

// @decomp va=0x1406b8e70 symbol=??$_Partition_by_median_guess_unchecked@PEAPEAURecord@ClientRecordPartition@@USecondaryDescendingKey@2@@std@@YA?AU?$pair@PEAPEAURecord@ClientRecordPartition@@PEAPEAU12@@0@PEAPEAURecord@ClientRecordPartition@@0USecondaryDescendingKey@3@@Z status=matched name=sub_1406b8e70 subsys=client_entities
auto g_KeepClientRecordPartition = &std::_Partition_by_median_guess_unchecked<ClientRecordPointerArray, ClientRecordPointerCompare>;

// @decomp va=0x1406b4210 symbol=??$_Sort_unchecked@PEAPEAURecord@ClientRecordPartition@@UDescendingKey@2@@std@@YAXPEAPEAURecord@ClientRecordPartition@@0_JUDescendingKey@2@@Z status=matched name=sub_1406b4210 subsys=client_entities
auto g_KeepClientRecordSort = &std::_Sort_unchecked<ClientRecordPointerArray, ClientRecordPointerCompare>;

