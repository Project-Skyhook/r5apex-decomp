#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// VGUI control ApplySchemeSettings implementations (batch 2)
// ---------------------------------------------------------------------------

namespace W8ApplyScheme2
{

struct Color32
{
    u8 _color[4];
    Color32() {}
    Color32(u8 r, u8 g, u8 b, u8 a)
    {
        _color[0] = r; _color[1] = g; _color[2] = b; _color[3] = a;
    }
    Color32& operator=(const Color32& o)
    {
        *reinterpret_cast<u32*>(_color) = *reinterpret_cast<const u32*>(o._color);
        return *this;
    }
};

struct IBorder;

struct IScheme
{
    virtual void vf000() = 0;
    virtual const char* GetResourceString(const char* name) = 0;      // +0x08
    virtual IBorder* GetBorder(const char* name) = 0;                 // +0x10
    virtual u32 GetFont(const char* name, bool prop) = 0;             // +0x18
    virtual void vf020() = 0;
    virtual Color32 GetColor(const char* name, Color32 defColor) = 0; // +0x28
};

struct IVGuiPanel
{
    void** vtbl;
    void SetCursorPriority(void* vp, int prio)
    {
        reinterpret_cast<void(*)(void*, void*, int)>(vtbl[0x1c8 / 8])(this, vp, prio);
    }
};

struct ChildObj
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual void vf010() = 0;
    virtual void vf018() = 0;
    virtual void vf020() = 0;
    virtual void SetFgColor(Color32 c) = 0; // +0x28
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0; virtual void vf068() = 0;
    virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0;
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void SetFont(u32 font) = 0;     // +0x130
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;                                                            // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0; virtual void vf020() = 0;
    virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0; virtual void vf0d0() = 0;
    virtual bool IsProportional() = 0;                                                        // +0x0d8
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void SetBgColor(Color32 c) = 0;                                                   // +0x210
    virtual void SetFgColor(Color32 c) = 0;                                                   // +0x218
    virtual void SetCursor(int c) = 0;                                                        // +0x220
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void InvalidateLayout(bool a, bool b) = 0;                                        // +0x240
    virtual void vf248() = 0;
    virtual void SetBorder(IBorder* b) = 0;                                                   // +0x250
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0;
    virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0;
    virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual void vf2d8() = 0;
    virtual Color32 GetSchemeColorDef(const char* name, Color32 def, IScheme* pScheme) = 0;   // +0x2e0
    virtual Color32 GetSchemeColor(const char* name, IScheme* pScheme) = 0;                   // +0x2e8
    virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0;
    virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0;
    virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0;
    virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0;
    virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0; virtual void vf3c8() = 0;
    virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0;
    virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0; virtual void vf428() = 0;
    virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0;
    virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0;
    virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0;
    virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0;
    virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0;
    virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0;
    virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0;
    virtual void vf5b0() = 0; virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0;
    virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0; virtual void vf608() = 0;
    virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0; virtual void vf648() = 0;
    virtual void vf650() = 0; virtual void vf658() = 0; virtual void vf660() = 0; virtual void vf668() = 0;
    virtual void vf670() = 0; virtual void vf678() = 0; virtual void vf680() = 0; virtual void vf688() = 0;
    virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0; virtual void vf6a8() = 0;
    virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0; virtual void vf6c8() = 0;
    virtual void vf6d0() = 0; virtual void vf6d8() = 0; virtual void vf6e0() = 0; virtual void vf6e8() = 0;
    virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0; virtual void vf708() = 0;
    virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0; virtual void vf728() = 0;
    virtual void vf730() = 0; virtual void vf738() = 0; virtual void vf740() = 0; virtual void vf748() = 0;
    virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0; virtual void vf768() = 0;
    virtual void vf770() = 0; virtual void vf778() = 0; virtual void vf780() = 0; virtual void vf788() = 0;
    virtual void SetTextImageAlign(int a) = 0;                                                // +0x790
    virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0;
    virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0;
    virtual void vf7d8() = 0;
    virtual void SetListFont(u32 font) = 0;                                                   // +0x7e0
    virtual void vf7e8() = 0;
    virtual void SetFont(u32 font) = 0;                                                       // +0x7f0
    virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0;
    virtual void vf838() = 0; virtual void vf840() = 0;
    virtual void UpdateButtonState() = 0;                                                     // +0x848
    virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0;
    virtual void vf870() = 0; virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0;
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual void vf8b0() = 0; virtual void vf8b8() = 0;
    virtual void SetItemFont(u32 font) = 0;                                                   // +0x8c0
};

struct SectionHeaderOwner
{
    u8  pad_00[0x378];
    u32 m_hFont; // +0x378
};

struct SectionHeaderObj : PanelBase
{
    u8                  pad_008[0x0dc];
    Color32             m_bgColor;      // +0x0e4
    u8                  pad_0e8[0x238];
    Color32             m_dividerColor; // +0x320
    u32                 pad_324;
    SectionHeaderOwner* m_pOwner;       // +0x328
};

struct ListViewPanelObj : PanelBase
{
    u8      pad_008[0x2e4];
    u32     m_hFont;    // +0x2ec
    Color32 m_fgColor;  // +0x2f0
    Color32 m_selFg;    // +0x2f4
};

struct PanelListPanelObj : PanelBase
{
    u8      pad_008[0x0dc];
    Color32 m_bgColor; // +0x0e4
};

