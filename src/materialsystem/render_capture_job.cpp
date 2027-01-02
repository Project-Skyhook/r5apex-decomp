#include <string.h>
#include "tier0/job_slot.h"
#include <intrin.h>
using namespace EngineJobs;
extern "C" byte g_Queue_14D40B3FE;

extern "C" void RenderJobCallback_140404AF0(u64 row);
extern "C" void QueueJob_14045A9D0(byte type, u32 slot);
extern "C" void JT_WakeWorkers_14045A700(byte type, u64 workerCount);
extern "C" void WaitForJob_14045BF20(u32 handle, u64 flags, u64 mask);

// @decomp va=0x140404df0 symbol=CaptureMapped_140404DF0 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void CaptureMapped_140404DF0(u64 count)
{
    const byte type = g_Queue_14D40B3FE;
    u32 handle;
    if (!count)
        handle = 0x3000;
    else
    {
        const u32 index = JT_AllocateJob();
        Job& job = g_Jobs_167EE3E00[index];
        const u32 generation = static_cast<u32>(job.state >> 32) & 0xfffff000u;
        const u64 batch = 1;
        memcpy(reinterpret_cast<byte*>(&job) + offsetof(Job, batchSize), &batch, sizeof(batch));
        job.queue = type;
        handle = generation | index | 0x3000;
        job.flags = 1;
        const u64 counters = 1;
        memcpy(reinterpret_cast<byte*>(&job) + offsetof(Job, count), &counters, sizeof(counters));
        job.counter = (((u64(handle) & ~0x3fffull) << 16) | count) << 24;
        job.context = nullptr;
        job.callback = reinterpret_cast<Callback>(RenderJobCallback_140404AF0);
        job.reserved = 0;
        job.end = 0;
        job.next = nullptr;
        _ReadWriteBarrier();
        QueueJob_14045A9D0(type, index);
        JT_WakeWorkers_14045A700(type, count);
    }
    return WaitForJob_14045BF20(handle, 0, ~0ull);
}
