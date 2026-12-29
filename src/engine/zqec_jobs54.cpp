// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Job
{
    void *context;
    void (*callback)();
    u32 queue;
    u32 count, start, end;
    u64 state;
    void *next;
    byte pad[16];
};
using Callback = void (*)();
struct Buffer { void* head; byte* data; u32 offset; };
struct Unused {};
extern "C"
{
extern u32 g_State_1666ED434, g_Active_1666ED430, g_First_1666ED428, g_Last_1666ED42C, g_Prev_1666ED424, g_Index_1666ED410, g_Count_1666ED418;
extern u64 g_Frame_1666ED438, g_Time_14B37C4F0;
extern Job g_Jobs_167EE3E00[];
extern byte g_Queue_14B37CA3B;
u32 Allocate_14045CDF0();
void Wait_14045BF20(u32, int, u64);
void Signal_14045B310(u32, Job*);
void Finish_14022D1A0();
void Flush_14026AA50();
void Dispatch_14022D0B0();
extern void (*g_Call_14C1DF308)(Callback);
extern Buffer* (*g_Reserve_14C1DF318)(Callback, int, int);
extern void (*g_End_14C1DF328)(int);

u32 SubmitJob(byte, u32, void*, u32, int, u32*, u32, Job*, bool);
static DECOMP_NOINLINE u32 Submit_14045AB90(byte queue, u32 parent, void* data, u32 done, Unused,
    int count, u32* handle, u32 index, Job* job, bool flag)
{
    return SubmitJob(queue, parent, data, done, count, handle, index, job, flag);
}
__declspec(dllexport) u32 Trace_SubmitJob(byte queue, u32 parent, void* data, u32 done,
    int count, u32* handle, u32 index, Job* job, bool flag)
{
    return Submit_14045AB90(queue, parent, data, done, {}, count, handle, index, job, flag);
}
}
static FORCEINLINE u32 Create()
{
    u32 index = Allocate_14045CDF0();
    u32 id;
    _addcarry_u32(0, index, 0, &id);
    Job& job = g_Jobs_167EE3E00[index];
    job.context = nullptr;
    job.callback = nullptr;
    job.queue = 0;
    job.count = 1;
    job.start = job.end = 0;
    job.next = nullptr;
    return (u32(job.state >> 32) & 0xfffff000) | id | 0x3000;
}
}

// @decomp va=0x14022d290 symbol=TraceJobs_14022D290 status=cleaned name=sub_14022d290 subsys=engine_core
extern "C" DECOMP_NOINLINE void TraceJobs_14022D290(void* data, bool done)
{
    bool first = !g_State_1666ED434;
    if (first)
    {
        g_Frame_1666ED438 = g_Time_14B37C4F0;
        g_Active_1666ED430 = 1;
        g_State_1666ED434 = 1;
        g_Last_1666ED42C = Create();
        Wait_14045BF20(g_First_1666ED428, 0, ~0ULL);
        g_Index_1666ED410 = 0;
        Wait_14045BF20(g_Prev_1666ED424, 0, ~0ULL);
        g_Prev_1666ED424 = Create();
        ++g_Count_1666ED418;
    }
    if (done)
    {
        g_State_1666ED434 = 0;
        if (!g_Active_1666ED430)
            g_Call_14C1DF308(Finish_14022D1A0);
    }
    u32 parent = g_Last_1666ED42C;
    byte queue = g_Queue_14B37CA3B;
    u32 index = Allocate_14045CDF0();
    g_First_1666ED428 = Submit_14045AB90(queue, parent, data, done, {}, 1, &g_First_1666ED428, index, &g_Jobs_167EE3E00[index], false);
    if (done)
        Signal_14045B310(g_Last_1666ED42C, &g_Jobs_167EE3E00[g_Last_1666ED42C & 4095]);
    if (first)
    {
        Buffer* buffer = g_Reserve_14C1DF318(Flush_14026AA50, 8, 7);
        *(Callback*)(buffer->data + buffer->offset) = Dispatch_14022D0B0;
        g_End_14C1DF328(8);
    }
}
