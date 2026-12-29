// VGUI control ApplySchemeSettings and SectionedListPanel layout implementations.

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// vgui::MenuItem::ApplySchemeSettings
// ---------------------------------------------------------------------------

namespace W8MenuItem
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

struct IScheme
{
    virtual void vf000() = 0;
    virtual const char* GetResourceString(const char* name) = 0; // +0x08
    virtual void vf010() = 0;
    virtual u32 GetFont(const char* name, bool prop) = 0;        // +0x18
};

struct TextImage
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual void GetContentSize(int& w, int& h) = 0;             // +0x10
    virtual void vf018() = 0;
    virtual void SetSize(int w, int h) = 0;                      // +0x20
    virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void SetFont(u32 font) = 0;                          // +0x130
};

struct MenuPanel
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
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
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
    virtual void InvalidateLayout() = 0;                         // +0x458
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;                               // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0; virtual void vf020() = 0;
    virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0; virtual void vf0d0() = 0;
    virtual bool IsProportional() = 0;                           // +0x0d8
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0;
    virtual MenuPanel* GetParentMenu() = 0;                      // +0x170
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0;
    virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0;
    virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0;
    virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0;
    virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual void vf2d8() = 0;
    virtual Color32 GetSchemeColorDef(const char* name, Color32 def, IScheme* pScheme) = 0; // +0x2e0
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0;
    virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0; virtual void vf320() = 0;
    virtual void vf328() = 0; virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0;
    virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0; virtual void vf380() = 0;
    virtual void vf388() = 0; virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0;
    virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0; virtual void vf3e0() = 0;
    virtual void vf3e8() = 0; virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0; virtual void vf440() = 0;
    virtual void vf448() = 0; virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0; virtual void vf4a0() = 0;
    virtual void vf4a8() = 0; virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0;
    virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0; virtual void vf500() = 0;
    virtual void vf508() = 0; virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0;
    virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0; virtual void vf560() = 0;
    virtual void vf568() = 0; virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0;
    virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0; virtual void vf5c0() = 0;
    virtual void vf5c8() = 0; virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0;
    virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0;
    virtual void vf628() = 0; virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0;
    virtual void vf648() = 0; virtual void vf650() = 0; virtual void vf658() = 0; virtual void vf660() = 0;
    virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0; virtual void vf680() = 0;
    virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0;
    virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0;
    virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0; virtual void vf6e0() = 0;
    virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0;
    virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0;
    virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0; virtual void vf740() = 0;
    virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0;
    virtual void vf768() = 0; virtual void vf770() = 0; virtual void vf778() = 0; virtual void vf780() = 0;
    virtual void vf788() = 0; virtual void vf790() = 0;
    virtual void SetTextInset(int xInset, int yInset) = 0;       // +0x798
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void SetImagePreOffset(TextImage* pImg, int off) = 0; // +0x818
    virtual void vf820() = 0;
    virtual void SetImageAtIndex(int idx, TextImage* pImg, int off) = 0; // +0x828
    virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0;
    virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0;
    virtual void vf870() = 0; virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0;
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0; virtual void vf8c8() = 0;
    virtual void vf8d0() = 0; virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0;
    virtual void vf8f0() = 0; virtual void vf8f8() = 0; virtual void vf900() = 0; virtual void vf908() = 0;
    virtual void vf910() = 0; virtual void vf918() = 0; virtual void vf920() = 0; virtual void vf928() = 0;
    virtual void vf930() = 0; virtual void vf938() = 0; virtual void vf940() = 0; virtual void vf948() = 0;
    virtual void vf950() = 0; virtual void vf958() = 0; virtual void vf960() = 0; virtual void vf968() = 0;
    virtual void vf970() = 0; virtual void vf978() = 0; virtual void vf980() = 0;
    virtual void SetDefaultColor(Color32 fg, Color32 bg) = 0;    // +0x988
    virtual void SetArmedColor(Color32 fg, Color32 bg) = 0;      // +0x990
    virtual void SetDepressedColor(Color32 fg, Color32 bg) = 0;  // +0x998
};

