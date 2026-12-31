// @decomp va=0x14045aaf0 symbol=JTGuts_AddJob_Internal status=cleaned subsys=engine_core
#include "tier0/job_slot.h"
#include <intrin.h>

namespace
{
using EngineJobs::Job;
using EngineJobs::g_Jobs_167EE3E00;
extern "C" void QueueJob_14045A9D0(u8 queueType, u32 jobIdx);
extern "C" void JT_WakeWorkers_14045A700(u8 queueType, u64 count);
} // namespace

extern "C" DECOMP_NOINLINE u32 JTGuts_AddJob_Internal(u8 queueType, u32 parentJob, void* argument, void* context, u32 jobIdx, Job* slot)
{
    if (parentJob != 0)
        _InterlockedExchangeAdd(&g_Jobs_167EE3E00[parentJob & 0xfff].count, 1);
    slot->context = context;
    slot->argument = argument;
    slot->queue = queueType;
    slot->flags = 0;
    slot->reserved = 0;
    slot->count = 1;
    slot->parent = parentJob;
    slot->end = 0;
    slot->next = nullptr;
    const u32 gen = static_cast<u32>(slot->state >> 32);
    _ReadBarrier();
    QueueJob_14045A9D0(queueType, jobIdx);
    JT_WakeWorkers_14045A700(queueType, 1);
    return (gen & 0xfffff000u) | jobIdx | 0x3000u;
}
