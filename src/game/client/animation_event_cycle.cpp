#include "animation_event_cycle.h"

namespace
{
struct EventTableEntry
{
    s32 id;
    u32 pad04;
    u32 pad08;
};
static_assert(sizeof(EventTableEntry) == 12, "EventTableEntry");

extern "C" u8 g_eventDict_1647D8B50[];
extern "C" s32 EntityDictionary_FindValue_140C95E10(void* dict, const char* name);
extern "C" EventTableEntry* g_eventTable_1647BEEC0;
extern "C" void* CBaseAnimating_GetModelPtr(void* self);
}

// @decomp va=0x1407c8570 symbol=Ent_GetAnimEventCycleFrac_1407C8570 status=cleaned name=GetAnimEventCycleFrac subsys=animation
extern "C" DECOMP_NOINLINE f32 Ent_GetAnimEventCycleFrac_1407C8570(void* self, const char* seqName, const char* eventName)
{
    s32 seq = BaseAnimating_LookupActivityByName(self, seqName);
    if (seq <= 0)
    {
        DevWarning_8ddb70(
            "GetAnimEventCycleFrac: Sequence %s not valid for %s (model: %s)\n",
            seqName, Ent_DebugName_1407DC230(self), C_BaseEntity_GetEntityOrModelName(self));
        return -1.0f;
    }
    s32 evIdx = EntityDictionary_FindValue_140C95E10(g_eventDict_1647D8B50, eventName);
    if (evIdx < 0)
        return -1.0f;
    EventTableEntry* entry = &g_eventTable_1647BEEC0[evIdx];
    if (!entry)
        return -1.0f;
    s32 wantId = entry->id;
    if (wantId < 0)
        return -1.0f;
    void* seqPtr = CBaseAnimating_GetModelPtr(self);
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
            if (curId == wantId)
                return ev.cycle;
        }
    } while (idx);
    return -1.0f;
}
