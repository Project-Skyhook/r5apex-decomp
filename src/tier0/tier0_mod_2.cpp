#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}




struct TestOps
{
    virtual void Push(int) = 0;
    virtual bool Pop(int*) = 0;
    virtual bool Empty() = 0;
    virtual void Finish() = 0;
};
struct CpuInfo { byte reserved[5], processors; };
extern "C"
{
    CpuInfo* Cpu_140463890();
    extern TestOps* g_Ops_14D40BB00;
    extern int g_Threads_14171C170;
    extern int g_MaxJobs_14171C174;
    extern int g_Count_14171C178;
    extern long* g_Status_14D40BAF0;
    extern int g_Jobs_14D40BAF8;
    extern volatile long g_Index_1641E4898;
    extern volatile long g_Pending_1641E4934;
    extern volatile long g_Cursor_1641E4890;
    void Seed_1411BC6CC(unsigned);
    void PushPop_140467470();
    void ProcessItems_140467D50(bool);
    void RunThreadTest_140467580(bool);
    void DrainItems_140467C50(bool);
    void RunThreadTest_1404676F0(bool);
    void Run_140467860(bool);
    void TSListTests_RunHarness(bool);
}

static FORCEINLINE void Test(bool parallel)
{
    ProcessItems_140467D50(parallel);
    RunThreadTest_140467580(parallel);
    DrainItems_140467C50(parallel);
    RunThreadTest_1404676F0(parallel);
    Run_140467860(parallel);
    TSListTests_RunHarness(parallel);
}

static FORCEINLINE void Verify()
{
    for (int i = 0; i < g_Count_14171C178; ++i)
        if (g_Status_14D40BAF0[i]) break;
    if (g_Cursor_1641E4890 == g_Pending_1641E4934 && g_Ops_14D40BB00->Empty())
        g_Ops_14D40BB00->Finish();
}

static FORCEINLINE void Reset()
{
    _InterlockedExchange(&g_Index_1641E4898, 0);
    (void)g_Index_1641E4898;
}
struct TestAllocation {};

extern "C"
{
    __declspec(dllimport) int QueryPerformanceCounter(s64*);
    __declspec(dllimport) int QueryPerformanceFrequency(s64*);
    extern bool g_TimeReady_16721506D;
    extern s64 g_Frequency_167EDD938;
    extern s64 g_TicksPerMs_167EDD930;
    extern s64 g_BaseCounter_167F4F4C0;
    extern bool g_FixedStep_14D40BAD6;
    extern double g_Time_14D40BAE8;
    extern const double g_Increment_1415BB848; // Fixed frame duration, 1/66 second.
}

FORCEINLINE s64 Milliseconds()
{
    if (!g_TimeReady_16721506D)
    {
        g_TimeReady_16721506D = true;
        QueryPerformanceFrequency(&g_Frequency_167EDD938);
        g_TicksPerMs_167EDD930 = g_Frequency_167EDD938 / 1000;
        QueryPerformanceCounter(&g_BaseCounter_167F4F4C0);
    }
    if (g_FixedStep_14D40BAD6)
    {
        g_Time_14D40BAE8 += g_Increment_1415BB848;
        return s64(g_Time_14D40BAE8 * 1000.0);
    }
    s64 counter;
    QueryPerformanceCounter(&counter);
    return (counter - g_BaseCounter_167F4F4C0) / g_TicksPerMs_167EDD930;
}
}

FORCEINLINE void* operator new[](size_t bytes, TestAllocation)
{
    return Memory()->Allocate(bytes);
}

// @decomp va=0x140467e60 symbol=RunQueueTests_140467E60 status=cleaned name=RunQueueTests subsys=engine_core
extern "C" DECOMP_NOINLINE void RunQueueTests_140467E60(unsigned iterations)
{
    g_Threads_14171C170 = Cpu_140463890()->processors;
    g_MaxJobs_14171C174 = 2 * g_Threads_14171C170;
    g_Status_14D40BAF0 = new (TestAllocation{}) long[g_Count_14171C178];
    while (iterations--)
    {
        for (g_Jobs_14D40BAF8 = 2; g_Jobs_14D40BAF8 <= g_MaxJobs_14171C174; g_Jobs_14D40BAF8 *= 2)
        {
            memset(g_Status_14D40BAF0, 0, sizeof(long) * g_Count_14171C178);
            Reset();
            int value;
            while (g_Index_1641E4898 < g_Count_14171C178)
            {
                value = _InterlockedExchangeAdd(&g_Index_1641E4898, 1);
                g_Ops_14D40BB00->Push(value);
                if (value < g_Count_14171C178)
                    _InterlockedIncrement(&g_Status_14D40BAF0[value]);
            }
            g_Ops_14D40BB00->Empty();
            while (g_Ops_14D40BB00->Pop(&value))
            {
                if (value < g_Count_14171C178)
                    _InterlockedDecrement(&g_Status_14D40BAF0[value]);
            }
            Verify();
            Seed_1411BC6CC(unsigned(Milliseconds()));
            Reset();
            memset(g_Status_14D40BAF0, 0, sizeof(long) * g_Count_14171C178);
            PushPop_140467470();
            Verify();
            Test(false);
            if (g_Threads_14171C170 > 1)
                Test(true);
        }
    }
    long* data = g_Status_14D40BAF0;
    Memory()->Free(data);
}
