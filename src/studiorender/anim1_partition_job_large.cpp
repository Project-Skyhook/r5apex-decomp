// @decomp-flags /GA
// @decomp-remove-flag /GT
// Spatial partition update job dispatcher
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Job
{
    void* context;
    void (*callback)();
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void* next;
    byte pad[16];
};
struct ConVar
{
    byte pad[0x6c];
    int value;
};
extern "C" ConVar* g_Async_142303718;
extern "C" byte g_Queue_14D40B3FC;
extern "C" Job g_Jobs_167EE3E00[];
extern "C" u32 AllocateJob_14045CDF0();
extern "C" void Process_1407EE150();
extern "C" void QueueJob_14045A9D0(byte, u32);
extern "C" void SignalQueue_14045A700(byte, int);
extern "C" void UpdatePartition_1407EE4E0(int, int);
extern "C" __declspec(thread) unsigned g_ThreadIndex_8;
extern "C" byte g_ReadDepth_142302A28[];
extern "C" void* g_Lock_142302A20;
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(void*);
}

// @decomp va=0x1407ee1a0 symbol=DispatchPartitionUpdate_1407EE1A0 status=cleaned name=DispatchPartitionUpdate subsys=animation
extern "C" DECOMP_NOINLINE void DispatchPartitionUpdate_1407EE1A0()
{
    if (g_Async_142303718->value)
    {
        byte queue = g_Queue_14D40B3FC;
        u32 index = AllocateJob_14045CDF0();
        Job& job = g_Jobs_167EE3E00[index];
        job.context = nullptr;
        job.callback = Process_1407EE150;
        job.queue = queue;
        job.flags = 0;
        job.reserved = 0;
        job.count = 1;
        job.start = 0;
        job.end = 0;
        job.next = nullptr;
        _ReadWriteBarrier();
        QueueJob_14045A9D0(queue, index);
        SignalQueue_14045A700(queue, 1);
    }
    else
    {
        UpdatePartition_1407EE4E0(0, 511);
        if ((g_ReadDepth_142302A28[g_ThreadIndex_8] -= 2) == 0)
            ReleaseSRWLockShared(&g_Lock_142302A20);
    }
}
