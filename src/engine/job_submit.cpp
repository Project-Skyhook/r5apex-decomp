#include "tier0/index_bits.h"
#include <intrin.h>
#include "tier0/job_slot.h"

namespace
{
using EngineJobs::Job;
using EngineJobs::g_Jobs_167EE3E00;
extern "C" u32 JT_TryAllocateJob_14045CF70();
extern "C" void QueueJob_14045A9D0(u8 queueType, u32 jobIdx);
extern "C" void JT_WakeWorkers_14045A700(u8 queueType, u64 count);
}

// @decomp va=0x14045d1f0 symbol=JT_TrySubmitJob_14045D1F0 status=cleaned name=JT_TrySubmitJob subsys=engine_core
extern "C" DECOMP_NOINLINE u32 JT_TrySubmitJob_14045D1F0(u8 queueType, u32 parentJob, void* argument, void* context, u64 count, u8, u32 batchSize)
{
    if (!count)
        return 0x3000;
    const u32 idx = JT_TryAllocateJob_14045CF70();
    if (!idx)
        return 0;
    Job* slot = &g_Jobs_167EE3E00[idx];
    const u32 handle = (static_cast<u32>(slot->state >> 32) & 0xfffff000u) | idx | 0x3000u;
    slot->reserved3c = 0;
    slot->counter = (((static_cast<u64>(handle) & 0xffffc000ull) << 16) | count) << 24;
    slot->batchSize = batchSize;
    if (parentJob != 0)
        _InterlockedExchangeAdd(&g_Jobs_167EE3E00[IndexOps::ThroughSimd(parentJob & 0xfff)].count, 1);
    slot->context = context;
    slot->argument = argument;
    slot->queue = queueType;
    slot->flags = 1;
    slot->reserved = 0;
    slot->count = 1;
    slot->parent = parentJob;
    slot->end = 0;
    slot->next = nullptr;
    _ReadBarrier();
    QueueJob_14045A9D0(IndexOps::ThroughSimd(queueType), idx);
    JT_WakeWorkers_14045A700(queueType, count);
    return handle;
}
