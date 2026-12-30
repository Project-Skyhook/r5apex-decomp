#include "server_animation_event.h"

namespace
{
struct EventTableEntry
{
    s32 id;
    u32 pad04;
    u32 pad08;
};
static_assert(sizeof(EventTableEntry) == 12, "EventTableEntry");

extern "C" u8 g_eventDict_1657895A0[];
extern "C" s32 EntityDictionary_FindValue_140C95E10(void* dict, const char* name);
extern "C" EventTableEntry* g_eventTable_165789410;
}

// @decomp va=0x140b4c860 symbol=Ent_GetAnimEventCycleFrac_140B4C860 status=cleaned name=GetAnimEventCycleFrac subsys=animation
extern "C" DECOMP_NOINLINE f32 Ent_GetAnimEventCycleFrac_140B4C860(AnimationEntity* self, const char* seqName, const char* eventName)
{
    s32 seq = CBaseAnimating_LookupSeqChecked(self, seqName);
    if (seq <= 0)
    {
        DevWarning_8ddb70(
            "GetAnimEventCycleFrac: Sequence %s not valid for %s (model: %s)\n",
            seqName, Ent_DebugName_140B61E30(self), self->modelName ? self->modelName : "");
        return -1.0f;
    }
    s32 evIdx = EntityDictionary_FindValue_140C95E10(g_eventDict_1657895A0, eventName);
    if (evIdx < 0)
        return -1.0f;
    EventTableEntry* entry = &g_eventTable_165789410[evIdx];
    if (!entry)
        return -1.0f;
    s32 wantId = entry->id;
    if (wantId < 0)
        return -1.0f;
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
            if (curId == wantId)
                return ev.cycle;
        }
    } while (idx);
    return -1.0f;
}
