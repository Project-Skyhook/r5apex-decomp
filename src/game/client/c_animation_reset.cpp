// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "game/shared/studio_sequence_group.h"

namespace
{
using StudioAnimation::Model;

static DECOMP_NOINLINE int GetSequenceGroup_140B41F40(Model* model, int index)
{
    return StudioAnimation::SequenceGroup(model, index);
}

struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};
struct Animating
{
    byte pad00[0x10];
    Renderable renderable;
    byte pad18[0xac];
    float cycle;
    byte padC8[0xd94];
    int parity;
    byte padE60[0xa0];
    bool finished;
    byte padF01[8];
    bool looping;
    byte padF0A[0xe];
    float startTime;
    float startCycle;
    float playbackRate;
    byte padF24[8];
    int sequence;
    byte padF30[0x1b0];
    Model* model;
};
struct Globals { byte pad[0x10]; float curTime; };
extern "C" Globals* g_pGlobals_14171F448;
extern "C" void LockStudioHdr_1407CA870(Animating*);
extern "C" void SetSequence_1407C9A70(Animating*, int);
extern "C" void Invalidate_1407D7E40(Animating*, int);
}

// @decomp va=0x1407c4d20 symbol=ResetSequence_1407C4D20 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void ResetSequence_1407C4D20(Animating* self, int next)
{
    if (next < 0)
        return;
    int current = self->sequence;
    if (!self->model && self->renderable.methods->GetModel(&self->renderable))
        LockStudioHdr_1407CA870(self);
    Model* model = self->model;
    int previousGroup = GetSequenceGroup_140B41F40(model, current);
    int group = GetSequenceGroup_140B41F40(model, next);
    SetSequence_1407C9A70(self, next);
    const bool changed = next != current;
    if (previousGroup != group || (changed && group <= 0) || (!changed && !self->looping))
    {
        if (self->cycle != 0.0f)
        {
            self->cycle = 0.0f;
            Invalidate_1407D7E40(self, 8);
        }
        self->parity = (self->parity + 1) & 15;
    }
    else if (next == current)
        return;
    self->finished = false;
    self->playbackRate = 1.0f;
    self->startTime = g_pGlobals_14171F448->curTime;
    self->startCycle = self->cycle;
}
