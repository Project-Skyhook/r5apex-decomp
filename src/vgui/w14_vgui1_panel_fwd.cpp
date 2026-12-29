#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Zero-branch VGUI Panel, Label, Frame, and Input forwarding helpers
// ---------------------------------------------------------------------------

namespace W14PanelFwd
{

struct Color32
{
    u8 r, g, b, a;
    Color32() {}
    Color32(u8 r_, u8 g_, u8 b_, u8 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct IPanelVGui
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0;
    virtual void SetSize(u64 vpanel, int w, int h) = 0;         // +0x058
    virtual void GetSize(u64 vpanel, int& w, int& h) = 0;       // +0x060
};

struct IInput
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual u64 GetFocus() = 0;                                 // +0x020
    virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0;
    virtual u64 GetAppModalSurface() = 0;                       // +0x0a8
    virtual void SetAppModalSurface(u64 vpanel) = 0;            // +0x0b0
};

struct ISurface
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void SetModalPanel(u64 vpanel, bool state) = 0;     // +0x1d8
};

struct ISchemeManager
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual int GetProportionalScaledValueEx(u32 scheme, int val) = 0; // +0x78
};

struct PanelBase
{
    virtual u64 GetVPanel() = 0;                                // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual u32 GetScheme() = 0;                                // +0x0d0
    virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0;
    virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0;
    virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void SetBgColor(Color32 col) = 0;                   // +0x210
    virtual void SetFgColor(Color32 col) = 0;                   // +0x218
    virtual void vf220() = 0; virtual void vf228() = 0;
    virtual bool IsEnabled() = 0;                               // +0x230
    virtual void vf238() = 0;
    virtual void InvalidateLayout(bool layoutNow, bool reload) = 0; // +0x240
    virtual void vf248() = 0;
    virtual void SetBorder(void* border) = 0;                   // +0x250
};

struct LabelBase : PanelBase
{
    virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0;
    virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0;
    virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0;
    virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void Vf458() = 0;                                   // +0x458
    virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0;
    virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0;
    virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0;
    virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0;
    virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0; virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0;
    virtual void vf640() = 0; virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0;
    virtual void vf660() = 0; virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0;
    virtual void vf6a0() = 0; virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0;
    virtual void vf6c0() = 0; virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0;
    virtual void vf700() = 0; virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0;
    virtual void vf720() = 0; virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0;
    virtual void vf760() = 0; virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0;
    virtual void vf780() = 0;
    virtual void GetContentSize(int& w, int& h) = 0;            // +0x788
    virtual void vf790() = 0; virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0;
    virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0;
    virtual void vf7f0() = 0; virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0;
    virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0;
    virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0;
    virtual void Vf850() = 0;                                   // +0x850
    virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0;
    virtual void Vf878() = 0;                                   // +0x878
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0; virtual void vf898() = 0;
    virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0; virtual void vf8b8() = 0;
    virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0; virtual void vf8d8() = 0;
    virtual void vf8e0() = 0; virtual void vf8e8() = 0; virtual void vf8f0() = 0; virtual void vf8f8() = 0;
    virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0; virtual void vf918() = 0;
    virtual void vf920() = 0; virtual void vf928() = 0; virtual void vf930() = 0; virtual void vf938() = 0;
    virtual void vf940() = 0; virtual void vf948() = 0; virtual void vf950() = 0; virtual void vf958() = 0;
    virtual void vf960() = 0; virtual void vf968() = 0; virtual void vf970() = 0; virtual void vf978() = 0;
    virtual void vf980() = 0; virtual void vf988() = 0; virtual void vf990() = 0; virtual void vf998() = 0;
    virtual void Vf9a0() = 0;                                   // +0x9a0
    virtual void vf9a8() = 0;
    virtual Color32 GetButtonFgColor() = 0;                     // +0x9b0
    virtual Color32 GetButtonBgColor() = 0;                     // +0x9b8
    virtual void vf9c0() = 0; virtual void vf9c8() = 0; virtual void vf9d0() = 0; virtual void vf9d8() = 0;
    virtual void vf9e0() = 0; virtual void vf9e8() = 0; virtual void vf9f0() = 0;
    virtual void* GetBorderForState(bool depressed, bool armed, bool selected, bool enabled) = 0; // +0x9f8
};

