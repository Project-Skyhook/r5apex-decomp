#include "render_task_queue.h"
#include "tier1/convar_ref.h"

using namespace ConsoleVariable;

using namespace RenderTaskQueue;

namespace
{
extern "C" {
    extern int g_Detail_14171AC64;
    void SSAO_Init_1403FBD60();
    void RenderBuffers_FlushPending();
}
}

// @decomp va=0x1403fbc30 symbol=QueueSSAOUpdate status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void QueueSSAOUpdate()
{
    if (g_Detail_14171AC64 < 0)
        return;
    Flush_1403DF090();
    ConVarRef ssao("ssao_enabled");
    if (g_Detail_14171AC64 <= 0)
    {
        if (ssao.variable->value)
            Queue(SSAO_Init_1403FBD60);
    }
    else if (!ssao.variable->value)
        Queue(RenderBuffers_FlushPending);
}

namespace
{
extern "C" {
    extern void* g_Buffer0_14D3F7E78;
    extern void* g_Buffer1_14D3F7E80;
    void SSAO_Setup_1403FB510();
    void* SSAO_AllocBuf_1403EF6E0(int, int, int);
}
}

// @decomp va=0x1403fbd60 symbol=SSAO_Init_1403FBD60 status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void SSAO_Init_1403FBD60()
{
    ConVarRef ssao("ssao_enabled");
    if (!ssao.variable->value)
    {
        g_Detail_14171AC64 = 0;
        return;
    }
    SSAO_Setup_1403FB510();
    g_Buffer0_14D3F7E78 = SSAO_AllocBuf_1403EF6E0(0x180, 0, 2);
    g_Buffer1_14D3F7E80 = SSAO_AllocBuf_1403EF6E0(0x10, 0, 2);
    g_Detail_14171AC64 = 1;
}
