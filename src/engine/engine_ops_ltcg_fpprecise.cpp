// @decomp-ltcg
// @decomp-flags /fp:precise
// Source Engine: Engine core helpers with LTCG interprocedural register allocation (/fp:precise).
#include "tier0/platform.h"

struct ModelRenderParam
{
    u8 pad00[0x0c];
    s32 id;     // +0x0c
    u16 tag;    // +0x10
};

struct OverlayItem
{
    s32 type;     // +0x00
    s32 frame;    // +0x04
    f32 endTime;  // +0x08
    u8 pad0C[0x0c];
    s32 altFrame; // +0x18
};

extern s32 g_OverlayCallCount; // 0x14b37c500
extern s32 g_OverlayFrame;     // 0x14b37c504
extern s32 g_OverlayAltFrame;  // 0x14b37bd04
extern u8 g_OverlayTimeCtx[];  // 0x14180a090

static DECOMP_NOINLINE void ModelRender_Helper(s32 id, f32 one, void* out)
{
    volatile u64* p = (volatile u64*)out;
    p[0] = (u64)id;
    p[1] = (u64)(id + 1);
    *(volatile f32*)(p + 2) = one;
}
extern "C" __declspec(dllexport) void _ltcg_keep_mr(s32 id, f32 one, void* out) { ModelRender_Helper(id, one, out); }

static DECOMP_NOINLINE f32 Overlay_GetCurTime(void* ctx)
{
    volatile u64 p = (u64)ctx;
    *(volatile u64*)p = p;
    return *(volatile f32*)p;
}
extern "C" __declspec(dllexport) f32 _ltcg_keep_overlay_time(void* p) { return Overlay_GetCurTime(p); }

// @decomp va=0x140243900 symbol=CModelRender_vfunc_10 status=cleaned name=CModelRender__vfunc_10 subsys=engine_core
extern "C" DECOMP_NOINLINE void CModelRender_vfunc_10(void* self, void* out, u16* outTag, const ModelRenderParam* param)
{
    (void)self;
    ModelRender_Helper(param->id, 1.0f, out);
    *outTag = param->tag;
}

// @decomp va=0x140206790 symbol=DebugOverlay_SetEndTime status=cleaned name=DebugOverlay_SetEndTime subsys=engine_core
extern "C" DECOMP_NOINLINE void DebugOverlay_SetEndTime(OverlayItem* item, f32 duration)
{
    ++g_OverlayCallCount;
    if (item->type == 4)
    {
        item->frame = g_OverlayFrame;
        return;
    }
    if (duration == 0.0f)
    {
        item->altFrame = g_OverlayAltFrame + 1;
        return;
    }
    if (duration == 0.02046000026166439f)
    {
        item->frame = g_OverlayFrame + 1;
        return;
    }
    if (duration == 0.010230000130832195f)
    {
        item->endTime = 0.010230000130832195f;
        return;
    }
    item->endTime = Overlay_GetCurTime(g_OverlayTimeCtx) + duration;
}
