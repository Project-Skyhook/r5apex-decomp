// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Animator;
struct Layer
{
    void* methods;
    Animator* owner;
    int index;
    int reserved;
};
struct Animator
{
    byte pad[0xa8];
    short model;
    byte pad2[0xee8 - 0xaa];
    bool suppress;
    byte pad3[0x1308 - 0xee9];
    Layer layers[9];
    byte pad4[0x1424 - 0x13e0];
    bool active[9];
    byte pad5[0x149c - 0x142d];
    int models[9], sequences[9];
    float weights[9];
    int order[9];
    float cycles[9], fadeIn[9], fadeOut[9], times[9];
};
extern "C" bool g_UpdatingLayers_14D413925;
extern "C" void Invalidate_1407D7E40(Animator*, int);
extern "C" void SetLayerFlag_1407C0F60(Animator*, int, bool);
extern "C" void SetWeight_1407BFCF0(Layer*, float);
extern "C" void SetRate_1407C1120(Animator*, int, float);

static FORCEINLINE void Changed(Animator* owner, int flags = 8)
{
    if (!owner->suppress)
        Invalidate_1407D7E40(owner, flags);
}
static FORCEINLINE void Reset(Layer& layer, Animator* owner)
{
    int slot = layer.index;
    if (owner->fadeIn[slot] != 0.0f)
    {
        owner->fadeIn[slot] = 0.0f;
        owner = layer.owner;
        if (!owner->suppress)
        {
            Invalidate_1407D7E40(owner, 8);
            owner = layer.owner;
        }
    }
    int outSlot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(layer.index));
    if (owner->fadeOut[outSlot] != 0.0f)
    {
        owner->fadeOut[outSlot] = 0.0f;
        owner = layer.owner;
        if (!owner->suppress)
        {
            Invalidate_1407D7E40(owner, 8);
            owner = layer.owner;
        }
    }
    int model = owner->model;
    if (owner->models[layer.index] != model || owner->sequences[layer.index] != 0)
    {
        owner->models[layer.index] = model;
        layer.owner->sequences[layer.index] = 0;
        owner = layer.owner;
        if (!owner->suppress)
        {
            Invalidate_1407D7E40(owner, 40);
            owner = layer.owner;
        }
    }
    owner->active[layer.index] = false;
    layer.owner->times[layer.index] = 0.0f;
    Changed(layer.owner);
    SetWeight_1407BFCF0(&layer, 0.0f);
    if (layer.owner->order[layer.index] != 9)
    {
        layer.owner->order[layer.index] = 9;
        Invalidate_1407D7E40(layer.owner, 16);
    }
}
}

// @decomp va=0x1407c0be0 symbol=ResetLayer_1407C0BE0 status=cleaned name=ResetLayer subsys=animation
extern "C" DECOMP_NOINLINE void ResetLayer_1407C0BE0(Animator* self, int i)
{
    bool saved = g_UpdatingLayers_14D413925;
    g_UpdatingLayers_14D413925 = true;
    if (self->active[i])
    {
        self->active[i] = false;
        Changed(self);
    }
    SetLayerFlag_1407C0F60(self, i, false);
    if (self->times[i] != 0.0f)
    {
        self->layers[i].owner->times[self->layers[i].index] = 0.0f;
        Changed(self->layers[i].owner);
    }
    Layer& layer = self->layers[i];
    if (layer.owner->weights[layer.index] != 0.0f)
        SetWeight_1407BFCF0(&layer, 0.0f);
    if (layer.owner->order[layer.index] != 9)
    {
        layer.owner->order[layer.index] = 9;
        Invalidate_1407D7E40(self->layers[i].owner, 16);
    }
    SetRate_1407C1120(self, i, 1.0f);
    if (layer.owner->cycles[layer.index] != 0.0f)
    {
        layer.owner->cycles[layer.index] = 0.0f;
        Changed(self->layers[i].owner);
    }
    if (layer.owner->fadeIn[layer.index] != 0.2f)
    {
        layer.owner->fadeIn[layer.index] = 0.2f;
        Changed(self->layers[i].owner);
    }
    Animator* owner = layer.owner;
    if (owner->fadeOut[layer.index] != 0.2f)
    {
        owner->fadeOut[layer.index] = 0.2f;
        owner = self->layers[i].owner;
        if (!owner->suppress)
        {
            Invalidate_1407D7E40(owner, 8);
            owner = layer.owner;
        }
    }
    Reset(layer, owner);
    g_UpdatingLayers_14D413925 = saved;
    Changed(self);
}
