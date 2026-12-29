// Server AI counter decay loop halving tracked entry counters.
#include "tier0/platform.h"

struct AICounters
{
    byte pad[24];
    int counts[3];
};

// @decomp va=0x140f32370 symbol=DecayCounters_140F32370 status=cleaned name=DecayCounters subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void DecayCounters_140F32370(AICounters*** entries)
{
    if (!*entries)
        return;
    for (int i = 0; i < 50; ++i)
    {
        (*entries)[i]->counts[0] *= 0.5;
        (*entries)[i]->counts[1] *= 0.5;
        (*entries)[i]->counts[2] *= 0.5;
    }
}
