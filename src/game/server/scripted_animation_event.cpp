// @decomp-ltcg
#include "tier1/stricmp.h"
#include "server_animation_event.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
}

// @decomp va=0x140b4c980 symbol=Ent_GetScriptedAnimEventCycleFrac_140B4C980 status=cleaned name=GetScriptedAnimEventCycleFrac subsys=animation
extern "C" DECOMP_NOINLINE f32 Ent_GetScriptedAnimEventCycleFrac_140B4C980(AnimationEntity* self, const char* seqName, const char* eventName)
{
    s32 seq = CBaseAnimating_LookupSeqChecked(self, seqName);
    if (seq <= 0)
    {
        DevWarning_8ddb70(
            "GetScriptedAnimEventCycleFrac: Sequence %s not valid for %s (model: %s)\n",
            seqName, Ent_DebugName_140B61E30(self), self->modelName ? self->modelName : "");
        return -1.0f;
    }
    void* seqPtr = CBaseEntity_EnsureObjFD8_140B38A40(self);
    if (!seqPtr)
        return -1.0f;
    AnimationEvent ev;
    s32 idx = 0;
    do
    {
        idx = GetAnimationEvent_140B41750(seqPtr, seq, &ev, 0.0f, 1.0f, idx);
        if (idx)
        {
            s32 curId = (ev.flags & 0x400u) ? ev.high : ev.eventId;
            if (curId == 0x77 && !Compare_140466D30(eventName, ev.name))
                return ev.cycle;
        }
    } while (idx);
    return -1.0f;
}
