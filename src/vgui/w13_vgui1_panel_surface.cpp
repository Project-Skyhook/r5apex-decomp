#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// VGUI Image draw helpers, Panel/ISurface forwarders, and trivial ApplySchemeSettings
// ---------------------------------------------------------------------------

namespace PanelSurfaceImpl
{

struct Color32
{
    u8 r, g, b, a;
    Color32() {}
    Color32(u8 r_, u8 g_, u8 b_, u8 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct IBorder;

struct IScheme
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual IBorder* GetBorder(const char* name) = 0;       // +0x10
    virtual u32 GetFont(const char* name, bool prop) = 0;   // +0x18
};

struct ISurfaceDraw
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0;
    virtual void DrawSetColor(int r, int g, int b, int a) = 0;             // +0x070
    virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0;
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void DrawSetTextColor(int r, int g, int b, int a) = 0;         // +0x0c8
    virtual void DrawSetTextPos(int x, int y) = 0;                         // +0x0d0
    virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void DrawPrintText(const wchar_t* text, s64 textLen) = 0;      // +0x0f0
    virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0;
    virtual void DrawUnicodeChar(wchar_t wch) = 0;                         // +0x118
};

struct ISurfaceDraw2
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
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void Invalidate(u64 vpanel) = 0;                               // +0x210
    virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0;
    virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0;
    virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0;
    virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual void vf2d8() = 0; virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0;
    virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0;
    virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0;
    virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0;
    virtual void MakePopup(u64 vpanel, bool showTaskbarIcon) = 0;          // +0x380
    virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0;
    virtual void BringToFront() = 0;                                       // +0x3b8
};

struct IPanelVGui
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0;
    virtual void SetSize(u64 vpanel, int w, int h) = 0;                    // +0x058
    virtual void GetSize(u64 vpanel, int& w, int& h) = 0;                  // +0x060
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void GetAbsPos(u64 vpanel, int& x, int& y) = 0;                // +0x098
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void SetVisible(u64 vpanel, bool state) = 0;                   // +0x0f0
    virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0;
    virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
    virtual void SetEnabled(u64 vpanel, bool state) = 0;                   // +0x178
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0;
    virtual void SetMouseInputEnabled(u64 vpanel, bool state) = 0;         // +0x1a8
};

struct IBuildClient
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void Vf018(u64 vpanel) = 0;                                    // +0x18
};

struct PanelBase
{
    virtual u64 GetVPanel() = 0;                                           // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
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
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void SetBgColor(Color32 col) = 0;                              // +0x210
    virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0;
    virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void SetBorder(IBorder* border) = 0;                           // +0x250
};

struct PanelWithFlags : PanelBase
{
    u8            pad_008[0x88];
    IBuildClient* m_p90;          // +0x90
    u32           m_flags98;      // +0x98
    u8            pad_09c[0x44];
    Color32       m_fgColor;      // +0xe0
};

struct ImageBase
{
    u8  pad_00[8];
    int m_nX;     // +0x08
    int m_nY;     // +0x0c
};

struct MenuBarObj : PanelBase
{
    u8  pad_008[0x298];
    int m_nWidth; // +0x2a0
};

struct SmallTextEntryObj : PanelBase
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
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0;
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
    virtual void vf780() = 0; virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0;
    virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0; virtual void vf898() = 0;
    virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0;
    virtual void SetFont(u32 font) = 0; // +0x8b8
};

} // namespace PanelSurfaceImpl

using namespace PanelSurfaceImpl;

extern "C"
{
    extern ISurfaceDraw* g_pSurfaceDraw;
    extern ISurfaceDraw2* g_pSurfaceDraw2;
    extern IPanelVGui* g_pVGuiPanel;
    void ps_panel_base_on_popup(PanelBase* self);
    void ps_textentry_apply_scheme(PanelBase* self, IScheme* pScheme);
    void ps_panel_apply_scheme(PanelBase* self, IScheme* pScheme);
}

// @decomp va=0x1404a8e10 symbol=VGuiImage_DrawPrintText status=cleaned name=vgui::Image::DrawPrintText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiImage_DrawPrintText(ImageBase* self, int x, int y, const wchar_t* text, s64 textLen)
{
    g_pSurfaceDraw->DrawSetTextPos(x + self->m_nX, y + self->m_nY);
    g_pSurfaceDraw->DrawPrintText(text, textLen);
}

// @decomp va=0x1404a8e80 symbol=VGuiImage_DrawPrintChar status=cleaned name=vgui::Image::DrawPrintChar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiImage_DrawPrintChar(ImageBase* self, int x, int y, wchar_t wch)
{
    g_pSurfaceDraw->DrawSetTextPos(x + self->m_nX, y + self->m_nY);
    g_pSurfaceDraw->DrawUnicodeChar(wch);
}

// @decomp va=0x1404a8d70 symbol=VGuiImage_DrawSetTextColor status=cleaned name=vgui::Image::DrawSetTextColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiImage_DrawSetTextColor(ImageBase* self, Color32 col)
{
    (void)self;
    g_pSurfaceDraw->DrawSetTextColor(col.r, col.g, col.b, col.a);
}

// @decomp va=0x1404a8b90 symbol=VGuiImage_DrawSetColor status=cleaned name=vgui::Image::DrawSetColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiImage_DrawSetColor(ImageBase* self, Color32 col)
{
    (void)self;
    g_pSurfaceDraw->DrawSetColor(col.r, col.g, col.b, col.a);
}

