// AI and nav: selects the ReactCloak schedule when an NPC has a pending cloak event.
// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Target
{
    struct Methods
    {
        void* slots[0x6d0 / 8];
        bool (*IsReady)(Target*, bool);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        Target* (*GetTarget)(NPC*);
    }* methods;
    byte base[0x5a3c - 8];
    uint32 pendingEvents;
    byte state[0x5f18 - 0x5a40];
    int eventTick;
};
struct FrameState
{
    byte base[0x10];
    int tick;
};
}
extern FrameState* g_eventFrameState;

// @decomp va=0x140edc3b0 symbol=SelectSchedule_ReactCloak_140EDC3B0 status=cleaned name=SelectSchedule_ReactCloak subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_ReactCloak_140EDC3B0(NPC* self)
{
    const uint32 events = self->pendingEvents;
    if (static_cast<byte>(events >> 3) & 1)
    {
        const FrameState* frame = g_eventFrameState;
        self->pendingEvents = events & ~8u;
        const int tick = frame->tick;
        _ReadWriteBarrier();
        const NPC::Methods* methods = self->methods;
        self->eventTick = tick;
        Target* target = methods->GetTarget(self);
        if (target && target->methods->IsReady(target, true))
            return 93;
        return 92;
    }
    return 0;
}
