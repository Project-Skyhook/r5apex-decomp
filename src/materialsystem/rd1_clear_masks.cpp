// Source Engine materialsystem: CMatRenderContext::SetRenderClearFlag and CMatRenderContext::SetStencilClearFlags helpers.
#include "tier0/platform.h"
#include <intrin.h>

extern "C" u16 g_StateWordA_163fe900c;
extern "C" u16 g_StateWordB_163fe900e;
extern "C" u16 g_StencilFlags_163FEA328;
extern "C" u16 g_StencilMask_163FEA32A;

// @decomp va=0x1403d1890 symbol=SetRenderClearFlag_1403D1890 status=cleaned name=CMatRenderContext::SetRenderClearFlag subsys=rendering
extern "C" DECOMP_NOINLINE void SetRenderClearFlag_1403D1890(void*, int clear)
{
    g_StateWordA_163fe900c |= 8;
    if (!clear)
    {
        g_StateWordB_163fe900e &= 0xfff7;
        return;
    }
    g_StateWordB_163fe900e |= 8;
    _ReadWriteBarrier();
}

// @decomp va=0x1403d0eb0 symbol=SetStencilClearFlags_1403D0EB0 status=cleaned name=CMatRenderContext::SetStencilClearFlags subsys=rendering
extern "C" DECOMP_NOINLINE void SetStencilClearFlags_1403D0EB0(void*, bool enable, bool full)
{
    const u16 base = g_StencilMask_163FEA32A & 0xffe0;
    g_StencilMask_163FEA32A = base;
    if (!enable)
    {
        g_StencilFlags_163FEA328 &= 0xffe0;
        return;
    }
    g_StencilFlags_163FEA328 |= 0x1f;
    g_StencilMask_163FEA32A = base | 7;
    if (full)
        g_StencilMask_163FEA32A = base | 0x17;
}
