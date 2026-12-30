// @decomp-ltcg
#include "tier1/stricmp.h"
#include "animation_event_cycle.h"

namespace
{
struct StudioEntity
{
    struct RenderableMethods
    {
        void* slots[11];
        void* (*GetModel)(void*);
    };
    byte base[0x10];
    RenderableMethods* renderable;
    byte pad[0x10e0 - 0x18];
    void* studioHdr;
};

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

extern "C" void Anim_LockStudioHdr_1407CA870(StudioEntity*);
}

// @decomp va=0x1407c8690 symbol=Ent_GetScriptedAnimEventCycleFrac_1407C8690 status=cleaned name=GetScriptedAnimEventCycleFrac subsys=animation
extern "C" DECOMP_NOINLINE f32 Ent_GetScriptedAnimEventCycleFrac_1407C8690(StudioEntity* self, const char* seqName, const char* eventName)
{
    s32 seq = BaseAnimating_LookupActivityByName(self, seqName);
    if (seq <= 0)
    {
        DevWarning_8ddb70(
            "GetScriptedAnimEventCycleFrac: Sequence %s not valid for %s (model: %s)\n",
            seqName, Ent_DebugName_1407DC230(self), C_BaseEntity_GetEntityOrModelName(self));
        return -1.0f;
    }
    if (!self->studioHdr && self->renderable->GetModel(&self->renderable))
        Anim_LockStudioHdr_1407CA870(self);
    void* seqPtr = self->studioHdr;
    if (!seqPtr)
        return -1.0f;
    AnimationEvent ev;
    s32 idx = 0;
    do
    {
        idx = GetAnimationEvent_1407BF7A0(seqPtr, seq, &ev, 0.0f, 1.0f, idx);
        if (idx)
        {
            s32 curId = (ev.flags & 0x400u) ? static_cast<u16>(ev.eventId) : ev.eventId;
            if (curId == 0x78 && !Compare_140466D30(eventName, ev.name))
                return ev.cycle;
        }
    } while (idx);
    return -1.0f;
}
