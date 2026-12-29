// @decomp-ltcg
// Source Engine: Surface client viewport size query (LTCG).
#include "tier0/platform.h"

extern void* g_SurfWinMgr_545c00;

// @decomp va=0x140545c00 symbol=CMatSystemSurface_vfunc116 status=cleaned name=CMatSystemSurface::vfunc_116 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc116(u8* self, s32* outX, s32* outY, s32* outW, s32* outH)
{
    if (self[0x10280])
    {
        *outY = 0;
        *outX = 0;
        *outW = *(s32*)(self + 0x10284);
        *outH = *(s32*)(self + 0x10288);
        return;
    }
    *outX = *(s32*)(self + 0x101a0);
    *outY = *(s32*)(self + 0x101a4);
    ((void (*)(void*, void*, s32*, s32*))(*(void***)g_SurfWinMgr_545c00)[0x60 / 8])(
        g_SurfWinMgr_545c00, *(void**)(self + 0xc0), outW, outH);
    *outW -= *(s32*)(self + 0x101a8);
    *outH -= *(s32*)(self + 0x101ac);
}
