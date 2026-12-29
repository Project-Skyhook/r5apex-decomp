// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Job
{
    void *context;
    void (*callback)();
    union { u32 queue; struct { byte queueID, flags; u16 reserved; }; };
    u32 count, start, end;
    u64 state;
    void *next;
    byte pad[16];
};
using Callback = void (*)();
struct Buffer { void* head; byte* data; u32 offset; };
struct Context { void* data; u32 current, handle; };
struct State { byte pad[32]; u32 count; };
struct Cmd { Callback func; union { u32 value; u64 storage; }; };
struct DataCmd { Callback func; void* ptr; union { u32 value; u64 storage; }; };
extern "C"
{
extern bool g_Active_141716E0A;
extern u32 g_Current_141716E50, g_Job_141716E1C, g_Index_141744ED0;
extern State* g_State_141740D58;
extern void* g_Data_14B37C4F0;
extern Job g_Jobs_167EE3E00[];
extern byte g_Queue_14D40B3FD;
u32 Allocate_14045CDF0();
void QueueJob_14045A9D0(byte, u32);
void SignalQueue_14045A700(byte, int);
void Flush_140223EB0();
void FlushData_140223ED0();
void Begin_14020BDF0();
void Process_14020BCB0();
void Send_14020BE10();
void End_140294920();
extern Buffer* (*g_Reserve_14C1DF318)(Callback, int, int);
extern void (*g_End_14C1DF328)(int);
extern void* (*g_Alloc_14C1DF350)(u32, byte);
}
static FORCEINLINE void Push(Callback func, u32 value)
{
    Buffer* buffer = g_Reserve_14C1DF318(Flush_140223EB0, 16, 7);
    Cmd* cmd = (Cmd*)(buffer->data + buffer->offset);
    memset(&cmd->storage, 0, 8);
    cmd->func = func;
    cmd->value = value;
    g_End_14C1DF328(16);
}
static FORCEINLINE u32 Create(u32* bytes = nullptr)
{
    u32 index = Allocate_14045CDF0();
    u32 id;
    _addcarry_u32(0, index, 0, &id);
    if (bytes)
    {
        _addcarry_u32(0, 0, sizeof(DataCmd), bytes);
        _WriteBarrier();
        g_Active_141716E0A = false;
    }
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

// @decomp va=0x14020be30 symbol=QueueFrame_14020BE30 status=cleaned name=QueueFrame subsys=engine_core
extern "C" DECOMP_NOINLINE void QueueFrame_14020BE30()
{
    if (!g_Active_141716E0A)
    {
        g_Active_141716E0A = true;
        Push(Begin_14020BDF0, g_Current_141716E50);
    }
    void* data = g_Alloc_14C1DF350(g_State_141740D58->count * 4, 128);
    Context* context = (Context*)g_Alloc_14C1DF350(16, 128);
    context->data = data;
    context->current = g_Current_141716E50;
    context->handle = Create();
    byte queue = g_Queue_14D40B3FD;
    u32 index = Allocate_14045CDF0();
    Job& job = g_Jobs_167EE3E00[index];
    job.context = context;
    job.callback = Process_14020BCB0;
    job.queueID = queue;
    job.flags = 0;
    job.reserved = 0;
    job.count = 1;
    job.start = job.end = 0;
    job.next = nullptr;
    u32 serial = u32(job.state >> 32);
    _ReadWriteBarrier();
    QueueJob_14045A9D0(queue, index);
    SignalQueue_14045A700(queue, 1);
    g_Job_141716E1C = (serial & 0xfffff000) | index | 0x3000;

    u32 bytes;
    g_Current_141716E50 = Create(&bytes);
    u32 handle = context->handle;
    Buffer* buffer = g_Reserve_14C1DF318(FlushData_140223ED0, bytes, 7);
    DataCmd* cmd = (DataCmd*)(buffer->data + (u32)_mm_cvtsi128_si32(_mm_cvtsi32_si128(buffer->offset)));
    memset(&cmd->storage, 0, 8);
    cmd->func = Send_14020BE10;
    cmd->ptr = data;
    cmd->value = handle;
    g_End_14C1DF328(sizeof(DataCmd));
    g_Data_14B37C4F0 = data;
    Push(End_140294920, g_Index_141744ED0);
}