// @decomp va=0x1404c8c90 symbol=VGuiPanel_GetWide status=cleaned name=vgui::Panel::GetWide subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int VGuiPanel_GetWide(PanelBase* self)
{
    int w, h;
    IPanelVGui* p = g_pVGuiPanel;
    p->GetSize(self->GetVPanel(), w, h);
    return w;
}

// @decomp va=0x1404c8d40 symbol=VGuiPanel_GetTall status=cleaned name=vgui::Panel::GetTall subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int VGuiPanel_GetTall(PanelBase* self)
{
    int h, w;
    IPanelVGui* p = g_pVGuiPanel;
    p->GetSize(self->GetVPanel(), w, h);
    return h;
}

// @decomp va=0x1404c8210 symbol=VGuiPanel_LocalToScreen status=cleaned name=vgui::Panel::LocalToScreen subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_LocalToScreen(PanelBase* self, int& x, int& y)
{
    int ax, ay;
    IPanelVGui* p = g_pVGuiPanel;
    p->GetAbsPos(self->GetVPanel(), ax, ay);
    x += ax;
    y += ay;
}

// @decomp va=0x1404c8270 symbol=VGuiPanel_ScreenToLocal status=cleaned name=vgui::Panel::ScreenToLocal subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_ScreenToLocal(PanelBase* self, int& x, int& y)
{
    int ax, ay;
    IPanelVGui* p = g_pVGuiPanel;
    p->GetAbsPos(self->GetVPanel(), ax, ay);
    x -= ax;
    y -= ay;
}

// @decomp va=0x1404c3830 symbol=VGuiPanel_GetAbsPos status=cleaned name=vgui::Panel::GetAbsPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_GetAbsPos(PanelBase* self, int& x, int& y)
{
    IPanelVGui* p = g_pVGuiPanel;
    p->GetAbsPos(self->GetVPanel(), x, y);
}

// @decomp va=0x1404c38e0 symbol=VGuiPanel_GetSize status=cleaned name=vgui::Panel::GetSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_GetSize(PanelBase* self, int& w, int& h)
{
    IPanelVGui* p = g_pVGuiPanel;
    p->GetSize(self->GetVPanel(), w, h);
}

// @decomp va=0x1404c3890 symbol=VGuiPanel_SetSize status=cleaned name=vgui::Panel::SetSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_SetSize(PanelBase* self, int w, int h)
{
    IPanelVGui* p = g_pVGuiPanel;
    p->SetSize(self->GetVPanel(), w, h);
}

// @decomp va=0x1404c3700 symbol=VGuiPanel_MakePopup status=cleaned name=vgui::Panel::MakePopup subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_MakePopup(PanelBase* self)
{
    ps_panel_base_on_popup(self);
    ISurfaceDraw2* s = g_pSurfaceDraw2;
    s->MakePopup(self->GetVPanel(), true);
}

// @decomp va=0x1404c3e10 symbol=VGuiPanel_SetVisible status=cleaned name=vgui::Panel::SetVisible subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_SetVisible(PanelBase* self, bool state)
{
    IPanelVGui* p = g_pVGuiPanel;
    p->SetVisible(self->GetVPanel(), state);
}

// @decomp va=0x1404c3f20 symbol=VGuiPanel_SetEnabled status=cleaned name=vgui::Panel::SetEnabled subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_SetEnabled(PanelBase* self, bool state)
{
    IPanelVGui* p = g_pVGuiPanel;
    p->SetEnabled(self->GetVPanel(), state);
}

// @decomp va=0x1404c4080 symbol=VGuiPanel_Repaint status=cleaned name=vgui::Panel::Repaint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_Repaint(PanelWithFlags* self)
{
    self->m_flags98 |= 2;
    ISurfaceDraw2* s = g_pSurfaceDraw2;
    s->Invalidate(self->GetVPanel());
}

// @decomp va=0x1404c4550 symbol=VGuiPanel_Vf18 status=cleaned name=shared_vfunc_4c4550 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_Vf18(PanelWithFlags* self)
{
    self->m_p90->Vf018(self->GetVPanel());
}

// @decomp va=0x140490290 symbol=CSmallTextEntry_ApplySchemeSettings status=cleaned name=CSmallTextEntry::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CSmallTextEntry_ApplySchemeSettings(SmallTextEntryObj* self, IScheme* pScheme)
{
    ps_textentry_apply_scheme(self, pScheme);
    self->SetFont(pScheme->GetFont("DefaultVerySmall", false));
}

// @decomp va=0x14049e510 symbol=VGuiDivider_ApplySchemeSettings status=cleaned name=vgui::Divider::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiDivider_ApplySchemeSettings(PanelBase* self, IScheme* pScheme)
{
    self->SetBorder(pScheme->GetBorder("ButtonDepressedBorder"));
    ps_panel_apply_scheme(self, pScheme);
}

// @decomp va=0x1404ce1e0 symbol=VGuiPanel_SetMouseInputAndBringToFront status=cleaned name=vgui::Panel::SetMouseInputAndBringToFront subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiPanel_SetMouseInputAndBringToFront(PanelBase* self, bool state)
{
    IPanelVGui* p = g_pVGuiPanel;
    p->SetMouseInputEnabled(self->GetVPanel(), state);
    g_pSurfaceDraw2->BringToFront();
}
