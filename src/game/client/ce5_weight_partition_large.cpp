// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include <algorithm>

// ---------------------------------------------------------------------------
// Source Engine client entities: std::_Partition_by_median_guess_unchecked<ClientWeightOrder::Key,Less>.
// ---------------------------------------------------------------------------

namespace ClientWeightOrder
{
struct Key { unsigned int flags, index, reserved[2]; };
struct Value { float xyz[3], weight; };
struct Less
{
    const Value* data;
    bool operator()(const Key& a, const Key& b) const
    {
        return data[a.index].weight < data[b.index].weight;
    }
};
}

namespace ClientWeightOrder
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
template<> __forceinline void _Guess_median_unchecked(ClientWeightOrder::Key* first, ClientWeightOrder::Key* mid,
                                                    ClientWeightOrder::Key* last, ClientWeightOrder::Less less)
{
    auto count = last - first;
    if (count > 40)
    {
        auto step = (count + 1) >> 3;
        auto twice = step << 1;
        ClientWeightOrder::Median(first, first + step, first + twice, less);
        ClientWeightOrder::Median(mid - step, mid, mid + step, less);
        ClientWeightOrder::Median(last - twice, last - step, last, less);
        ClientWeightOrder::Median(first + step, mid, last - step, less);
    }
    else
        ClientWeightOrder::Median(first, mid, last, less);
}
}

// @decomp va=0x1407b6110 symbol=??$_Partition_by_median_guess_unchecked@PEAUKey@ClientWeightOrder@@ULess@2@@std@@YA?AU?$pair@PEAUKey@ClientWeightOrder@@PEAU12@@0@PEAUKey@ClientWeightOrder@@0ULess@3@@Z status=cleaned name=std::_Partition_by_median_guess_unchecked<ClientWeightOrder::Key,Less> subsys=client_entities
template std::pair<ClientWeightOrder::Key*, ClientWeightOrder::Key*> std::_Partition_by_median_guess_unchecked(ClientWeightOrder::Key*, ClientWeightOrder::Key*, ClientWeightOrder::Less);
