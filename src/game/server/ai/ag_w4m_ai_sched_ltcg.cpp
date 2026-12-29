// @decomp-ltcg
// Server AI schedule selector dispatch wrapper.
#include "tier0/platform.h"

namespace AgW4mAiSchedLtcg
{
struct __multiple_inheritance SelectorOwner;
using Callback = int (SelectorOwner::*)();

struct ScheduleSelector
{
    u64 selection;
    s32 type;
    bool silent;
    u8 pad[3];
    s32 index;
};

struct NPC
{
    u8 base[0x6408];
    s32 lastSelection;
    u32 selectedAt[3];
    u64 selections[3];
};

struct FrameState
{
    u8 base[0x10];
    u32 tickBits;
};
} // namespace AgW4mAiSchedLtcg

using namespace AgW4mAiSchedLtcg;

extern "C" s32 g_scheduleType_14172B818;
extern "C" const Callback* g_scheduleCallbacks_165DB1718;
extern "C" FrameState* g_eventFrameState_14D4EC368;
extern "C" s32 RunScheduleSelector_140EDD0B0(NPC* self, const ScheduleSelector* selector);

static FORCEINLINE void PushSelection(NPC* self, const u64* selection)
{
    const s32 index = (self->lastSelection + 1) % 3;
    const FrameState* frame = g_eventFrameState_14D4EC368;
    self->lastSelection = index;
    self->selectedAt[index] = frame->tickBits;
    self->selections[index] = *selection;
}

// @decomp va=0x140ef2e60 symbol=RunScheduleSelector2_140EF2E60 status=cleaned name=shared_vfunc_ef2e60 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 RunScheduleSelector2_140EF2E60(NPC* self, const ScheduleSelector* selector)
{
    if (selector->type != g_scheduleType_14172B818)
        return RunScheduleSelector_140EDD0B0(self, selector);
    const Callback callback = g_scheduleCallbacks_165DB1718[selector->index];
    const s32 schedule = (reinterpret_cast<SelectorOwner*>(self)->*callback)();
    if (schedule && !selector->silent)
        PushSelection(self, &selector->selection);
    return schedule;
}
