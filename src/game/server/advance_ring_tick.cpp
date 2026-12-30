// @decomp-ltcg
// @decomp-remove-flags /fp:precise
// @decomp-flags /fp:fast
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Globals
{
    byte pad[0x40];
    int tick;
};

struct Notify
{
    struct Methods
    {
        void (*Changed)(Notify*, int*);
    }* methods;
};

struct RingTick
{
    byte pad[0x6888];
    Notify notify;
    byte reserved[0x40];
    int current;
    int previous;
    int lastTick;
};

extern "C" Globals* gpGlobals_14D4EC368;
}

// @decomp va=0x140dc5410 size=113 symbol=AdvanceRingTick_140DC5410 status=cleaned name=AdvanceRingTick subsys=server_and_world
extern "C" DECOMP_NOINLINE void AdvanceRingTick_140DC5410(RingTick* input)
{
    auto* self = reinterpret_cast<RingTick*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(input))));
    if (self->lastTick >= gpGlobals_14D4EC368->tick)
        return;

    const int next = (self->previous + 1) & 15;
    if (self->current != next)
    {
        self->notify.methods->Changed(&self->notify, &self->current);
        self->current = next;
    }
    self->lastTick = gpGlobals_14D4EC368->tick;
}