struct MenuItemObj : PanelBase
{
    u8         pad_008[0x0d8];
    Color32    m_fgColor;      // +0x0e0
    Color32    m_bgColor;      // +0x0e4
    u8         pad_0e8[0x390];
    u8         m_bCheckable;   // +0x478
    u8         pad_479[0x007];
    TextImage* m_pCascade;     // +0x480
    TextImage* m_pCheckImg;    // +0x488
    u8         pad_490[0x008];
    TextImage* m_pKeyImg;      // +0x498
};

struct MenuObj
{
    u8 pad_00[0x350];
    u8 m_flags; // +0x350
};

} // namespace W8MenuItem

namespace W8MenuItem {

extern "C"
{
    void w8mi_button_apply_scheme(PanelBase* self, IScheme* pScheme);
    int w8mi_atoi(const char* s);
    void w8mi_menu_invalidate(MenuPanel* menu);
}

// @decomp va=0x1404bd4f0 symbol=W8_MenuItem_ApplySchemeSettings status=cleaned name=vgui::MenuItem::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_MenuItem_ApplySchemeSettings(MenuItemObj* self, IScheme* pScheme)
{
    w8mi_button_apply_scheme(self, pScheme);
    {
        Color32 fg = self->m_fgColor;
        self->SetDefaultColor(
            self->GetSchemeColorDef("Menu.TextColor", fg, pScheme),
            self->GetSchemeColorDef("Menu.BgColor", self->m_bgColor, pScheme));
    }
    {
        Color32 fg = self->m_fgColor;
        self->SetArmedColor(
            self->GetSchemeColorDef("Menu.ArmedTextColor", fg, pScheme),
            self->GetSchemeColorDef("Menu.ArmedBgColor", self->m_bgColor, pScheme));
    }
    {
        Color32 fg = self->m_fgColor;
        self->SetDepressedColor(
            self->GetSchemeColorDef("Menu.ArmedTextColor", fg, pScheme),
            self->GetSchemeColorDef("Menu.ArmedBgColor", self->m_bgColor, pScheme));
    }
    self->SetTextInset(w8mi_atoi(pScheme->GetResourceString("Menu.TextInset")), 0);

    if (self->m_pCascade)
    {
        self->m_pCascade->SetFont(pScheme->GetFont("Marlett", self->IsProportional()));
        int w, h;
        TextImage* pImg = self->m_pCascade;
        pImg->GetContentSize(w, h);
        pImg->SetSize(w, h);
        self->SetImagePreOffset(self->m_pCascade, 0);
    }
    else if (self->m_bCheckable)
    {
        self->m_pCheckImg->SetFont(pScheme->GetFont("Marlett", self->IsProportional()));
        self->SetImageAtIndex(0, self->m_pCheckImg, 6);
        int w, h;
        TextImage* pImg = self->m_pCheckImg;
        pImg->GetContentSize(w, h);
        pImg->SetSize(w, h);
    }

    if (self->m_pKeyImg)
    {
        self->m_pKeyImg->SetFont(pScheme->GetFont("Default", self->IsProportional()));
        int w, h;
        TextImage* pImg = self->m_pKeyImg;
        pImg->GetContentSize(w, h);
        pImg->SetSize(w, h);
    }

    MenuPanel* pParent = self->GetParentMenu();
    if (pParent)
    {
        reinterpret_cast<MenuObj*>(pParent)->m_flags |= 4;
        w8mi_menu_invalidate(pParent);
        pParent->InvalidateLayout();
    }
}
} // namespace W8MenuItem

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// vgui::SectionedListPanel::PerformLayout
// ---------------------------------------------------------------------------

