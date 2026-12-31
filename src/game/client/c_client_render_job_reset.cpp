#include "tier0/job_slot.h"
#include <intrin.h>

namespace
{
using EngineJobs::Job;
using EngineJobs::g_Jobs_167EE3E00;
using EngineJobs::JT_AllocateJob;

extern "C" u8 g_HasJob_1647148A0;
extern "C" u32 g_JobId_164714894;
extern "C" u64 g_JobValue_164713298;
extern "C" u8 g_DrawQueue_164713320[];
extern "C" void SendJob_14045B310(u32 id, void* buf);
extern "C" void ResetJob_14045BF20(u32 id, s32 zero, u64 val);
extern "C" void CmdQueue_DrainExt_1407A1E20(void* q);
}

// @decomp va=0x14071cba0 symbol=ResetRenderJob_14071CBA0 status=cleaned name=ResetRenderJob subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetRenderJob_14071CBA0()
{
    if (g_HasJob_1647148A0)
    {
        u32 id = g_JobId_164714894;
        g_HasJob_1647148A0 = 0;
        SendJob_14045B310(id, &g_Jobs_167EE3E00[id & 0xfff]);
    }
    ResetJob_14045BF20(g_JobId_164714894, 0, g_JobValue_164713298);
    if (!g_HasJob_1647148A0)
    {
        g_HasJob_1647148A0 = 1;
        u32 id = JT_AllocateJob();
        Job& job = g_Jobs_167EE3E00[id];
        job.context = nullptr;
        job.callback = nullptr;
        job.queue = 0;
        job.flags = 0;
        job.reserved = 0;
        job.count = 1;
        job.parent = 0;
        job.end = 0;
        job.next = nullptr;
        const u32 generation = static_cast<u32>(job.state >> 32);
        g_JobId_164714894 = (generation & 0xfffff000u) | id | 0x3000u;
    }
    CmdQueue_DrainExt_1407A1E20(g_DrawQueue_164713320);
}
