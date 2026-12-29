// @decomp-ltcg
#include "tier0/platform.h"

namespace GoliathSchedSel
{
struct __multiple_inheritance SelectorOwner;
using Callback = int (SelectorOwner::*)();

struct CbEntry
{
    Callback fn;
    u64 pad;
};
static_assert(sizeof(CbEntry) == 24, "CbEntry size");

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

extern "C" s32 g_scheduleType_141728114;
extern "C" const CbEntry* g_scheduleCallbacks_165C56290;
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
} // namespace GoliathSchedSel

using namespace GoliathSchedSel;

// @decomp va=0x140d70a70 symbol=CNPC_Goliath_RunScheduleSelector_140D70A70 status=cleaned name=CNPC_Goliath::vfunc_397 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CNPC_Goliath_RunScheduleSelector_140D70A70(NPC* self, const ScheduleSelector* selector)
{
    if (selector->type != g_scheduleType_141728114)
        return RunScheduleSelector_140EDD0B0(self, selector);
    const CbEntry cb = g_scheduleCallbacks_165C56290[selector->index];
    const s32 schedule = (reinterpret_cast<SelectorOwner*>(self)->*cb.fn)();
    if (schedule && !selector->silent)
        PushSelection(self, &selector->selection);
    return schedule;
}