namespace W8SecList
{

struct IVGuiPanel
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual void SetPos(void* vpanel, int x, int y) = 0;         // +0x10
    virtual void GetPos(void* vpanel, int& x, int& y) = 0;       // +0x18
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0;
    virtual void SetSize(void* vpanel, int w, int h) = 0;        // +0x58
    virtual void GetSize(void* vpanel, int& w, int& h) = 0;      // +0x60
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;                               // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0;
    virtual void MoveToFront() = 0;                              // +0x028
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0;
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0;
    virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0;
    virtual void SetVisible(bool bVisible) = 0;                  // +0x130
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0;
    virtual void MoveToFrontBar() = 0;                           // +0x208
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void Repaint(int a, int b) = 0;                      // +0x240
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0;
    virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0;
    virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0;
    virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual void vf2d8() = 0; virtual void vf2e0() = 0; virtual void vf2e8() = 0;
    virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0;
    virtual void vf308() = 0; virtual void vf310() = 0; virtual void vf318() = 0;
    virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0;
    virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0;
    virtual void vf350() = 0; virtual void vf358() = 0; virtual void vf360() = 0;
    virtual void vf368() = 0; virtual void vf370() = 0; virtual void vf378() = 0;
    virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0;
    virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0;
    virtual void vf3b0() = 0; virtual void vf3b8() = 0; virtual void vf3c0() = 0;
    virtual void vf3c8() = 0; virtual void vf3d0() = 0; virtual void vf3d8() = 0;
    virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0;
    virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0;
    virtual void vf410() = 0; virtual void vf418() = 0; virtual void vf420() = 0;
    virtual void vf428() = 0; virtual void vf430() = 0; virtual void vf438() = 0;
    virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void vf470() = 0; virtual void vf478() = 0; virtual void vf480() = 0;
    virtual void vf488() = 0; virtual void vf490() = 0; virtual void vf498() = 0;
    virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0;
    virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0;
    virtual void vf4d0() = 0; virtual void vf4d8() = 0; virtual void vf4e0() = 0;
    virtual void vf4e8() = 0; virtual void vf4f0() = 0; virtual void vf4f8() = 0;
    virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0;
    virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0;
    virtual void vf530() = 0; virtual void vf538() = 0; virtual void vf540() = 0;
    virtual void vf548() = 0; virtual void vf550() = 0; virtual void vf558() = 0;
    virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0;
    virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0;
    virtual void vf590() = 0; virtual void vf598() = 0; virtual void vf5a0() = 0;
    virtual void vf5a8() = 0; virtual void vf5b0() = 0; virtual void vf5b8() = 0;
    virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0;
    virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0;
    virtual void vf5f0() = 0; virtual void vf5f8() = 0; virtual void vf600() = 0;
    virtual void vf608() = 0; virtual void vf610() = 0; virtual void vf618() = 0;
    virtual void vf620() = 0; virtual void vf628() = 0; virtual void vf630() = 0;
    virtual void vf638() = 0; virtual void vf640() = 0; virtual void vf648() = 0;
    virtual void vf650() = 0; virtual void vf658() = 0; virtual void vf660() = 0;
    virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0;
    virtual void vf680() = 0; virtual void vf688() = 0; virtual void vf690() = 0;
    virtual void vf698() = 0; virtual void vf6a0() = 0; virtual void vf6a8() = 0;
    virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0;
    virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0;
    virtual void vf6e0() = 0; virtual void vf6e8() = 0; virtual void vf6f0() = 0;
    virtual void vf6f8() = 0; virtual void vf700() = 0; virtual void vf708() = 0;
    virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0;
    virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0;
    virtual void vf740() = 0; virtual void vf748() = 0; virtual void vf750() = 0;
    virtual void vf758() = 0; virtual void vf760() = 0; virtual void vf768() = 0;
    virtual void vf770() = 0;
    virtual void SetValue(int val) = 0;                          // +0x778
    virtual void vf780() = 0;
    virtual void SetRange(int minVal, int maxVal) = 0;           // +0x788
    virtual void vf790() = 0;
    virtual void SetRangeWindow(int window) = 0;                 // +0x798

