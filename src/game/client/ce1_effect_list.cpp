#include "tier0/platform.h"

namespace
{
struct Effect;

struct EffectsList
{
    void* vtable;
    int count;
    Effect* effects[1024];
};
}

// @decomp va=0x1405d3120 symbol=AddEffect_1405D3120 status=matched name=CEffectsList::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void AddEffect_1405D3120(EffectsList* list, Effect* effect)
{
    if (effect && list->count < 1024)
    {
        list->effects[list->count] = effect;
        ++list->count;
    }
}