struct ButtonStateObj : LabelBase
{
    u8  pad_008[0x318];
    u16 m_flags320; // +0x320
};

struct ModalFrameObj : LabelBase
{
    u8  pad_008[0x388];
    u64 m_hPrevModal; // +0x390
};

struct TextImageObj
{
    u8  pad_00[0x34];
    int m_nDrawWidth; // +0x34
    u8  pad_38[0x18];
    u8  m_flags;      // +0x50
};

struct LabelInsetObj : PanelBase
{
    u8            pad_008[0x280];
    TextImageObj* m_pTextImage; // +0x288
    u8            pad_290[0x020];
    int           m_nInsetX;    // +0x2b0
    int           m_nInsetY;    // +0x2b4
};

struct AnalogBarObj : PanelBase
{
    u8      pad_008[0x0d8];
    Color32 m_fgColor; // +0x0e0
};

struct NavComboObj : LabelBase
{
    u8         pad_008[0x770];
    PanelBase* m_pChild778; // +0x778
};

struct PropDesc
{
    u8          pad_00[0x18];
    const char* defaultVal;            // +0x18
    u8          pad_20[0x08];
    int*      (*GetTarget)(void* obj); // +0x28
};

} // namespace W14PanelFwd

using namespace W14PanelFwd;

extern "C"
{
    extern IPanelVGui* g_pVGuiPanel_w14f;
    extern IInput* g_pVGuiInput_w14f;
    extern ISurface* g_pVGuiSurface_w14f;
    extern ISchemeManager* g_pSchemeManager_w14f;

    void w14f_Label_PerformLayout(ButtonStateObj* self);
    void w14f_Panel_ApplySchemeSettings(AnalogBarObj* self);
    void w14f_Combo_Vf11Base(NavComboObj* self, int w);
    void w14f_Combo_SetWidth(NavComboObj* self, int w);
    int w14f_atoi(const char* s);
}

// @decomp va=0x1404c85f0 symbol=W14F_Panel_HasFocus status=matched name=shared_vfunc_4c85f0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool W14F_Panel_HasFocus(PanelBase* self)
{
    u64 focus = g_pVGuiInput_w14f->GetFocus();
    return focus == self->GetVPanel();
}

// @decomp va=0x1404a75d0 symbol=W14F_Panel_RequestFocus status=matched name=shared_vfunc_4a75d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14F_Panel_RequestFocus(PanelBase* self)
{
    ISurface* s = g_pVGuiSurface_w14f;
    s->SetModalPanel(self->GetVPanel(), true);
}

// @decomp va=0x1404be500 symbol=W14F_GuiMessageBox_vf307 status=matched name=vgui::GuiMessageBox::vfunc_307 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14F_GuiMessageBox_vf307(LabelBase* self)
{
    self->Vf9a0();
    IInput* inp = g_pVGuiInput_w14f;
    inp->SetAppModalSurface(self->GetVPanel());
}

// @decomp va=0x14049c660 symbol=W14F_BuildModeNavCombo_vf11 status=matched name=CBuildModeNavCombo::vfunc_11 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14F_BuildModeNavCombo_vf11(NavComboObj* self, int w)
{
    w14f_Combo_Vf11Base(self, w);
    self->Vf458();
    int cw, ch;
    IPanelVGui* p = g_pVGuiPanel_w14f;
    p->GetSize(self->m_pChild778->GetVPanel(), cw, ch);
    w14f_Combo_SetWidth(self, w - cw);
}

// @decomp va=0x1404ce730 symbol=W14F_ProportionalIntProperty_InitFromDefault status=matched name=CProportionalIntProperty::InitFromDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14F_ProportionalIntProperty_InitFromDefault(void* self, PanelBase* panel, PropDesc* prop)
{
    (void)self;
    int* pVal = prop->GetTarget(panel);
    int val = w14f_atoi(prop->defaultVal);
    ISchemeManager* sm = g_pSchemeManager_w14f;
    *pVal = sm->GetProportionalScaledValueEx(panel->GetScheme(), val);
}