    void GetPosViaVGui(int& x, int& y);
    void SetPosViaVGui(int x, int y);
    void GetSizeViaVGui(int& w, int& h);
    void SetSizeViaVGui(int w, int h);
    void GetPosDiscard() { int x, y; GetPosViaVGui(x, y); }
    int GetWide() { int w, h; GetSizeViaVGui(w, h); return w; }
};

struct SectionedListObj : PanelBase
{
    u8         pad_008[0x350];
    int        m_nContentHeight; // +0x358
    u32        pad_35c;
    PanelBase* m_pScrollBar;     // +0x360
    u8         pad_368[0x009];
    u8         m_bNeedsRebuild;  // +0x371
    u8         m_bVerticalBar;   // +0x372
};

} // namespace W8SecList

namespace W8SecList {

extern "C"
{
    extern IVGuiPanel* g_pVGuiPanel_w8sl;
    void w8sl_rebuild(SectionedListObj* self);
    void w8sl_panel_perform_layout(PanelBase* self);
    void w8sl_layout_rows(SectionedListObj* self, int* pOutHeight);
}

inline void PanelBase::GetPosViaVGui(int& x, int& y)
{
    IVGuiPanel* pVGui = g_pVGuiPanel_w8sl;
    pVGui->GetPos(GetVPanel(), x, y);
}

inline void PanelBase::SetPosViaVGui(int x, int y)
{
    IVGuiPanel* pVGui = g_pVGuiPanel_w8sl;
    pVGui->SetPos(GetVPanel(), x, y);
}

inline void PanelBase::GetSizeViaVGui(int& w, int& h)
{
    IVGuiPanel* pVGui = g_pVGuiPanel_w8sl;
    pVGui->GetSize(GetVPanel(), w, h);
}

inline void PanelBase::SetSizeViaVGui(int w, int h)
{
    IVGuiPanel* pVGui = g_pVGuiPanel_w8sl;
    pVGui->SetSize(GetVPanel(), w, h);
}

// @decomp va=0x1404e8920 symbol=W8_SectionedListPanel_PerformLayout status=cleaned name=vgui::SectionedListPanel::PerformLayout subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_SectionedListPanel_PerformLayout(SectionedListObj* self)
{
    if (self->m_bNeedsRebuild)
    {
        w8sl_rebuild(self);
        self->m_bNeedsRebuild = 0;
    }
    w8sl_panel_perform_layout(self);
    w8sl_layout_rows(self, &self->m_nContentHeight);

    int x, y;
    self->GetPosViaVGui(x, y);
    int w, h;
    self->GetSizeViaVGui(w, h);

    if (self->m_nContentHeight > h && self->m_bVerticalBar)
    {
        self->m_pScrollBar->SetVisible(true);
        self->m_pScrollBar->MoveToFrontBar();
        int sw1, sh1;
        self->m_pScrollBar->GetSizeViaVGui(sw1, sh1);
        self->m_pScrollBar->SetPosViaVGui(w - sw1 - 2, 0);
        int sw2, sh2;
        self->m_pScrollBar->GetSizeViaVGui(sw2, sh2);
        self->m_pScrollBar->SetSizeViaVGui(sw2, h - 2);
        self->m_pScrollBar->SetRangeWindow(h);
        self->m_pScrollBar->SetRange(0, self->m_nContentHeight);
        self->m_pScrollBar->Repaint(0, 0);
        self->m_pScrollBar->MoveToFront();
        w8sl_layout_rows(self, &self->m_nContentHeight);
    }
    else
    {
        self->m_pScrollBar->SetValue(0);
        self->m_pScrollBar->SetVisible(false);
    }
}
} // namespace W8SecList

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// VGUI control ApplySchemeSettings implementations
// ---------------------------------------------------------------------------

