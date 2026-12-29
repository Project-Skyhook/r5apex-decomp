// @decomp-ltcg
// Source Engine: Render context state flush helper.
#include "tier0/platform.h"

struct RenderCtx_w6crc
{
    u8 pad00[0x120];
    void* activeMat;
    u16 activeFlags;
    u8 pad12a[0x6];
    void* pendingMat;
    u16 pendingFlags;
};

extern "C" {
    extern void* g_pDefaultMat_14c1df3a8;
    extern u8 g_bTrackMat_14d3f143c;

    DECOMP_NOINLINE void MatCtx_Notify_40be10(void* p, u16 flag, void* mat);
}

// @decomp va=0x1403d36f0 symbol=CMatRenderContext_vfunc4_3d36f0 status=cleaned name=CMatRenderContext::vfunc_4 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc4_3d36f0(RenderCtx_w6crc* self)
{
    void* def = g_pDefaultMat_14c1df3a8;
    void* cur = self->pendingMat;
    void* chosen = cur ? cur : def;
    self->activeMat = chosen;
    u16 fl = self->pendingFlags;
    self->activeFlags = fl;
    if (g_bTrackMat_14d3f143c && chosen != def)
        MatCtx_Notify_40be10(cur, fl, chosen);
    self->pendingMat = nullptr;
}
