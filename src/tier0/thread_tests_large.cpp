// Tier0 lock-free thread test runner routines
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ThreadTest
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
using Worker = unsigned (*)(void*);
struct Task
{
    Worker run;
    void* context;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" unsigned Worker_1404671C0(void*);
extern "C" unsigned Worker_1404672C0(void*);
extern "C" unsigned ThreadEntry_140462D70(void*);
extern "C" void* StartWorkers_140462E00(Worker, int, int);
extern "C" void FinishWorkers_140462F70(void*);
extern "C" void Run_140467380();
extern "C" void Run_140467410();
extern "C" __declspec(dllimport) void* CreateThread(void*, size_t, Worker, void*, unsigned, unsigned*);
extern "C" __declspec(dllimport) unsigned WaitForSingleObject(void*, unsigned);
extern "C" __declspec(dllimport) unsigned GetLastError();
extern "C" __declspec(dllimport) int CloseHandle(void*);
extern "C" int g_Count_14171C178, g_Flags_14171C170, g_Threads_14D40BAF8;
extern "C" int* g_Results_14D40BAF0;
extern "C" bool g_Done_14D40BAD5;
extern "C" volatile long g_A_1641E4898, g_B_1641E489C, g_C_1641E447C;
extern "C" volatile long g_D_1641E49D0, g_E_1641E4934, g_F_1641E4890;

static FORCEINLINE long Set(volatile long& counter, long value)
{
    _InterlockedExchange(&counter, value);
    return counter;
}

static FORCEINLINE void Run(bool useFlags, Worker single, Worker group)
{
    Set(g_A_1641E4898, 0);
    Set(g_B_1641E489C, 0);
    Set(g_C_1641E447C, 0);
    Set(g_D_1641E49D0, 0);
    g_Done_14D40BAD5 = false;
    Set(g_F_1641E4890, Set(g_E_1641E4934, 0));
    memset(g_Results_14D40BAF0, 0, sizeof(int) * g_Count_14171C178);

    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Task* task = static_cast<Task*>(g_Allocator_14D40B538->Alloc(sizeof(Task)));
    if (task)
    {
        task->run = single;
        task->context = nullptr;
    }
    else
        task = nullptr;
    unsigned id;
    void* thread = CreateThread(nullptr, 0, ThreadEntry_140462D70, task, 0x10000, &id);
    void* workers = StartWorkers_140462E00(group, g_Threads_14D40BAF8 - 1, useFlags ? g_Flags_14171C170 : 0);
    Run_140467380();
    Run_140467410();
    FinishWorkers_140462F70(workers);
    if (thread)
    {
        unsigned result = WaitForSingleObject(thread, ~0u);
        if (result != 258 && result && result != ~0u)
            GetLastError();
    }
    CloseHandle(thread);
}
}
using namespace ThreadTest;

// @decomp va=0x140467580 symbol=RunThreadTest_140467580 status=cleaned name=RunThreadTest subsys=engine_core
extern "C" DECOMP_NOINLINE void RunThreadTest_140467580(bool useFlags)
{
    Run(useFlags, Worker_1404672C0, Worker_1404671C0);
}

// @decomp va=0x1404676f0 symbol=RunThreadTest_1404676F0 status=cleaned name=RunThreadTest_2 subsys=engine_core
extern "C" DECOMP_NOINLINE void RunThreadTest_1404676F0(bool useFlags)
{
    Run(useFlags, Worker_1404671C0, Worker_1404672C0);
}