namespace W8ApplyScheme
{

struct Color32
{
    u8 _color[4];
    Color32() {}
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
    virtual const char* GetResourceString(const char* name) = 0; // +0x08
    virtual IBorder* GetBorder(const char* name) = 0;            // +0x10
    virtual u32 GetFont(const char* name, bool prop) = 0;        // +0x18
};

struct PanelBase
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0;
    virtual bool IsProportional() = 0;                                                         // +0x0d8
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
    virtual void SetBgColor(Color32 col) = 0;                                                  // +0x210
    virtual void SetFgColor(Color32 col) = 0;                                                  // +0x218
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual Color32 GetSchemeColorDef(const char* name, Color32 def, IScheme* pScheme) = 0;    // +0x2e0
    virtual Color32 GetSchemeColor(const char* name, IScheme* pScheme) = 0;                    // +0x2e8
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
    virtual void SetImageAlign(int a) = 0;                                                     // +0x790
    virtual void SetContentAlignment(int a, bool b) = 0;                                       // +0x798
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void SetText(const char* text) = 0;                                                // +0x7d0
    virtual void vf7d8() = 0;
    virtual void SetFontHeight(int h) = 0;                                                     // +0x7e0
    virtual void vf7e8() = 0;
    virtual void SetFont(u32 font) = 0;                                                        // +0x7f0
    virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0;
    virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0;
    virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0;
    virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0;
    virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0;
    virtual void SetSubFont(u32 font) = 0;                                                     // +0x8b8
    virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0; virtual void vf8d8() = 0;
    virtual void vf8e0() = 0; virtual void vf8e8() = 0; virtual void vf8f0() = 0; virtual void vf8f8() = 0;
    virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0; virtual void vf918() = 0;
    virtual void vf920() = 0; virtual void vf928() = 0; virtual void vf930() = 0; virtual void vf938() = 0;
    virtual void vf940() = 0; virtual void vf948() = 0; virtual void vf950() = 0; virtual void vf958() = 0;
    virtual void vf960() = 0; virtual void vf968() = 0; virtual void vf970() = 0; virtual void vf978() = 0;
    virtual void vf980() = 0;
    virtual void SetDefaultColor(Color32 fg, Color32 bg) = 0;                                  // +0x988
    virtual void SetArmedColor(Color32 fg, Color32 bg) = 0;                                    // +0x990
    virtual void SetDepressedColor(Color32 fg, Color32 bg) = 0;                                // +0x998
    virtual void vf9a0() = 0; virtual void vf9a8() = 0; virtual void vf9b0() = 0; virtual void vf9b8() = 0;
    virtual void SetDefaultBorder(IBorder* b) = 0;                                             // +0x9c0
    virtual void SetDepressedBorder(IBorder* b) = 0;                                           // +0x9c8
    virtual void SetKeyFocusBorder(IBorder* b) = 0;                                            // +0x9d0
};

struct ComboBoxButtonObj : PanelBase
{
    u8      pad_008[0x460];
    Color32 m_disabledBg; // +0x468
};

struct ListViewItemObj : PanelBase
{
    u8      pad_008[0x0dc];
    Color32 m_bgColor;    // +0x0e4
#pragma pack(push, 1)
    u8      pad_0e8[0x233];
    Color32 m_c31b;       // +0x31b
    Color32 m_c31f;       // +0x31f
    Color32 m_c323;       // +0x323
    Color32 m_c327;       // +0x327
    Color32 m_c32b;       // +0x32b
    Color32 m_c32f;       // +0x32f
#pragma pack(pop)
};

struct BuildModeDialogObj : PanelBase
{
    u8         pad_008[0x3d0];
    PanelBase* m_p3d8; // +0x3d8
    u8         pad_3e0[0x018];
    PanelBase* m_p3f8; // +0x3f8
    PanelBase* m_p400; // +0x400
    PanelBase* m_p408; // +0x408
    PanelBase* m_p410; // +0x410
    PanelBase* m_p418; // +0x418
    PanelBase* m_p420; // +0x420
    u8         pad_428[0x008];
    PanelBase* m_p430; // +0x430
    u8         pad_438[0x120];
    PanelBase* m_p558; // +0x558
    PanelBase* m_p560; // +0x560
    PanelBase* m_p568; // +0x568
    PanelBase* m_p570; // +0x570
};

} // namespace W8ApplyScheme

