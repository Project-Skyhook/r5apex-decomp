#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// HUD AutoText destructors and BaseModUI panel helpers
// ---------------------------------------------------------------------------

namespace W8HudPanels
{

struct IMemAlloc
{
    void** vtbl;
    void Free(void* pMem)
    {
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x28 / 8])(this, pMem);
    }
};

struct AutoTextBuf28
{
    u8    pad_00[0x28];
    void* m_pMemory;   // +0x28
    u64   m_nAlloc;    // +0x30
    s64   m_nGrow;     // +0x38
    u64   m_nSize;     // +0x40
};

struct AutoTextBuf30
{
    u8    pad_00[0x30];
    void* m_pMemory;   // +0x30
    u64   m_nAlloc;    // +0x38
    s64   m_nGrow;     // +0x40
    u64   m_nSize;     // +0x48
};

struct AutoText68 : AutoTextBuf30
{
    u8 pad_50[0x18];
};

struct VGuiPanel
{
    void** vtbl;
    void* GetVPanel()
    {
        return reinterpret_cast<void*(*)(void*)>(vtbl[0x00 / 8])(this);
    }
    void SetVisible(bool bVisible)
    {
        reinterpret_cast<void(*)(void*, bool)>(vtbl[0x130 / 8])(this, bVisible);
    }
    VGuiPanel* GetParent()
    {
        return reinterpret_cast<VGuiPanel*(*)(void*)>(vtbl[0x170 / 8])(this);
    }
    void SetEnabled(bool bEnabled)
    {
        reinterpret_cast<void(*)(void*, bool)>(vtbl[0x1f0 / 8])(this, bEnabled);
    }
    void Activate()
    {
        reinterpret_cast<void(*)(void*, bool)>(vtbl[0x470 / 8])(this, true);
    }
    void OnClose()
    {
        reinterpret_cast<void(*)(void*)>(vtbl[0x838 / 8])(this);
    }
    void ForwardKey(void* kv, void* arg)
    {
        reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[0xa0 / 8])(this, kv, arg);
    }
};

struct IVGuiPanelMgr
{
    void** vtbl;
    void SetPanelAlpha(void* vp)
    {
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x140 / 8])(this, vp);
    }
};

struct GenericConfirmPanel : VGuiPanel
{
    u8  pad_008[0x450];
    int m_nState;       // +0x458
    u8  pad_45c[0x330];
    u8  m_bNeedsReset;  // +0x78c
};

struct LoadingFlagObj
{
    u8 pad_00[0x406];
    u8 m_bFlag; // +0x406
};

struct IBaseModMgr
{
    void** vtbl;
    void CloseAll(bool b)
    {
        reinterpret_cast<void(*)(void*, bool)>(vtbl[0x250 / 8])(this, b);
    }
};

struct VideoOptionsPanelObj : VGuiPanel
{
    u8  pad_008[0x2cc];
    int m_nCmdSym; // +0x2d4
    u8  pad_2d8[0x4d8];
};

struct SliderControlObj : VGuiPanel
{
    u8         pad_008[0x2d0];
    VGuiPanel* m_pSlider;   // +0x2d8
    VGuiPanel* m_pLabel;    // +0x2e0
    VGuiPanel* m_pLeftBtn;  // +0x2e8
    VGuiPanel* m_pRightBtn; // +0x2f0
};

struct IEventDispatcher
{
    void** vtbl;
    void UnregisterA(void* fn)
    {
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x148 / 8])(this, fn);
    }
    void UnregisterB(void* fn)
    {
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x400 / 8])(this, fn);
    }
};

} // namespace W8HudPanels

using namespace W8HudPanels;

extern "C"
{
    extern IMemAlloc* g_pMemAlloc_w8hp;
    extern IVGuiPanelMgr* g_pVGuiPanel_w8hp;
    extern u8 g_bLoadingFlag_w8hp;
    extern LoadingFlagObj* g_pLoadingObj_w8hp;
    extern IBaseModMgr* g_pBaseModMgr_w8hp;
    extern VGuiPanel* g_pLoadingTarget_w8hp;
    extern IEventDispatcher* g_pEventDisp_w8hp;
    extern void* g_pVideoOptionsSingleton_w8hp;
    extern u8 g_VideoOptionsVtbl_w8hp[];

    IMemAlloc* w8hp_create_memalloc();
    void w8hp_autotext_dtor(void* self);
    void w8hp_delete(void* ptr, size_t sz);
    void w8hp_confirm_base_a(GenericConfirmPanel* self);
    void w8hp_confirm_base_b(GenericConfirmPanel* self);
    void w8hp_loading_finish(VGuiPanel* self);
    void w8hp_panel_on_command(VGuiPanel* self, const u32* kv, void* arg);
    void w8hp_video_cb_a();
    void w8hp_video_cb_b();
    void w8hp_panel_base_dtor(VGuiPanel* self);
    void w8hp_panel_set_enabled(VGuiPanel* self, bool bEnabled);
}

static __forceinline IMemAlloc* w8hp_memalloc()
{
    IMemAlloc* p = g_pMemAlloc_w8hp;
    if (!p)
    {
        p = w8hp_create_memalloc();
        g_pMemAlloc_w8hp = p;
    }
    return p;
}

static __forceinline void w8hp_free_buf(void* p)
{
    IMemAlloc* a = g_pMemAlloc_w8hp;
    if (!a)
    {
        a = w8hp_create_memalloc();
        g_pMemAlloc_w8hp = a;
    }
    a->Free(p);
}

// @decomp va=0x140979920 symbol=W8_VideoOptions_vf20 status=matched name=VideoOptionsPanel::vfunc_20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_VideoOptions_vf20(VideoOptionsPanelObj* self, const u32* kv, void* arg)
{
    w8hp_panel_on_command(self, kv, arg);
    u32 sym = kv ? (*kv & 0xffffffu) : 0xffffffffu;
    if (sym == static_cast<u32>(self->m_nCmdSym))
    {
        self->GetParent()->ForwardKey(const_cast<u32*>(kv), arg);
    }
}

// @decomp va=0x1409abda0 symbol=W8_VideoOptions_dtor status=matched name=VideoOptionsPanel::vfunc_37 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* W8_VideoOptions_dtor(VideoOptionsPanelObj* self, u32 flags)
{
    self->vtbl = reinterpret_cast<void**>(g_VideoOptionsVtbl_w8hp);
    g_pEventDisp_w8hp->UnregisterA(reinterpret_cast<void*>(w8hp_video_cb_a));
    g_pEventDisp_w8hp->UnregisterB(reinterpret_cast<void*>(w8hp_video_cb_b));
    g_pVideoOptionsSingleton_w8hp = nullptr;
    w8hp_panel_base_dtor(self);
    if (flags & 1)
        w8hp_delete(self, 0x7b0);
    return self;
}

// @decomp va=0x14094dd00 symbol=W8_SliderControl_SetEnabled status=matched name=BaseModUI::SliderControl::vfunc_62 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void W8_SliderControl_SetEnabled(SliderControlObj* self, bool bEnabled)
{
    if (self->m_pSlider)
        self->m_pSlider->SetEnabled(bEnabled);
    w8hp_panel_set_enabled(self, bEnabled);
    if (self->m_pLabel)
        self->m_pLabel->SetEnabled(bEnabled);
    if (self->m_pLeftBtn)
        self->m_pLeftBtn->SetVisible(bEnabled);
    if (self->m_pRightBtn)
        self->m_pRightBtn->SetVisible(bEnabled);
}
