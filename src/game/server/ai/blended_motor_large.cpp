// Server CAI_BlendedMotor movement start handler.
// @decomp-flags /volatile:iso
#include "tier0/platform.h"

namespace AIMotorLayers
{
struct NPC
{
    void** methods;
    byte pad[0x50];
    short index;
    byte pad2[0x5b8 - 0x5a];
    float rate;
    byte pad3[0x11f0 - 0x5bc];
    int count;
    byte pad4[0x13b5 - 0x11f4];
    byte active[9];
};
struct Motor
{
    void** methods;
    NPC* npc;
    byte pad[0x9c - 0x10];
    float duration;
    byte pad2[0x144 - 0xa0];
    int first, second;
};
extern void SetWeight_140B43AD0(NPC*, int, float);
extern void Start_140D01D90(NPC*, void*);
extern void SetCycle_140BCF0E0(NPC*, int);
extern float Duration_140C40E80(void*);
static FORCEINLINE void ResetLayer(NPC* npc, int index)
{
    if (index >= 0 && index < npc->count && npc->active[index])
        SetWeight_140B43AD0(npc, index, 0);
}
}
using namespace AIMotorLayers;

// @decomp va=0x140ef0210 symbol=AI_StartMotor_140EF0210 status=cleaned name=CAI_BlendedMotor::StartMotor subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_StartMotor_140EF0210(Motor* self, void* sequence)
{
    if (self->first != -1)
        ResetLayer(static_cast<volatile Motor*>(self)->npc, self->first);
    if (self->second != -1)
        ResetLayer(static_cast<volatile Motor*>(self)->npc, self->second);
    Start_140D01D90(self->npc, sequence);
    using GetRate = float (*)(NPC*);
    self->npc->rate = reinterpret_cast<GetRate>(self->npc->methods[437])(self->npc);
    SetCycle_140BCF0E0(self->npc, 0);
    using SetActivity = void (*)(NPC*, int);
    reinterpret_cast<SetActivity>(self->npc->methods[422])(self->npc, 60);
    self->duration = Duration_140C40E80(sequence);
}
