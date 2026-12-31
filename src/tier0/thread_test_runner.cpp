// Tier0 lock-free thread test runner: spawns split producer/consumer worker pools and reports results.
#include "tier0/index_bits.h"
#include "tier0/platform.h"
#include <intrin.h>
#include <malloc.h>
#include <string.h>

namespace ThreadTest7860
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};

struct Reporter
{
    void** vtbl;
};

using Worker = unsigned (*)(void*);

struct Task
{
    Worker run;
    void* context;
};

extern "C"
{
    extern Allocator* g_Allocator_14D40B538;
    Allocator* CreateAllocator_140462930();
    unsigned Worker_1404671C0(void*);
    unsigned Worker_1404672C0(void*);
    unsigned ThreadEntry_140462D70(void*);
    void Run_140467380();

    __declspec(dllimport) void* CreateThread(void*, size_t, Worker, void*, unsigned, unsigned*);
    __declspec(dllimport) void* GetCurrentThread();
    __declspec(dllimport) size_t SetThreadAffinityMask(void*, size_t);
    __declspec(dllimport) int CloseHandle(void*);

    extern int g_Count_14171C178;
    extern int g_Flags_14171C170;
    extern int g_Threads_14D40BAF8;
    extern int* g_Results_14D40BAF0;
    extern Reporter* g_Reporter_14D40BB00;
    extern bool g_Done_14D40BAD5;
    extern volatile long g_A_1641E4898;
    extern volatile long g_B_1641E489C;
    extern volatile long g_C_1641E447C;
    extern volatile long g_D_1641E49D0;
    extern volatile long g_E_1641E4934;
    extern volatile long g_F_1641E4890;
}

static FORCEINLINE long Set(volatile long& counter, long value)
{
    _InterlockedExchange(&counter, value);
    return counter;
}

static FORCEINLINE void* SpawnThread(Worker worker)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Task* task = static_cast<Task*>(g_Allocator_14D40B538->Alloc(sizeof(Task)));
    if (task)
    {
        task->run = worker;
        task->context = nullptr;
    }
    else
        task = nullptr;
    unsigned id;
    return CreateThread(nullptr, 0, ThreadEntry_140462D70, task, 0x10000, &id);
}
} // namespace ThreadTest7860

using namespace ThreadTest7860;

// @decomp va=0x140467860 symbol=RunThreadTest_140467860 status=cleaned name=sub_140467860 subsys=engine_core
extern "C" __declspec(dllexport) DECOMP_NOINLINE void RunThreadTest_140467860(bool useFlags)
{
    Set(g_A_1641E4898, 0);
    Set(g_B_1641E489C, 0);
    Set(g_C_1641E447C, 0);
    Set(g_D_1641E49D0, 0);
    g_Done_14D40BAD5 = false;
    Set(g_F_1641E4890, Set(g_E_1641E4934, 0));
    memset(g_Results_14D40BAF0, 0, sizeof(int) * g_Count_14171C178);

    int affinityIdx = 0;
    void** handles = static_cast<void**>(_alloca((sizeof(void*) * g_Threads_14D40BAF8 + 15) & ~15));
    int created = 0;

    for (int i = 0; i < g_Threads_14D40BAF8 / 2; ++i)
    {
        void* h = SpawnThread(Worker_1404671C0);
        handles[created++] = h;
        if (useFlags)
        {
            int mask = 1 << (IndexOps::ThroughCarry(affinityIdx++) % g_Flags_14171C170);
            SetThreadAffinityMask(h ? h : GetCurrentThread(), mask);
        }
    }

    for (int i = 0; i < g_Threads_14D40BAF8 / 2; ++i)
    {
        void* h = SpawnThread(Worker_1404672C0);
        handles[created++] = h;
        if (useFlags)
        {
            int mask = 1 << (IndexOps::ThroughCarry(affinityIdx++) % g_Flags_14171C170);
            SetThreadAffinityMask(h ? h : GetCurrentThread(), mask);
        }
    }

    Run_140467380();

    for (int i = 0; i < g_Count_14171C178; ++i)
    {
        if (g_Results_14D40BAF0[i] != 0)
            break;
    }

    long e = g_E_1641E4934;
    long f = g_F_1641E4890;
    if (f == e)
    {
        Reporter* rep = g_Reporter_14D40BB00;
        if (reinterpret_cast<bool (*)(Reporter*)>(rep->vtbl[0x10 / 8])(rep))
        {
            Reporter* rep2 = g_Reporter_14D40BB00;
            reinterpret_cast<void (*)(Reporter*)>(rep2->vtbl[0x18 / 8])(rep2);
        }
    }

    for (int i = 0; i < created; ++i)
        CloseHandle(handles[i]);
}
