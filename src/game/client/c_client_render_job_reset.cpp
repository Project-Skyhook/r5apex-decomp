#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct JobDesc
{
    u64 f00;      // +0x00
    u64 f08;      // +0x08
    u32 f10;      // +0x10
    u32 f14;      // +0x14
    u32 f18;      // +0x18
    u32 f1c;      // +0x1c
    u64 flags;    // +0x20
    u64 f28;      // +0x28
    u8  pad30[0x10];
};

extern "C" JobDesc g_Jobs_167EE3E00[];
extern "C" u8 g_HasJob_1647148A0;
extern "C" u32 g_JobId_164714894;
extern "C" u64 g_JobValue_164713298;
extern "C" u8 g_DrawQueue_164713320[];
extern "C" u32 AllocateJob_14045CDF0();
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
        u32 id = AllocateJob_14045CDF0();
        JobDesc& job = g_Jobs_167EE3E00[id];
        job.f00 = 0;
        job.f08 = 0;
        job.f10 = 0;
        job.f14 = 1;
        job.f18 = 0;
        job.f1c = 0;
        job.f28 = 0;
        const u32 generation = static_cast<u32>(job.flags >> 32);
        g_JobId_164714894 = (generation & 0xfffff000u) | id | 0x3000u;
    }
    CmdQueue_DrainExt_1407A1E20(g_DrawQueue_164713320);
}
