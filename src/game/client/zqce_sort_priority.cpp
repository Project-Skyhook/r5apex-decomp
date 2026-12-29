// Client entities: std:: algorithm median-guess partition instantiation for client priorities.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>

namespace ClientPriorities
{

struct SortItem
{
    u8    pad0[0xa00];
    s32   priority;
    u8    pad1[8];
    float dist;
};

struct LessSortItem
{
    bool operator()(const SortItem* a, const SortItem* b) const
    {
        if (a->priority != b->priority)
            return a->priority > b->priority;
        return a->dist < b->dist;
    }
};

using Item = SortItem*;
using Compare = LessSortItem;

static __declspec(noinline) void Median(Item* first, Item* mid, Item* last, Compare less)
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
template<> __forceinline void _Guess_median_unchecked(ClientPriorities::Item* first, ClientPriorities::Item* mid,
                                                    ClientPriorities::Item* last, ClientPriorities::Compare less)
{
    auto count = last - first;
    if (count > 40)
    {
        auto step = (count + 1) >> 3;
        auto twice = step << 1;
        ClientPriorities::Median(first, first + step, first + twice, less);
        ClientPriorities::Median(mid - step, mid, mid + step, less);
        auto pivot = last - step;
        auto tail = last - twice;
        ClientPriorities::Median(tail, pivot, last, less);
        ClientPriorities::Median(first + step, mid, pivot, less);
    }
    else
        ClientPriorities::Median(first, mid, last, less);
}
}

namespace ClientPriorities
{
auto g_KeepSort = &std::_Sort_unchecked<Item*, Compare>;
}

// @decomp va=0x140710ff0 symbol=??$_Partition_by_median_guess_unchecked@PEAPEAUSortItem@ClientPriorities@@ULessSortItem@2@@std@@YA?AU?$pair@PEAPEAUSortItem@ClientPriorities@@PEAPEAU12@@0@PEAPEAUSortItem@ClientPriorities@@0ULessSortItem@3@@Z status=cleaned name=Partition_by_median_guess_unchecked subsys=client_entities
