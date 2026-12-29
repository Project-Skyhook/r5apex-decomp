// Server AI: dispatches a schedule selector callback and logs non-silent selections.
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct __multiple_inheritance SelectorOwner;
using Callback = int (SelectorOwner::*)();
struct ScheduleSelector
{
    uint64 selection;
    byte state[4];
    bool silent;
    byte pad[3];
    int index;
};
struct NPC
{
    byte base[0x6408];
    int lastSelection;
    unsigned selectedAt[3];
    uint64 selections[3];
};
struct FrameState
{
    byte base[0x10];
    unsigned tickBits;
};
}
extern const Callback* g_scheduleCallbacks;
extern FrameState* g_eventFrameState;

static FORCEINLINE void PushSelection(NPC* self, uint64 const* selection)
{
    const int index = (self->lastSelection + 1) % 3;
    const FrameState* frame = g_eventFrameState;
    self->lastSelection = index;
    self->selectedAt[index] = frame->tickBits;
    self->selections[index] = *selection;
}

// @decomp va=0x140edd0b0 symbol=RunScheduleSelector status=cleaned name=RunScheduleSelector subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int RunScheduleSelector(NPC* self, const ScheduleSelector* selector)
{
    const Callback callback = g_scheduleCallbacks[selector->index];
    const int schedule = (reinterpret_cast<SelectorOwner*>(self)->*callback)();
    if (schedule && !selector->silent)
        PushSelection(self, &selector->selection);
    return schedule;
}
