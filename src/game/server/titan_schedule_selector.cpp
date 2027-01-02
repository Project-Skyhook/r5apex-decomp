// @decomp-ltcg
#include "tier0/index_bits.h"

namespace TitanSchedule
{
struct __multiple_inheritance NPC;
using Callback = int (NPC::*)();

struct ScheduleSelector
{
    u64 selection;
    s32 type;
    bool silent;
    u8 pad[3];
    s32 index;
};

struct NPCBase { u8 base[0x6408]; };
struct ScheduleHistory
{
    s32 lastSelection;
    u32 selectedAt[3];
    u64 selections[3];
};

struct NPC : NPCBase, ScheduleHistory {};
static_assert(sizeof(Callback) == 16, "selector callback");

struct FrameState
{
    u8 base[0x10];
    u32 tickBits;
};
} // namespace TitanSchedule

using namespace TitanSchedule;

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

extern "C" s32 g_titanScheduleType_14172C0EC;
extern "C" const Callback* g_titanScheduleCallbacks_165E58200;

// @decomp va=0x14102d820 symbol=TitanRunScheduleSelector_14102D820 status=cleaned name=CNPC_Titan::vfunc_397 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 TitanRunScheduleSelector_14102D820(NPC* self, const ScheduleSelector* selector)
{
    s32 schedule;
    if (selector->type != g_titanScheduleType_14172C0EC)
    {
        if (selector->type != g_scheduleType_14172B818)
        {
            schedule = RunScheduleSelector_140EDD0B0(self, selector);
            goto done;
        }
        const Callback callback = g_scheduleCallbacks_165DB1718[selector->index];
        schedule = (self->*callback)();
        if (schedule && !selector->silent)
            PushSelection(self, &selector->selection);
        goto done;
    }

    {
        const Callback callback = g_titanScheduleCallbacks_165E58200[selector->index];
        schedule = (self->*callback)();
        if (schedule && !selector->silent)
            PushSelection(self, &selector->selection);
    }
done:
    return IndexOps::ThroughSimd(schedule);
}