namespace W8ApplyScheme {

extern "C"
{
    void w8as_button_apply_scheme(PanelBase* self, IScheme* pScheme);
    void w8as_label_apply_scheme(PanelBase* self, IScheme* pScheme);
    void w8as_frame_apply_scheme(PanelBase* self, IScheme* pScheme);
    void w8as_listview_item_update(ListViewItemObj* self);
}

// @decomp va=0x14049b0f0 symbol=W8_ComboBoxButton_ApplyScheme status=cleaned name=vgui::ComboBoxButton::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_ComboBoxButton_ApplyScheme(ComboBoxButtonObj* self, IScheme* pScheme)
{
    w8as_button_apply_scheme(self, pScheme);
    u32 font = pScheme->GetFont("Marlett", self->IsProportional());
    if (!font)
        font = pScheme->GetFont("Default", self->IsProportional());
    self->SetFont(font);
    self->SetImageAlign(3);
    self->SetContentAlignment(3, false);
    self->SetDefaultBorder(pScheme->GetBorder("ScrollBarButtonBorder"));
    self->SetDefaultColor(
        self->GetSchemeColor("ComboBoxButton.ArrowColor", pScheme),
        self->GetSchemeColor("ComboBoxButton.BgColor", pScheme));
    self->SetArmedColor(
        self->GetSchemeColor("ComboBoxButton.ArmedArrowColor", pScheme),
        self->GetSchemeColor("ComboBoxButton.BgColor", pScheme));
    self->SetDepressedColor(
        self->GetSchemeColor("ComboBoxButton.ArmedArrowColor", pScheme),
        self->GetSchemeColor("ComboBoxButton.BgColor", pScheme));
    self->m_disabledBg = self->GetSchemeColor("ComboBoxButton.DisabledBgColor", pScheme);
}

// @decomp va=0x1404e3660 symbol=W8_ScrollBarButton_ApplyScheme status=cleaned name=vgui::ScrollBarButton::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_ScrollBarButton_ApplyScheme(PanelBase* self, IScheme* pScheme)
{
    w8as_button_apply_scheme(self, pScheme);
    self->SetFont(pScheme->GetFont("Marlett", self->IsProportional()));
    self->SetText("MarlettOSFont");
    self->SetFontHeight(18);
    IBorder* pBorder = pScheme->GetBorder("ScrollBarButtonBorder");
    self->SetDefaultBorder(pBorder);
    self->SetKeyFocusBorder(pBorder);
    self->SetDepressedBorder(pScheme->GetBorder("ScrollBarButtonDepressedBorder"));
    self->SetDefaultColor(
        self->GetSchemeColor("ScrollBarButton.FgColor", pScheme),
        self->GetSchemeColor("ScrollBarButton.BgColor", pScheme));
    self->SetArmedColor(
        self->GetSchemeColor("ScrollBarButton.ArmedFgColor", pScheme),
        self->GetSchemeColor("ScrollBarButton.ArmedBgColor", pScheme));
    self->SetDepressedColor(
        self->GetSchemeColor("ScrollBarButton.DepressedFgColor", pScheme),
        self->GetSchemeColor("ScrollBarButton.DepressedBgColor", pScheme));
}

// @decomp va=0x1404b7ab0 symbol=W8_ListViewItem_ApplyScheme status=cleaned name=vgui::ListViewItem::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_ListViewItem_ApplyScheme(ListViewItemObj* self, IScheme* pScheme)
{
    w8as_label_apply_scheme(self, pScheme);
    self->m_c327 = self->GetSchemeColor("ListPanel.SelectedTextColor", pScheme);
    self->m_c32b = self->GetSchemeColor("ListPanel.SelectedBgColor", pScheme);
    self->m_c31b = self->GetSchemeColor("ListPanel.TextColor", pScheme);
    self->m_c31f = self->GetSchemeColor("ListPanel.SelectedTextColor", pScheme);
    self->m_c323 = self->GetSchemeColorDef("ListPanel.BgColor", self->m_bgColor, pScheme);
    self->m_c323 = self->GetSchemeColorDef("ListPanel.TextBgColor", self->m_c323, pScheme);
    self->m_c32f = self->GetSchemeColor("ListPanel.SelectedOutOfFocusBgColor", pScheme);
    self->SetBgColor(self->m_c323);
    self->SetFgColor(self->m_c31b);
    w8as_listview_item_update(self);
}

// @decomp va=0x140493180 symbol=W8_BuildModeDialog_ApplyScheme status=cleaned name=vgui::BuildModeDialog::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_BuildModeDialog_ApplyScheme(BuildModeDialogObj* self, IScheme* pScheme)
{
    w8as_frame_apply_scheme(self, pScheme);
    u32 font = pScheme->GetFont("DefaultVerySmall", false);
    self->m_p3d8->SetFont(font);
    self->m_p418->SetFont(font);
    self->m_p408->SetFont(font);
    self->m_p3f8->SetFont(font);
    self->m_p400->SetFont(font);
    self->m_p430->SetSubFont(font);
    self->m_p558->SetSubFont(font);
    self->m_p560->SetSubFont(font);
    self->m_p410->SetFont(font);
    self->m_p420->SetFont(font);
    self->m_p570->SetFont(font);
    self->m_p568->SetFont(font);
}
} // namespace W8ApplyScheme

