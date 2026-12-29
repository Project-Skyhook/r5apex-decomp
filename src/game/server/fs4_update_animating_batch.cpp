// Server animating batch update and parallel job dispatch.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace AnimatingBatch
{
struct Animating
{
    u8 pad[0xb10];
    bool inQueue;
    bool queued;
    u8 pad1[0x1e2];
    bool cf4;
    u8 pad2;
    bool cf6;
    u8 pad3[0x2fd];
    float ff4;
};

struct ConVarInt
{
    u8 pad[0x6c];
    volatile int value;
};

struct Globals
{
    u8 pad[0x10];
    float curtime;
};

struct Job
{
    void* context;
    void (*callback)();
    u8 queue;
    u8 flags;
    u16 reserved;
    u32 count;
    u32 start;
    u32 end;
    u64 state;
    void* next;
    u64 parent;
    u64 refCount;
};

extern "C"
{
    extern Animating** g_QueuePtr_1423A2F20;
    extern u32 g_QueueCount_1423A2F38;
    extern bool g_bUpdating_168590DFF;
    extern int g_nBatchTotal_16951B2A4;
    extern volatile int g_nDeferredCount_16951B2A0;
    extern int g_DeferredList_16951B2C0[];
    extern ConVarInt* g_pThreads_1423A1048;
    extern Globals* g_pGlobals_14D4EC368;
    extern u8 g_QueueId_14D40B3FC;
    extern Job g_Jobs_167EE3E00[];
    extern bool g_bFinished_141721BAA;

    void RunItem_140CCB820(int index);
    void JobEntry_140CCB940();
    u32 AllocateJob_14045CDF0();
    void QueueJob_14045A9D0(u8 queue, u32 index);
    void SignalQueue_14045A700(u8 queue, s64 count);
    void WaitForJob_14045BF20(u32 handle, int flags, s64 timeout);
    void AnimBlend_140C2F830(u8* anim, float curtime, u32 seq);
}

static DECOMP_NOINLINE void ProcessSingle_140CCCE10(Animating* ent)
{
    if (!ent->inQueue)
        return;
    int count = g_QueueCount_1423A2F38;
    int idx = 0;
    Animating** list = g_QueuePtr_1423A2F20;
    while (idx < count)
    {
        if (list[idx] == ent)
            goto rm;
        ++idx;
    }
    idx = -1;
rm:
    if (count > 0)
    {
        if (idx != count - 1)
            list[idx] = list[count - 1];
        --g_QueueCount_1423A2F38;
    }
    ent->inQueue = false;
    ent->queued = false;
}
}
using namespace AnimatingBatch;

// @decomp va=0x140ccbaa0 symbol=UpdateAnimatingBatch_140CCBAA0 status=cleaned name=UpdateAnimatingBatch subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateAnimatingBatch_140CCBAA0()
{
    int count = g_QueueCount_1423A2F38;
    for (int i = count - 1; i >= 0; --i)
    {
        Animating* ent = g_QueuePtr_1423A2F20[i];
        if (ent->ff4 != 0.0f && (!ent->cf4 || ent->cf6))
        {
            ent->queued = false;
        }
        else if (!ent->queued)
        {
            ent->queued = true;
        }
        else
        {
            ProcessSingle_140CCCE10(ent);
        }
    }

    g_bUpdating_168590DFF = true;
    int total = g_QueueCount_1423A2F38;
    g_nBatchTotal_16951B2A4 = total;
    g_nDeferredCount_16951B2A0 = 0;
    int numThreads = g_pThreads_1423A1048->value;
    if (numThreads > 0)
    {
        u8 queue = g_QueueId_14D40B3FC;
        s64 batches = (total + numThreads - 1) / numThreads;
        u32 handle;
        if (batches == 0)
        {
            handle = 0x3000;
        }
        else
        {
            u32 index = AllocateJob_14045CDF0();
            Job& job = g_Jobs_167EE3E00[index];
            job.refCount = 1;
            job.context = nullptr;
            handle = (u32(job.state >> 32) & 0xfffff000) | index | 0x3000;
            job.queue = queue;
            job.flags = 1;
            job.parent = ((u64(handle & 0xffffc000u) << 16) | batches) << 24;
            job.callback = JobEntry_140CCB940;
            job.reserved = 0;
            job.count = 1;
            job.start = 0;
            job.end = 0;
            job.next = nullptr;
            _ReadWriteBarrier();
            QueueJob_14045A9D0(queue, index);
            SignalQueue_14045A700(queue, batches);
        }
        WaitForJob_14045BF20(handle, 0, -1);
    }
    else
    {
        for (int i = 0; i < total; ++i)
            RunItem_140CCB820(i);
    }

    for (int i = 0; i < g_nDeferredCount_16951B2A0; ++i)
    {
        u8* ent = reinterpret_cast<u8*>(g_QueuePtr_1423A2F20[g_DeferredList_16951B2C0[i]]);
        AnimBlend_140C2F830(ent + 0xb60, g_pGlobals_14D4EC368->curtime, *reinterpret_cast<u32*>(ent + 0xda4));
    }

    g_bFinished_141721BAA = true;
}
