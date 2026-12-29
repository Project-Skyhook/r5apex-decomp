// @decomp-flags /fp:precise
// Copies model scale, model index, cycle, effects, and sequence state between animating entities.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
    byte pad14[0x78 - 0x14];
    byte* entities;
};
struct Studio { void* data; void* header; };
struct Models
{
    struct Methods
    {
        void* reserved;
        void* (*Find)(Models*, int);
    }* methods;
};
struct Entity
{
    byte pad[0x58];
    short index;
    byte reserved5a[0x68 - 0x5a];
    u64 model;
    byte reserved70[0x10];
    int value;
    byte reserved84[0xc8 - 0x84];
    unsigned flags;
    byte reservedcc[0xde - 0xcc];
    short modelIndex;
    byte reservede0[0xb2c - 0xe0];
    int state;
    u16 style;
    u16 padb32;
    int skin;
    int body;
    byte padb3c[8];
    float scale;
    byte padb48[0xfd8 - 0xb48];
    Studio* studio;
    int sequence;
    float cycle;
    byte padfe8[0xff4 - 0xfe8];
    float rate;
    byte padff8[0x1250 - 0xff8];
    float endTime;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Models* g_Models_14D4EC360;
extern "C" void SetModelIndex_140B61940(Entity*, int);
extern "C" void Notify_140B5DFD0(Entity*, int);
extern "C" void QueueAnimating_140CCCCA0(Entity*);
extern "C" void SetEffects_140B59CD0(Entity*, unsigned);
extern "C" void ResetSequence_140B4E7C0(Entity*, int);
extern "C" void LockStudio_140B4F170(Entity*);
extern "C" void CopyState_140CC8D40(Entity*, const Entity*);
extern "C" void UpdateAnimation_140B4E700(Entity*);
extern "C" float Entity_SampleCurveParam_140CC5940(Entity*, Studio*, int);

static FORCEINLINE void MarkChanged(Entity* self)
{
    short index = self->index;
    if (index != -1)
        _InterlockedOr16(reinterpret_cast<volatile short*>(g_Globals_14D4EC368->entities + 0x40) + index, 0x200);
}

static FORCEINLINE void ClearEffect(Entity* self, unsigned bit)
{
    unsigned flags = self->flags;
    unsigned mask = 1u << bit;
    if ((_mm_cvtsi128_si32(_mm_cvtsi32_si128(flags >> bit)) & 1) && (flags & mask))
    {
        unsigned updated = flags & ~mask;
        if (flags != updated)
        {
            MarkChanged(self);
            self->flags = updated;
        }
    }
}
}

// @decomp va=0x140bdcd70 symbol=CopyAnimation_140BDCD70 status=cleaned name=CopyAnimation subsys=particles
extern "C" DECOMP_NOINLINE void CopyAnimation_140BDCD70(Entity* self, const Entity* source)
{
    float scale = source->scale;
    if (self->scale != scale)
    {
        MarkChanged(self);
        self->scale = scale;
    }
    self->model = source->model;
    SetModelIndex_140B61940(self, source->modelIndex);
    if (self->cycle != source->cycle)
    {
        self->cycle = source->cycle;
        Notify_140B5DFD0(self, 8);
        QueueAnimating_140CCCCA0(self);
    }
    SetEffects_140B59CD0(self, source->flags | 8);
    ResetSequence_140B4E7C0(self, source->sequence);
    self->value = source->value;
    self->skin = source->skin;
    self->state = source->state;
    self->style = source->style;
    self->body = source->body;
    LockStudio_140B4F170(self);
    ClearEffect(self, 3);
    ClearEffect(self, 4);
    CopyState_140CC8D40(self, source);
    float rate = source->rate;
    if (self->rate != rate)
    {
        MarkChanged(self);
        self->rate = rate;
    }
    QueueAnimating_140CCCCA0(self);
    UpdateAnimation_140B4E700(self);
    float cycle = self->cycle;
    int sequence = self->sequence;
    if (!self->studio && g_Models_14D4EC360->methods->Find(g_Models_14D4EC360, self->modelIndex))
        LockStudio_140B4F170(self);
    Studio* studio = self->studio;
    if (!studio || !studio->header)
        studio = nullptr;
    float duration = Entity_SampleCurveParam_140CC5940(self, studio, sequence);
    self->endTime = float((1.0 - cycle) * duration / self->rate + g_Globals_14D4EC368->time);
}
