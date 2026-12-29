// @decomp-ltcg
#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace ResourceOrder
{
struct Record
{
    u64 priority;
    byte pad[24];
    u64 key;
    byte pad2[6];
    u16 index;
    byte data[16];
};

struct Less
{
    bool operator()(const Record& a, const Record& b) const
    {
        if (a.priority != b.priority)
            return a.priority > b.priority;
        if (a.key != b.key)
            return a.key < b.key;
        return a.index < b.index;
    }
};
}
using namespace ResourceOrder;

// @decomp va=0x140451650 symbol=??$_Partition_by_median_guess_unchecked@PEAURecord@ResourceOrder@@ULess@2@@std@@YA?AU?$pair@PEAURecord@ResourceOrder@@PEAU12@@0@PEAURecord@ResourceOrder@@0ULess@3@@Z status=cleaned name=ResourceOrder::PartitionByMedianGuess subsys=engine_core
auto g_ResourcePartition = &std::_Partition_by_median_guess_unchecked<Record*, Less>;