struct SliderObj : PanelBase
{
    u8        pad_008[0x0d8];
    Color32   m_fgColor;      // +0x0e0
    u8        pad_0e4[0x1cc];
    IBorder*  m_pBorderDef;   // +0x2b0
    IBorder*  m_pBorderDep;   // +0x2b8
    u64       pad_2c0;
    ChildObj* m_pLeftLabel;   // +0x2c8
    ChildObj* m_pRightLabel;  // +0x2d0
    Color32   m_textColor;    // +0x2d8
    Color32   m_trackColor;   // +0x2dc
    Color32   m_disFg1;       // +0x2e0
    Color32   m_disFg2;       // +0x2e4
};

struct ListPanelObj : PanelBase
{
    u8         pad_008[0x350];
    ChildObj*  m_pTextImage;  // +0x358
    u8         pad_360[0x008];
    PanelBase* m_pHeader;     // +0x368
    u8         pad_370[0x015];
    u8         m_flags385;    // +0x385
    u8         pad_386[0x046];
    float      m_flMaxScroll; // +0x3cc
    float      m_flDeadZone;  // +0x3d0
    u8         pad_3d4[0x008];
    Color32    m_textColor;   // +0x3dc
    Color32    m_disText;     // +0x3e0
    Color32    m_selText;     // +0x3e4
    Color32    m_disSelText;  // +0x3e8
    Color32    m_selBg;       // +0x3ec
    Color32    m_mouseOverBg; // +0x3f0
    u8         pad_3f4[0x00c];
    ChildObj*  m_pEmptyInfo;  // +0x400
};

} // namespace W8ApplyScheme2

using namespace W8ApplyScheme2;

extern "C"
{
    extern IVGuiPanel* g_pVGuiPanel_w8a2;

    void w8a2_panel_apply_scheme(PanelBase* self, IScheme* pScheme);
    void w8a2_label_apply_scheme(PanelBase* self, IScheme* pScheme);
    void w8a2_button_apply_scheme(PanelBase* self, IScheme* pScheme);
    int w8a2_atoi(const char* s);
    double w8a2_atof(const char* s);
}

// @decomp va=0x1404b97d0 symbol=W8_ListViewPanel_ApplyScheme status=cleaned name=vgui::ListViewPanel::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_ListViewPanel_ApplyScheme(ListViewPanelObj* self, IScheme* pScheme)
{
    w8a2_panel_apply_scheme(self, pScheme);
    self->SetBgColor(self->GetSchemeColor("ListPanel.BgColor", pScheme));
    self->SetBorder(pScheme->GetBorder("ButtonDepressedBorder"));
    self->m_fgColor = self->GetSchemeColor("ListPanel.TextColor", pScheme);
    self->m_selFg = self->GetSchemeColorDef("ListPanel.SelectedTextColor", self->m_fgColor, pScheme);
    u32 font = pScheme->GetFont("Default", self->IsProportional());
    self->m_hFont = font;
    self->SetListFont(font);
}

// @decomp va=0x1404d7390 symbol=W8_PanelListPanel_ApplyScheme status=cleaned name=vgui::PanelListPanel::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_PanelListPanel_ApplyScheme(PanelListPanelObj* self, IScheme* pScheme)
{
    w8a2_panel_apply_scheme(self, pScheme);
    self->SetBorder(pScheme->GetBorder("ButtonDepressedBorder"));
    self->SetBgColor(self->GetSchemeColorDef("ListPanel.BgColor", self->m_bgColor, pScheme));
}

// @decomp va=0x14050bc90 symbol=W8_URLLabel_ApplyScheme status=cleaned name=vgui::URLLabel::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_URLLabel_ApplyScheme(PanelBase* self, IScheme* pScheme)
{
    self->SetFont(pScheme->GetFont("DefaultUnderline", self->IsProportional()));
    w8a2_label_apply_scheme(self, pScheme);
    self->SetCursor(14);
}

// @decomp va=0x1404ae500 symbol=W8_ColumnButton_ApplyScheme status=cleaned name=vgui::ColumnButton::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_ColumnButton_ApplyScheme(PanelBase* self, IScheme* pScheme)
{
    w8a2_button_apply_scheme(self, pScheme);
    self->SetTextImageAlign(3);
    self->SetFont(pScheme->GetFont("DefaultSmall", self->IsProportional()));
}

// @decomp va=0x1404ece20 symbol=W8_Slider_ApplyScheme status=cleaned name=vgui::Slider::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_Slider_ApplyScheme(SliderObj* self, IScheme* pScheme)
{
    w8a2_panel_apply_scheme(self, pScheme);
    self->SetFgColor(self->GetSchemeColor("Slider.NobColor", pScheme));
    self->m_textColor = pScheme->GetColor("Slider.TextColor", self->m_fgColor);
    self->m_trackColor = pScheme->GetColor("Slider.TrackColor", self->m_fgColor);
    self->m_disFg1 = pScheme->GetColor("Slider.DisabledTextColor1", self->m_fgColor);
    self->m_disFg2 = pScheme->GetColor("Slider.DisabledTextColor2", self->m_fgColor);
    self->m_pBorderDef = pScheme->GetBorder("ButtonBorder");
    self->m_pBorderDep = pScheme->GetBorder("ButtonDepressedBorder");
    if (self->m_pLeftLabel)
        self->m_pLeftLabel->SetFont(pScheme->GetFont("DefaultVerySmall", self->IsProportional()));
    if (self->m_pRightLabel)
        self->m_pRightLabel->SetFont(pScheme->GetFont("DefaultVerySmall", self->IsProportional()));
}

