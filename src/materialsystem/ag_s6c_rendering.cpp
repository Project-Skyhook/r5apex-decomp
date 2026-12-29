// Source Engine: Render query value update.
#include "tier0/platform.h"

extern u8 g_RenderFlags_40bdb0;    // 0x14d3fc740
extern u32 g_RenderOut_40bdb0;     // 0x14d3fc748
extern void* g_RenderCtx_40bdb0;   // 0x14d40b378
extern void* g_RenderQuery_40bdb0; // 0x141f03730

// @decomp va=0x14040bdb0 symbol=Render_UpdateQueryValue status=cleaned name=sub_14040bdb0 subsys=rendering
extern "C" DECOMP_NOINLINE void Render_UpdateQueryValue()
{
    if (g_RenderFlags_40bdb0 & 0x10)
    {
        void* ctx = g_RenderCtx_40bdb0;
        void** qvtbl = *(void***)&g_RenderQuery_40bdb0;
        u8* info = ((u8* (*)(void*))(*(void***)ctx)[0x180 / 8])(ctx);
        g_RenderOut_40bdb0 = ((u32 (*)(void*, u32))qvtbl[0x140 / 8])(&g_RenderQuery_40bdb0, *(u32*)(info + 0x20));
    }
    else
    {
        g_RenderOut_40bdb0 = 0;
    }
}
