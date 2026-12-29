#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// VideoOptionsPanel and BaseModUI SliderControl helpers
// ---------------------------------------------------------------------------

namespace HudPanels
{

struct VGuiPanel
{
    void** vtbl;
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
    void ForwardKey(void* kv, void* arg)
    {
        reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[0xa0 / 8])(this, kv, arg);
    }
};

struct VideoOptionsPanel : VGuiPanel
{
    u8  pad_008[0x2cc];
    int m_nCmdSym; // +0x2d4
    u8  pad_2d8[0x4d8];
};

struct SliderControl : VGuiPanel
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

} // namespace HudPanels

using namespace HudPanels;

extern "C"
{
    extern IEventDispatcher* g_pEventDisp_hp;
    extern void* g_pVideoOptionsSingleton_hp;
    extern u8 g_VideoOptionsVtbl_hp[];

    void DeleteObj_hp(void* ptr, size_t sz);
    void Panel_OnCommand_hp(VGuiPanel* self, const u32* kv, void* arg);
    void VideoOptions_CallbackA_hp();
    void VideoOptions_CallbackB_hp();
    void Panel_BaseDtor_hp(VGuiPanel* self);
    void Panel_SetEnabled_hp(VGuiPanel* self, bool bEnabled);
}

// Dispatches command to base panel and forwards matching command symbol to parent.
// @decomp va=0x140979920 symbol=VideoOptionsPanel_OnCommand status=cleaned name=VideoOptionsPanel::OnCommand subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void VideoOptionsPanel_OnCommand(VideoOptionsPanel* self, const u32* kv, void* arg)
{
    Panel_OnCommand_hp(self, kv, arg);
    u32 sym = kv ? (*kv & 0xffffffu) : 0xffffffffu;
    if (sym == static_cast<u32>(self->m_nCmdSym))
    {
        self->GetParent()->ForwardKey(const_cast<u32*>(kv), arg);
    }
}

// Scalar deleting destructor: unregisters callbacks, clears singleton, frees 0x7b0 bytes.
// @decomp va=0x1409abda0 symbol=VideoOptionsPanel_ScalarDtor status=cleaned name=VideoOptionsPanel::ScalarDeletingDtor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* VideoOptionsPanel_ScalarDtor(VideoOptionsPanel* self, u32 flags)
{
    self->vtbl = reinterpret_cast<void**>(g_VideoOptionsVtbl_hp);
    g_pEventDisp_hp->UnregisterA(reinterpret_cast<void*>(VideoOptions_CallbackA_hp));
    g_pEventDisp_hp->UnregisterB(reinterpret_cast<void*>(VideoOptions_CallbackB_hp));
    g_pVideoOptionsSingleton_hp = nullptr;
    Panel_BaseDtor_hp(self);
    if (flags & 1)
        DeleteObj_hp(self, 0x7b0);
    return self;
}

// Enables/disables slider, base panel, label, and toggles left/right arrow button visibility.
// @decomp va=0x14094dd00 symbol=BaseModSliderControl_SetEnabled status=cleaned name=BaseModUI::SliderControl::SetEnabled subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void BaseModSliderControl_SetEnabled(SliderControl* self, bool bEnabled)
{
    if (self->m_pSlider)
        self->m_pSlider->SetEnabled(bEnabled);
    Panel_SetEnabled_hp(self, bEnabled);
    if (self->m_pLabel)
        self->m_pLabel->SetEnabled(bEnabled);
    if (self->m_pLeftBtn)
        self->m_pLeftBtn->SetVisible(bEnabled);
    if (self->m_pRightBtn)
        self->m_pRightBtn->SetVisible(bEnabled);
}
