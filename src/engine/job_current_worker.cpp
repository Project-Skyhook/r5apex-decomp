// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

#include <intrin.h>

extern "C" __declspec(thread) u32 g_JobThreadIndex;

// @decomp va=0x14045c070 size=34 symbol=IsCurrentWorker status=cleaned
extern "C" DECOMP_NOINLINE bool IsCurrentWorker(const u32* entry)
{
    unsigned workerInput = g_JobThreadIndex;
    unsigned workerBits;
    _addcarry_u32(0, static_cast<unsigned>(workerInput), 0, &workerBits);
    unsigned worker = static_cast<unsigned>(workerBits);
    return (*entry & 0x3f) == worker;
}
