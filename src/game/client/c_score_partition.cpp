// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>
#include <intrin.h>

namespace ClientScorePartition
{
struct Item
{
    u32 id, score, value;
    int order;
};
struct Compare
{
    bool operator()(const Item& a, const Item& b) const
    {
        return a.order < b.order || (a.order == b.order && a.score > b.score);
    }
};

static DECOMP_NOINLINE void Median_14091D190(Item* first, Item* mid, Item* last, Compare less)
{
    if (less(*mid, *first))
        std::iter_swap(mid, first);
    if (less(*last, *mid))
    {
        std::iter_swap(last, mid);
        if (less(*mid, *first))
            std::iter_swap(mid, first);
    }
}
}

namespace std
{
template<> __forceinline void _Guess_median_unchecked(ClientScorePartition::Item* first, ClientScorePartition::Item* mid,
                                                    ClientScorePartition::Item* last, ClientScorePartition::Compare less)
{
    auto count = last - first;
    if (count > 40)
    {
        auto step = (count + 1) >> 3;
        auto twice = step << 1;
        ClientScorePartition::Median_14091D190(first, first + step, first + twice, less);
        ClientScorePartition::Median_14091D190(mid - step, mid, mid + step, less);
        auto pivot = last - step;
        auto tail = last - twice;
        ClientScorePartition::Median_14091D190(tail, pivot, last, less);
        ClientScorePartition::Median_14091D190(first + step, mid, pivot, less);
    }
    else
        ClientScorePartition::Median_14091D190(first, mid, last, less);
}
}

namespace ClientScorePartition
{
auto g_KeepSort = &std::_Sort_unchecked<Item*, Compare>;
}

// @decomp va=0x14091cc70 symbol=??$_Partition_by_median_guess_unchecked@PEAUItem@ClientScorePartition@@UCompare@2@@std@@YA?AU?$pair@PEAUItem@ClientScorePartition@@PEAU12@@0@PEAUItem@ClientScorePartition@@0UCompare@3@@Z status=cleaned name=ClientScorePartition::Partition subsys=client_entities