// ---------------------------------------------------------------------------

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

namespace W8ApplyScheme2 {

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
} // namespace W8ApplyScheme2

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Straight-line VGUI FrameButton, RadioImage, and animation color helpers
// ---------------------------------------------------------------------------

namespace W8VguiStraight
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
    virtual void vf008() = 0;
    virtual IBorder* GetBorder(const char* name) = 0;             // +0x10
    virtual u32 GetFont(const char* name, bool prop) = 0;         // +0x18
};

struct PanelBase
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
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0;
    virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0;
    virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0; virtual void vf2b8() = 0;
    virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0; virtual void vf2d8() = 0;
    virtual Color32 GetSchemeColorDef(const char* name, Color32 def, IScheme* pScheme) = 0; // +0x2e0
    virtual Color32 GetSchemeColor(const char* name, IScheme* pScheme) = 0;                 // +0x2e8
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
    virtual void vf790() = 0; virtual void vf798() = 0; virtual void vf7a0() = 0; virtual void vf7a8() = 0;
    virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0; virtual void vf7e8() = 0;
    virtual void vf7f0() = 0; virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0;
    virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0;
    virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0;
    virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0;
    virtual void vf870() = 0; virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0;
    virtual void vf890() = 0; virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0; virtual void vf8c8() = 0;
    virtual void vf8d0() = 0; virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0;
    virtual void vf8f0() = 0; virtual void vf8f8() = 0; virtual void vf900() = 0; virtual void vf908() = 0;
    virtual void vf910() = 0; virtual void vf918() = 0; virtual void vf920() = 0; virtual void vf928() = 0;
    virtual void vf930() = 0; virtual void vf938() = 0; virtual void vf940() = 0; virtual void vf948() = 0;
    virtual void vf950() = 0; virtual void vf958() = 0; virtual void vf960() = 0; virtual void vf968() = 0;
    virtual void vf970() = 0; virtual void vf978() = 0; virtual void vf980() = 0; virtual void vf988() = 0;
    virtual void vf990() = 0; virtual void vf998() = 0; virtual void vf9a0() = 0; virtual void vf9a8() = 0;
    virtual void vf9b0() = 0; virtual void vf9b8() = 0; virtual void vf9c0() = 0; virtual void vf9c8() = 0;
    virtual void vf9d0() = 0; virtual void vf9d8() = 0; virtual void vf9e0() = 0; virtual void vf9e8() = 0;
    virtual void vf9f0() = 0; virtual void vf9f8() = 0; virtual void vfa00() = 0;
    virtual void SetDepressed(bool b) = 0;                                                  // +0xa08
};

