#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct ScalePanel
{
    struct Vtbl
    {
        void* (*GetVPanel)(ScalePanel*);
        void* pad0[138];
        void (*UpdateTextLayout)(ScalePanel*);
        void* pad1[53];
        bool (*IsLabel)(ScalePanel*);
    }* vtbl;
    u8 pad08[0x13C];
    s32 m_nWidthScale;
    s32 m_nHeightScale;
    u8 pad14c[0x288 - 0x14c];
    struct TextLayout
    {
        u8 pad00[0x4c];
        float scaleX;
    }* text;
    u8 pad290[0x2f6 - 0x290];
    bool wrap, centerWrap;
};
struct HudElemScale
{
    u8 pad00[0x28];
    ScalePanel* m_pPanel;
};
struct IPanelMgr
{
    struct Vtbl
    {
        void* pad0[11];
        void (*SetSize)(IPanelMgr*, void*, s32, s32);
        void* pad1[28];
        void (*MoveToFront)(IPanelMgr*, void*);
    }* vtbl;
};
struct AnimCtrl
{
    u8 pad00[0x2EC];
    u16 m_symW;
    u16 m_symH;
};
extern "C" IPanelMgr* g_pPanelMgr_14D40B358;
extern "C" AnimCtrl* GetAnimCtrl_1404847A0();
extern "C" void StopAnim_140487C80(AnimCtrl*, ScalePanel*, u16, u16);
extern "C" void Label_Update_140500DC0(ScalePanel::TextLayout*);
extern "C" void Label_Layout_1405010A0(ScalePanel::TextLayout*);
extern "C" void HudWarn_1408DDB70(const char*, ...);
}

static_assert(offsetof(ScalePanel, text) == 0x288, "Panel text layout");
static_assert(offsetof(ScalePanel, wrap) == 0x2F6, "Label wrap flag");

// @decomp va=0x140984ee0 size=265 status=cleaned symbol=HudElement_ScaleWidth_140984EE0 name=HudElement::ScaleWidth subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_ScaleWidth_140984EE0(HudElemScale* self, float scale)
{
    if (self->m_pPanel->vtbl->IsLabel(self->m_pPanel))
    {
        ScalePanel* label = self->m_pPanel;
        label->text->scaleX = scale;
        label->vtbl->UpdateTextLayout(label);
        if (label->wrap || label->centerWrap)
            Label_Update_140500DC0(label->text);
        Label_Layout_1405010A0(label->text);
        return;
    }

    ScalePanel* panel = self->m_pPanel;
    s32 h = panel->m_nHeightScale;
    s32 w = static_cast<s32>(static_cast<float>(panel->m_nWidthScale) * scale);
    auto* element = PointerOps::ThroughCarry(self);
    IPanelMgr* mgr = g_pPanelMgr_14D40B358;
    IPanelMgr::Vtbl* vtbl = mgr->vtbl;
    vtbl->SetSize(mgr, panel->vtbl->GetVPanel(panel), w, h);
    panel = element->m_pPanel;
    AnimCtrl* ctrl = GetAnimCtrl_1404847A0();
    StopAnim_140487C80(ctrl, panel, ctrl->m_symW, 0xFFFF);
}

// @decomp va=0x140985030 symbol=HudElement_SetScaleY_140985030 status=cleaned name=HudElement_SetScaleY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetScaleY_140985030(HudElemScale* self, float scale)
{
    if (self->m_pPanel->vtbl->IsLabel(self->m_pPanel))
    {
        HudWarn_1408DDB70("Cannot set Y scale on a label.");
    }
    ScalePanel* panel = self->m_pPanel;
    s32 w = panel->m_nWidthScale;
    s32 hInput = static_cast<s32>(static_cast<float>(panel->m_nHeightScale) * scale);
    unsigned hBits;
    _addcarry_u32(0, static_cast<unsigned>(hInput), 0, &hBits);
    s32 h = static_cast<s32>(hBits);
    IPanelMgr* mgr = g_pPanelMgr_14D40B358;
    IPanelMgr::Vtbl* vtbl = mgr->vtbl;
    vtbl->SetSize(mgr, panel->vtbl->GetVPanel(panel), w, h);
    panel = self->m_pPanel;
    AnimCtrl* ctrl = GetAnimCtrl_1404847A0();
    StopAnim_140487C80(ctrl, panel, ctrl->m_symH, 0xFFFF);
}
