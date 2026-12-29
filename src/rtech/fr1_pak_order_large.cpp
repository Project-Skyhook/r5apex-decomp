// @decomp-ltcg
// Source Engine rtech: std::_Sort_unchecked<PakOrder::Item*> implementation.
#include "tier0/platform.h"
#include <algorithm>

namespace PakOrder
{
struct Item
{
    byte pad[16];
    int key;
    u32 offset;
};
struct Context
{
    byte reserved[12];
    int base;
    byte state[0x85e];
    u16 count;
};
struct Less
{
    const Context* context;

    FORCEINLINE bool operator()(Item* a, Item* b) const
    {
        if (a->key != b->key)
        {
            int first = a->key - context->base;
            if (first < 0)
                first += context->count;
            int second = b->key - context->base;
            if (second < 0)
                second += context->count;
            return static_cast<u32>(first) < static_cast<u32>(second);
        }
        return a->offset < b->offset;
    }
};
}

using namespace PakOrder;
template void std::_Sort_unchecked(Item**, Item**, long long, Less);

// @decomp va=0x140442740 symbol=??$_Sort_unchecked@PEAPEAUItem@PakOrder@@ULess@2@@std@@YAXPEAPEAUItem@PakOrder@@0_JULess@2@@Z status=cleaned name=std::_Sort_unchecked<PakOrder::Item*> subsys=files_and_rpak

