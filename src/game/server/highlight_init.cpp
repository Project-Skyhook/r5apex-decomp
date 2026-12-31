#include "game/server/animation_layer.h"

using ServerOverlay::Layer;

extern "C" void ResetHighlightMode_140B425A0(Layer*, int);
extern "C" void Notify_140B5DFD0(u8*, int);
extern "C" void SetHighlightParameterA_140B42670(Layer*, float);

// @decomp va=0x140b424b0 symbol=InitLayer_140B424B0 status=cleaned name=InitLayer subsys=particles
extern "C" DECOMP_NOINLINE void InitLayer_140B424B0(Layer* self, int index, u8* entity)
{
    self->active = 0;
    self->state = 0;
    self->layerIndex = index;
    self->value = 100.0f;
    self->flags = 0;
    self->index = -1;
    self->low = 0;
    self->high = 0;
    self->owner = entity;
    ResetHighlightMode_140B425A0(self, 0);
    reinterpret_cast<int*>(self->owner + 0x1408)[self->layerIndex] = 0;
    u8* owner = self->owner;
    if (!*reinterpret_cast<volatile bool*>(owner + 0xcfd))
        Notify_140B5DFD0(owner, 8);
    owner = self->owner;
    ptrdiff_t slot = self->layerIndex;
    NetworkScript::MarkNetworkChange(owner + 0x58);
    owner[0x13b5 + _mm_cvtsi128_si64(_mm_cvtsi64_si128(slot))] = 0;
    SetHighlightParameterA_140B42670(self, 0.0f);
    slot = self->layerIndex;
    _ReadBarrier();
    owner = self->owner;
    int& state = reinterpret_cast<int*>(owner + 0x14bc)[slot];
    if (state != 9)
    {
        NetworkScript::MarkNetworkChange(owner + 0x58);
        state = 9;
    }
}
