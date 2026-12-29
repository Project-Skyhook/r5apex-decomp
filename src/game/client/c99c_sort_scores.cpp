// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <algorithm>
#include <intrin.h>

namespace ClientScores
{
using Item = u16;
struct Scores
{
    byte pad[0x12df0];
    u16 scores[65536];
};
extern "C" Scores g_Scores_164C7C9C0;

struct Compare
{
    bool operator()(Item a, Item b) const { return g_Scores_164C7C9C0.scores[a] < g_Scores_164C7C9C0.scores[b]; }
};

static __declspec(noinline) void Median(Item* first, Item* mid, Item* last, Compare less)
{
    extern u64 g_MedianScratch[8];
    __stosq(g_MedianScratch, (u64)first + (u64)mid + (u64)last, 4);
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
template<> __forceinline void _Guess_median_unchecked(ClientScores::Item* first, ClientScores::Item* mid,
                                                    ClientScores::Item* last, ClientScores::Compare less)
{
    auto count = last - first;
    if (count > 40)
    {
        auto step = (count + 1) >> 3;
        auto twice = step << 1;
        ClientScores::Median(first, first + step, first + twice, less);
        ClientScores::Median(mid - step, mid, mid + step, less);
        auto pivot = last - step;
        auto tail = last - twice;
        ClientScores::Median(tail, pivot, last, less);
        ClientScores::Median(first + step, mid, pivot, less);
    }
    else
        ClientScores::Median(first, mid, last, less);
}
}

namespace ClientScores
{
auto g_KeepSort = &std::_Sort_unchecked<Item*, Compare>;
}

// @decomp va=0x14091c9d0 symbol=??$_Partition_by_median_guess_unchecked@PEAGUCompare@ClientScores@@@std@@YA?AU?$pair@PEAGPEAG@0@PEAG0UCompare@ClientScores@@@Z status=cleaned name=Partition_by_median_guess_unchecked subsys=client_entities
