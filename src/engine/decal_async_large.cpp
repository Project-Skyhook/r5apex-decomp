// Source Engine: Begins asynchronous decal shoot job submission in CVEfx.
#include "tier0/platform.h"
#include <intrin.h>

struct DecalJob
{
    void *context;
    void (*callback)();
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void *next;
    byte pad[16];
};

extern int g_DecalCount_16069BD38;
extern byte g_DecalQueue_14D40B3FF;
extern DecalJob g_Jobs_167EE3E00[];
extern u32 g_DecalHandle_14B383374;
extern "C" u32 AllocateJob_14045CDF0();
extern "C" void ProcessDecals_14027C530();
extern "C" void QueueJob_14045A9D0(byte, u32);
extern "C" void SignalQueue_14045A700(byte, int);

// @decomp va=0x14027e930 symbol=CVEfx_DecalShoot_AsyncBegin_14027E930 status=cleaned name=CVEfx::DecalShoot_AsyncBegin subsys=engine_core
extern "C" DECOMP_NOINLINE void CVEfx_DecalShoot_AsyncBegin_14027E930(void *)
{
    if (!g_DecalCount_16069BD38)
        return;

    byte queue = g_DecalQueue_14D40B3FF;
    u32 index = AllocateJob_14045CDF0();
    DecalJob &job = g_Jobs_167EE3E00[index];
    job.context = nullptr;
    job.callback = ProcessDecals_14027C530;
    job.queue = queue;
    job.flags = 0;
    job.reserved = 0;
    job.count = 1;
    job.start = 0;
    job.end = 0;
    job.next = nullptr;
    u32 generation = u32(job.state >> 32);
    _ReadWriteBarrier();
    QueueJob_14045A9D0(queue, index);
    SignalQueue_14045A700(queue, 1);
    g_DecalHandle_14B383374 = (generation & 0xfffff000) | index | 0x3000;
}
