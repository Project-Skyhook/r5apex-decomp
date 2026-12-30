// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace
{
struct Sequence { byte pad[0x20]; Vector mins, maxs; };
struct Studio;
struct Renderable
{
    struct Methods
    {
        void* pad[11];
        void* (*GetModel)(Renderable*);
        void* gap[7];
        void (*GetBounds)(Renderable*, Vector&, Vector&);
    }* methods;
    byte pad[0xefc - 8];
    float scale;
    byte gap[0xf1c - 0xf00];
    int sequence;
    byte tail[0x10d0 - 0xf20];
    Studio* studio;
};
extern "C" void Anim_LockStudioHdr_1407CA870(byte*);
extern "C" bool SequencesAvailable_14033D9C0(Studio*);
extern "C" Sequence* GetSequence_1401D1F80(Studio*, int);
}

// @decomp va=0x1405f5a00 symbol=GetSequenceBounds_1405F5A00 status=cleaned name=GetSequenceBounds subsys=client_entities
extern "C" DECOMP_NOINLINE void GetSequenceBounds_1405F5A00(Renderable* self, Vector& mins, Vector& maxs)
{
    if (self->methods->GetModel(self))
    {
        if (!self->studio && self->methods->GetModel(self))
            Anim_LockStudioHdr_1407CA870(reinterpret_cast<byte*>(self) - 0x10);
        Studio* studio = self->studio;
        if (studio && SequencesAvailable_14033D9C0(studio) && self->sequence != -1)
        {
            Sequence* sequence = GetSequence_1401D1F80(studio, self->sequence);
            mins.x = sequence->mins.x;
            mins.y = sequence->mins.y;
            mins.z = sequence->mins.z;
            maxs.x = sequence->maxs.x;
            maxs.y = sequence->maxs.y;
            maxs.z = sequence->maxs.z;
            float scale = self->scale;
            mins.x *= scale;
            mins.y *= scale;
            mins.z *= scale;
            maxs.x *= scale;
            maxs.y *= scale;
            maxs.z *= scale;
            return;
        }
    }
    self->methods->GetBounds(self, mins, maxs);
}
