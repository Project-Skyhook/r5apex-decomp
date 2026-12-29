#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CEffectsList::vfunc_1, CEffectsList::vfunc_3, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct Effect
{
    struct Methods
    {
        void (*Destroy)(Effect*, unsigned);
        void (*Update)(Effect*, void*, float);
        void* reserved;
        bool (*Active)(Effect*);
        void (*Cleanup)(Effect*);
    }* methods;
};

struct EffectsList
{
    void* vtable;
    int count;
    Effect* effects[1024];
};
}

// @decomp va=0x1405d3120 symbol=AddEffect_1405D3120 status=cleaned name=CEffectsList::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void AddEffect_1405D3120(EffectsList* list, Effect* effect)
{
    if (effect && list->count < 1024)
    {
        list->effects[list->count] = effect;
        ++list->count;
    }
}


// @decomp va=0x1405d3210 symbol=ClearEffects_1405D3210 status=cleaned name=CEffectsList::vfunc_3 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearEffects_1405D3210(EffectsList* list)
{
    int i = list->count - 1;
    if (i < 0)
        return;

    uintptr_t entryAddress = reinterpret_cast<uintptr_t>(list->effects + i);
    for (; i >= 0; --i, entryAddress -= sizeof(Effect*))
    {
        auto* entry = reinterpret_cast<Effect**>(entryAddress);
        Effect* effect = *entry;
        if (effect && i < list->count && i >= 0)
        {
            const int tail = --list->count;
            if (tail > 0 && i != tail)
                *entry = list->effects[tail];

            effect->methods->Cleanup(effect);
            effect->methods->Destroy(effect, 1);
        }
    }
}

// @decomp va=0x1405d3140 symbol=UpdateEffects_1405D3140 status=cleaned name=CEffectsList::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateEffects_1405D3140(EffectsList* list, void* context, float delta)
{
    for (int i = list->count - 1; i >= 0; --i)
    {
        Effect* effect = list->effects[i];
        if (effect)
        {
            effect->methods->Update(effect, context, delta);
            if (!effect->methods->Active(effect) && i < list->count && i >= 0)
            {
                effect = list->effects[i];
                const int tail = --list->count;
                if (tail > 0 && i != tail)
                    list->effects[i] = list->effects[tail];

                effect->methods->Cleanup(effect);
                effect->methods->Destroy(effect, 1);
            }
        }
    }
}



