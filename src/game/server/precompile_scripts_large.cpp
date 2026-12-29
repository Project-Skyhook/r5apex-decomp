// Server CServerGameDLL script precompilation handler.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Job
{
    void* context;
    void (*callback)(void*);
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void* next;
    byte pad[16];
};

struct Queue
{
    void (*job)();
    void* context;
    void* callback;
    u64 size;
    const char* name;
    u32 priority;
    u32 flags;
    u32 reserved;
    byte active;
    byte pad[11];
    u64 limit;
    byte unused[56];
};

struct Setting
{
    byte pad[0x6c];
    int enabled;
};

extern "C" void InitScripts_140E496C0();
extern "C" byte PrecompileScripts_140C45770();
extern "C" void PrecompileScriptsJob_140E51610();
extern "C" Setting* g_Async_1427B26F8;
extern "C" byte g_Success_14D4ECEE9;
extern "C" byte g_Queue_14D4ECEEA;
extern "C" u32 g_Job_14D4ECEEC;
extern "C" s64 g_Active_167EDD950;
extern "C" char g_Next_167EDD971;
extern "C" s64 g_Disabled_167F4C820;
extern "C" Queue g_Queues_167EE1E00[];
extern "C" Job g_Jobs_167EE3E00[];
extern "C" u32 AllocateJob_14045CDF0();
extern "C" void QueueJob_14045A9D0(byte, u32);
extern "C" void SignalQueue_14045A700(byte, int);
}

// @decomp va=0x140d55f40 symbol=Server_PrecompileScripts status=cleaned name=CServerGameDLL::PrecompileScripts subsys=server_and_world
extern "C" unsigned Server_PrecompileScripts()
{
    InitScripts_140E496C0();
    unsigned result;
    if (g_Async_1427B26F8->enabled)
    {
        if (!g_Queue_14D4ECEEA)
        {
            unsigned id = byte(_InterlockedExchangeAdd8(&g_Next_167EDD971, 1));
            _InterlockedOr64(&g_Active_167EDD950, 1ULL << id);
            g_Queue_14D4ECEEA = id;
            Queue& queue = g_Queues_167EE1E00[id];
            queue.job = PrecompileScriptsJob_140E51610;
            queue.context = nullptr;
            queue.callback = nullptr;
            queue.name = "PrecompileScriptsJob";
            queue.priority = 5;
            queue.flags = 0;
            queue.reserved = 0;
            queue.active = 0;
            queue.size = 0x20000;
            queue.limit = 0x400000;
            _InterlockedAnd64(&g_Disabled_167F4C820, ~(1ULL << g_Queue_14D4ECEEA));
        }

        byte queue = g_Queue_14D4ECEEA;
        unsigned index = AllocateJob_14045CDF0();
        Job& job = g_Jobs_167EE3E00[index];
        job.context = nullptr;
        job.callback = nullptr;
        job.queue = queue;
        job.flags = 0;
        job.reserved = 0;
        job.count = 1;
        job.start = 0;
        job.end = 0;
        job.next = nullptr;
        unsigned serial = unsigned(job.state >> 32);
        _ReadWriteBarrier();
        QueueJob_14045A9D0(queue, index);
        SignalQueue_14045A700(queue, 1);
        g_Job_14D4ECEEC = (serial & 0xfffff000) | index | 0x3000;
        result = g_Job_14D4ECEEC;
    }
    else
    {
        g_Success_14D4ECEE9 = PrecompileScripts_140C45770();
        result = 0;
    }
    return result;
}
