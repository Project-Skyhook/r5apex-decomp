#include "game/server/weapon_clip_network.h"

namespace
{
struct Highlight
{
    byte active;
    byte reserved[3];
    int state;
    int index;
    int reservedC;
    float intensity;
    int mode;
    int id;
    int flags;
    int color;
    u8* owner;
};

extern "C" void ResetHighlightMode_140B425A0(Highlight*, int);
extern "C" void Notify_140B5DFD0(u8*, int);
extern "C" void SetHighlightParameterA_140B42670(Highlight*, float);
}

// @decomp va=0x140b424b0 symbol=InitHighlight_140B424B0 status=cleaned name=InitHighlight subsys=particles
extern "C" DECOMP_NOINLINE void InitHighlight_140B424B0(Highlight* self, int index, u8* entity)
{
    self->active = 0;
    self->state = 0;
    self->index = index;
    self->intensity = 100.0f;
    self->mode = 0;
    self->id = -1;
    self->flags = 0;
    self->color = 0;
    self->owner = entity;
    ResetHighlightMode_140B425A0(self, 0);
    reinterpret_cast<int*>(self->owner + 0x1408)[self->index] = 0;
    u8* owner = self->owner;
    if (!*reinterpret_cast<volatile bool*>(owner + 0xcfd))
        Notify_140B5DFD0(owner, 8);
    owner = self->owner;
    ptrdiff_t slot = self->index;
    NetworkScript::MarkNetworkChange(owner + 0x58);
    owner[0x13b5 + _mm_cvtsi128_si64(_mm_cvtsi64_si128(slot))] = 0;
    SetHighlightParameterA_140B42670(self, 0.0f);
    slot = self->index;
    _ReadBarrier();
    owner = self->owner;
    int& state = reinterpret_cast<int*>(owner + 0x14bc)[slot];
    if (state != 9)
    {
        NetworkScript::MarkNetworkChange(owner + 0x58);
        state = 9;
    }
}
