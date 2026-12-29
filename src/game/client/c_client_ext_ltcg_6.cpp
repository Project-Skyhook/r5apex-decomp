// @decomp-ltcg
#include <algorithm>

// ---------------------------------------------------------------------------
// Source Engine client entities: std::_Partition_by_median_guess_unchecked<ClientOrder::Key,Less>.
// ---------------------------------------------------------------------------

namespace ClientOrder
{
struct Key { int index, priority; };
struct Less
{
    bool operator()(const Key& a, const Key& b) const
    {
        if (a.priority != b.priority)
            return a.priority < b.priority;
        return a.index < b.index;
    }
};
}

namespace ClientOrder
{
static __declspec(noinline) void Median(Key* first, Key* mid, Key* last, Less less)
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
template<> __forceinline void _Guess_median_unchecked(ClientOrder::Key* first, ClientOrder::Key* mid,
                                                    ClientOrder::Key* last, ClientOrder::Less less)
{
    auto count = last - first;
    if (count > 40)
    {
        auto step = (count + 1) >> 3;
        auto twice = step << 1;
        ClientOrder::Median(first, first + step, first + twice, less);
        ClientOrder::Median(mid - step, mid, mid + step, less);
        ClientOrder::Median(last - twice, last - step, last, less);
        ClientOrder::Median(first + step, mid, last - step, less);
    }
    else
        ClientOrder::Median(first, mid, last, less);
}
}

// @decomp va=0x14084b850 symbol=??$_Partition_by_median_guess_unchecked@PEAUKey@ClientOrder@@ULess@2@@std@@YA?AU?$pair@PEAUKey@ClientOrder@@PEAU12@@0@PEAUKey@ClientOrder@@0ULess@3@@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<ClientOrder::Key,Less> subsys=client_entities
template std::pair<ClientOrder::Key*, ClientOrder::Key*> std::_Partition_by_median_guess_unchecked(ClientOrder::Key*, ClientOrder::Key*, ClientOrder::Less);
