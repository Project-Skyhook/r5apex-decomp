// @decomp-flags /O1
#include "tier0/platform.h"
#include <new>

namespace
{
struct CommandBuffer
{
    void* reserved;
    byte* data;
    u32 writeOffset;
};

extern "C" {
    extern CommandBuffer* (*g_TaskAlloc_14C1DF318)(void (*)(CommandBuffer*), u32, u32);
    extern void (*g_TaskSubmit_14C1DF328)(u32);
    void IssueQueuedCall_140223EB0(CommandBuffer*);
    void RefNode_AdvanceSeq(u32);
    void RefNode_FlushCurrent();
    extern void (*g_Cancel_14C1DF300)(void (*)());
    extern u32 g_Pending_1666ED430;
    extern u32 g_Active_1666ED434;
    extern u32 g_Sequence_1666ED418;
}


struct Command
{
    void (*run)(u32);
    u32 sequence;
    u32 reserved;
};
}

// @decomp va=0x14022d200 symbol=RefNode_ScheduleFlush status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void RefNode_ScheduleFlush()
{
    if (!g_Pending_1666ED430)
        return;
    g_Pending_1666ED430 = 0;
    if (g_Active_1666ED434)
        g_Cancel_14C1DF300(RefNode_FlushCurrent);

    const u32 seq = g_Sequence_1666ED418;
    auto buffer = g_TaskAlloc_14C1DF318(IssueQueuedCall_140223EB0, sizeof(Command), 7);
    auto cmd = reinterpret_cast<Command*>(buffer->data + buffer->writeOffset);
    new (cmd) Command();
    cmd->run = RefNode_AdvanceSeq;
    cmd->sequence = seq;
    g_TaskSubmit_14C1DF328(sizeof(Command));
}