struct FrameButtonObj : PanelBase
{
    u8       pad_008[0x460];
    IBorder* m_pBorderDef;      // +0x468
    IBorder* m_pBorderDep;      // +0x470
    IBorder* m_pBorderDisabled; // +0x478
    Color32  m_fgColor;         // +0x480
    Color32  m_bgColor;         // +0x484
    Color32  m_disFg;           // +0x488
    Color32  m_disBg;           // +0x48c
    bool     m_bEnabled;        // +0x490
};

struct RadioImageObj
{
    u8         pad_00[0x20];
    PanelBase* m_pParent;   // +0x20
    Color32    m_border1;   // +0x28
    Color32    m_border2;   // +0x2c
    Color32    m_checkCol;  // +0x30
    Color32    m_bgCol;     // +0x34
    u32        m_hFont;     // +0x38
};

struct AnimCmdColor
{
    u16   unk;       // +0x00
    u16   sym;       // +0x02
    float vals[4];   // +0x04..+0x13
    int   interp;    // +0x14
    float interpArg; // +0x18
    float delay;     // +0x1c
    float duration;  // +0x20
    u32   pad_24;
    u32   pad_28;
};

} // namespace W8VguiStraight

namespace W8VguiStraight {

extern "C"
{
    extern u8 g_AnimSymMap_w8vs[];

    void w8vs_button_apply_scheme(PanelBase* self, IScheme* pScheme);
    u16* w8vs_sym_lookup(void* map, const char** name);
    void w8vs_anim_cancel(void* anim, void* panel, u16 sym, u16 flags);
    void w8vs_anim_submit(void* anim, void* panel, int type, AnimCmdColor* cmd);
}

// @decomp va=0x1404a3260 symbol=W8_FrameButton_ApplyScheme status=cleaned name=vgui::FrameButton::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_FrameButton_ApplyScheme(FrameButtonObj* self, IScheme* pScheme)
{
    w8vs_button_apply_scheme(self, pScheme);
    self->m_fgColor = self->GetSchemeColor("FrameTitleButton.FgColor", pScheme);
    self->m_bgColor = self->GetSchemeColor("FrameTitleButton.BgColor", pScheme);
    self->m_disFg = self->GetSchemeColor("FrameTitleButton.DisabledFgColor", pScheme);
    self->m_disBg = self->GetSchemeColor("FrameTitleButton.DisabledBgColor", pScheme);
    self->m_pBorderDef = pScheme->GetBorder("TitleButtonBorder");
    self->m_pBorderDep = pScheme->GetBorder("TitleButtonDepressedBorder");
    self->m_pBorderDisabled = pScheme->GetBorder("TitleButtonDisabledBorder");
    self->SetDepressed(self->m_bEnabled);
}

// @decomp va=0x1404d8bd0 symbol=W8_RadioImage_ApplyScheme status=cleaned name=vgui::RadioImage::ApplySchemeSettings subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_RadioImage_ApplyScheme(RadioImageObj* self, IScheme* pScheme, bool bProp)
{
    self->m_bgCol = self->m_pParent->GetSchemeColorDef("CheckButton.BgColor", Color32(150, 150, 150, 0), pScheme);
    self->m_border1 = self->m_pParent->GetSchemeColorDef("CheckButton.Border1", Color32(20, 20, 20, 0), pScheme);
    self->m_border2 = self->m_pParent->GetSchemeColorDef("CheckButton.Border2", Color32(90, 90, 90, 0), pScheme);
    self->m_checkCol = self->m_pParent->GetSchemeColorDef("CheckButton.Check", Color32(20, 20, 20, 0), pScheme);
    self->m_hFont = pScheme->GetFont("Marlett", bProp);
}
} // namespace W8VguiStraight