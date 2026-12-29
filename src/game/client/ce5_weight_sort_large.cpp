// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include <algorithm>

// ---------------------------------------------------------------------------
// Source Engine client entities: std::_Sort_unchecked<ClientWeightSort::Key,Less>.
// ---------------------------------------------------------------------------

namespace ClientWeightSort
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

namespace ClientWeightSort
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
template<> __forceinline void _Guess_median_unchecked(ClientWeightSort::Key* first, ClientWeightSort::Key* mid,
                                                    ClientWeightSort::Key* last, ClientWeightSort::Less less)
{
    auto count = last - first;
    if (count > 40)
    {
        auto step = (count + 1) >> 3;
        auto twice = step << 1;
        ClientWeightSort::Median(first, first + step, first + twice, less);
        ClientWeightSort::Median(mid - step, mid, mid + step, less);
        ClientWeightSort::Median(last - twice, last - step, last, less);
        ClientWeightSort::Median(first + step, mid, last - step, less);
    }
    else
        ClientWeightSort::Median(first, mid, last, less);
}
}

// @decomp va=0x1407b3880 symbol=??$_Sort_unchecked@PEAUKey@ClientWeightSort@@ULess@2@@std@@YAXPEAUKey@ClientWeightSort@@0_JULess@2@@Z status=cleaned name=std::_Sort_unchecked<ClientWeightSort::Key,Less> subsys=client_entities
template void std::_Sort_unchecked(ClientWeightSort::Key*, ClientWeightSort::Key*, ptrdiff_t, ClientWeightSort::Less);
