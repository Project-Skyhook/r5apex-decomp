#include "tier0/platform.h"
#include <intrin.h>
#include <windows.h>

namespace
{
extern "C" unsigned g_QueueSize_167170C84;
extern "C" SRWLOCK g_QueueLock_14C199F00;
extern "C" bool g_QueueDirty_14C199F40;
extern "C" CONDITION_VARIABLE g_QueueChanged_14C199EC0;
}

// @decomp va=0x1403800a0 symbol=SetFileQueueSize_1403800A0 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetFileQueueSize_1403800A0(void*, unsigned count)
{
    unsigned previous = g_QueueSize_167170C84;
    unsigned minimum = 16;
    unsigned size = 16;
    count = count < minimum ? minimum : count;
    _ReadBarrier();
    if (count < size)
        size = count;
    if (previous != size)
    {
        g_QueueSize_167170C84 = size;
        AcquireSRWLockExclusive(&g_QueueLock_14C199F00);
        g_QueueDirty_14C199F40 = true;
        ReleaseSRWLockExclusive(&g_QueueLock_14C199F00);
        WakeConditionVariable(&g_QueueChanged_14C199EC0);
    }
}
