// @decomp-ltcg
// Source Engine materialsystem: RenderJobOrder::PartitionByMedianGuess implementation.
#include "tier0/platform.h"
#include <algorithm>

namespace RenderJobOrder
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

using namespace RenderJobOrder;
template std::pair<Item**, Item**> std::_Partition_by_median_guess_unchecked(Item**, Item**, Less);

// @decomp va=0x140442e60 symbol=??$_Partition_by_median_guess_unchecked@PEAPEAUItem@RenderJobOrder@@ULess@2@@std@@YA?AU?$pair@PEAPEAUItem@RenderJobOrder@@PEAPEAU12@@0@PEAPEAUItem@RenderJobOrder@@0ULess@3@@Z status=cleaned name=RenderJobOrder::PartitionByMedianGuess subsys=rendering
