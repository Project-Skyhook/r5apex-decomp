#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// VGUI font metrics, property serializers, panel paint and layout utilities
// ---------------------------------------------------------------------------

namespace W8VguiJ01
{

struct IVGuiPanel
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual void SetPos(void* vp, int x, int y) = 0;         // +0x10
    virtual void GetPos(void* vp, int& x, int& y) = 0;       // +0x18
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0;
    virtual void SetSize(void* vp, int w, int h) = 0;        // +0x58
    virtual void GetSize(void* vp, int& w, int& h) = 0;      // +0x60
};

struct ISurface
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0;
    virtual void DrawSetColorInt(u32 color) = 0;             // +0x68
    virtual void DrawSetColor(int r, int g, int b, int a) = 0; // +0x70
    virtual void vf078() = 0;
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0; // +0x80
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0;
    virtual void GetScreenSize(int& w, int& h) = 0;          // +0xa8
    virtual void GetProportionalBase(int& w, int& h) = 0;    // +0xb0
    virtual void GetWorkspaceBounds(int& w, int& h) = 0;     // +0xb8
};

struct IInput
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0;
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void* GetAppModalSurface() = 0;                  // +0xa8
    virtual void SetAppModalSurface(void* vp) = 0;           // +0xb0
};

struct IVGuiSystem
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0;
    virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0;
    virtual void PostMessageAnim(void* target, void* msg, float delay) = 0; // +0xb8
};

struct IScheme
{
    virtual void vf000() = 0;
    virtual const char* GetResourceString(const char* name) = 0; // +0x08
    virtual void vf010() = 0;
    virtual u32 GetFont(const char* name, bool prop) = 0;        // +0x18
};

struct ISchemeManager
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual IScheme* GetIScheme(u32 hScheme) = 0;                // +0x48
    virtual void vf050() = 0;
    virtual int GetProportionalScaledValue(int val) = 0;         // +0x58
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual int GetProportionalScaledValueEx(u32 scheme, int val) = 0; // +0x78
    virtual int GetProportionalNormalizedValueEx(u32 scheme, int val) = 0; // +0x80
    virtual void vf088() = 0;
    virtual ISurface* GetSurface() = 0;                          // +0x90
};

struct Color32 { u8 r, g, b, a; };

struct PanelBase
{
    virtual void* GetVPanel() = 0;                           // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0;
    virtual u32 GetScheme() = 0;                             // +0x0d0
    virtual bool IsProportional() = 0;                       // +0x0d8
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0;
    virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0;
    virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0;
    virtual bool IsVisible() = 0;                            // +0x138
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void SetCommand(const char* cmd) = 0;            // +0x1b0
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0;
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0;
    virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void Repaint(int a, int b) = 0;                  // +0x240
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
    virtual void vf770() = 0; virtual void vf778() = 0;
    virtual void AddMenuItem(PanelBase* item) = 0;           // +0x780
    virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0;
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0;
    virtual void vf7b8() = 0; virtual void vf7c0() = 0; virtual void vf7c8() = 0;
    virtual void vf7d0() = 0;
    virtual void SetKeyBinding(u16 sym) = 0;                 // +0x7d8
    virtual void SetKeyModifiers(int mods) = 0;              // +0x7e0
    virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0;
    virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0;
    virtual void vf848() = 0;
    virtual void OnActivate() = 0;                           // +0x850
    virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0;
    virtual void vf870() = 0;
    virtual void OnModalSetup() = 0;                         // +0x878
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0;
    virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0;
    virtual void vf8b0() = 0; virtual void vf8b8() = 0; virtual void vf8c0() = 0;
    virtual void vf8c8() = 0; virtual void vf8d0() = 0; virtual void vf8d8() = 0;
    virtual void vf8e0() = 0; virtual void vf8e8() = 0; virtual void vf8f0() = 0;
    virtual void vf8f8() = 0; virtual void vf900() = 0; virtual void vf908() = 0;
    virtual void vf910() = 0; virtual void vf918() = 0; virtual void vf920() = 0;
    virtual void vf928() = 0; virtual void vf930() = 0; virtual void vf938() = 0;
    virtual void vf940() = 0; virtual void vf948() = 0; virtual void vf950() = 0;
    virtual void vf958() = 0; virtual void vf960() = 0; virtual void vf968() = 0;
    virtual void vf970() = 0; virtual void vf978() = 0; virtual void vf980() = 0;
    virtual void SetDefaultColor(u32 fg, u32 bg) = 0;        // +0x988
    virtual void SetArmedColor(u32 fg, u32 bg) = 0;          // +0x990
    virtual void SetDepressedColor(u32 fg, u32 bg) = 0;      // +0x998
    virtual void vf9a0() = 0; virtual void vf9a8() = 0; virtual void vf9b0() = 0;
    virtual void vf9b8() = 0; virtual void vf9c0() = 0; virtual void vf9c8() = 0;
    virtual void vf9d0() = 0;
    virtual void SetItemName(const char* name) = 0;          // +0x9d8

    inline void GetSizeV(int& w, int& h);
};

struct ColorPanel : PanelBase
{
    u8  pad_008[0x0d8];
    u32 m_fgColor; // +0x0e0
    u32 m_bgColor; // +0x0e4
};

struct ModalPanel : PanelBase
{
    u8    pad_008[0x388];
    void* m_pPrevModal; // +0x390
};

struct MenuHolder : PanelBase
{
    u8  pad_008[0x588];
    u16 m_sym;   // +0x590
    u16 pad_592;
    int m_nMods; // +0x594
};

struct FrameButtonObj : PanelBase
{
    u8  pad_008[0x478];
    u32 m_disFg;  // +0x480
    u32 m_disBg;  // +0x484
    u32 m_enFg;   // +0x488
    u32 m_enBg;   // +0x48c
    u8  m_bActive;// +0x490
};

struct PropertyDesc
{
    const char* m_pszName;
    u8          pad_08[0x20];
    void* (*GetDataPtr)(PanelBase*);
};

struct KVNode
{
    u8  pad_00[0x18];
    int m_iValue;    // +0x18
    u8  pad_1c[0x0c];
    u8  m_iDataType; // +0x28
};

struct KVNodeFloat
{
    u8    pad_00[0x18];
    float m_flValue;   // +0x18
    u8    pad_1c[0x0c];
    u8    m_iDataType; // +0x28
};

struct ModeObj
{
    u8  pad_00[0x6c];
    int m_nMode; // +0x6c
};

struct BitmapGlyph
{
    u8  pad_00[0x08];
    s16 m_a; // +0x08
    s16 m_b; // +0x0a
    s16 m_c; // +0x0c
};

struct BitmapFontData
{
    u8           pad_00[0x08];
    u8*          m_pCharMap; // +0x08
    BitmapGlyph* m_pGlyphs;  // +0x10
    u8           pad_18[0x08];
};

struct BitmapFontObj
{
    u8    pad_00[0xc50];
    int   m_nFontIdx; // +0xc50
    float m_flScale;  // +0xc54
};

struct ListViewObj : PanelBase
{
    u8         pad_008[0x278];
    PanelBase* m_pHeader;  // +0x280
    u8         pad_288[0x060];
    int        m_nRowH;    // +0x2e8
};

} // namespace W8VguiJ01

using namespace W8VguiJ01;

extern "C"
{
    extern IVGuiPanel* g_pVGuiPanel_w8j1;
    extern ISurface* g_pSurface_w8j1;
    extern IInput* g_pInput_w8j1;
    extern IVGuiSystem* g_pVGui_w8j1;
    extern ISchemeManager* g_pSchemeMgr_w8j1;
    extern ModeObj* g_pMode_w8j1;
    extern BitmapFontData* g_pBitmapFonts_w8j1;
    extern const char g_szEmpty_w8j1[];

    void w8j1_set_menu_kv(PanelBase* item, void* kv);
    int w8j1_kv_get_int(void* kv, const char* name, int def);
    void* w8j1_kv_find_key(void* kv, const char* name, bool bCreate);
    const char* w8j1_kv_get_str(void* kv, const char* name, const char* def);
}

inline void PanelBase::GetSizeV(int& w, int& h)
{
    IVGuiPanel* pV = g_pVGuiPanel_w8j1;
    pV->GetSize(GetVPanel(), w, h);
}

// Configures a menu item's name, command, keyvalues, and key binding before adding it to the menu.
// @decomp va=0x14050ce40 symbol=W8_Menu_AddItemHelper status=cleaned name=vgui::Menu::AddMenuItemInternal subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_Menu_AddItemHelper(MenuHolder* self, PanelBase* item, const char* name, const char* cmd, void* kv)
{
    item->SetItemName(name);
    item->SetCommand(cmd);
    w8j1_set_menu_kv(item, kv);
    item->SetKeyBinding(self->m_sym);
    item->SetKeyModifiers(self->m_nMods);
    self->AddMenuItem(item);
}

// @decomp va=0x14050c050 symbol=W8_MenuSeparator_Paint status=cleaned name=vgui::MenuSeparator::Paint subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_MenuSeparator_Paint(ColorPanel* self)
{
    int w, h;
    self->GetSizeV(w, h);
    g_pSurface_w8j1->DrawSetColorInt(self->m_fgColor);
    g_pSurface_w8j1->DrawFilledRect(4, 1, w - 1, 2);
}

// @decomp va=0x1404ce6b0 symbol=W8_PropInt_SetData status=cleaned name=CProportionalIntProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_PropInt_SetData(void* self, PanelBase* pPanel, void* kv, PropertyDesc* desc)
{
    int* pOut = reinterpret_cast<int*>(desc->GetDataPtr(pPanel));
    int v = w8j1_kv_get_int(kv, desc->m_pszName, 0);
    ISchemeManager* pSM = g_pSchemeMgr_w8j1;
    *pOut = pSM->GetProportionalScaledValueEx(pPanel->GetScheme(), v);
}

// @decomp va=0x1404ce3a0 symbol=W8_PropFloat_GetData status=cleaned name=CProportionalFloatProperty::GetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_PropFloat_GetData(void* self, PanelBase* pPanel, void* kv, PropertyDesc* desc)
{
    float* pIn = reinterpret_cast<float*>(desc->GetDataPtr(pPanel));
    ISchemeManager* pSM = g_pSchemeMgr_w8j1;
    float v = static_cast<float>(pSM->GetProportionalNormalizedValueEx(pPanel->GetScheme(), static_cast<int>(*pIn)));
    KVNodeFloat* pKey = static_cast<KVNodeFloat*>(w8j1_kv_find_key(kv, desc->m_pszName, true));
    if (pKey)
    {
        pKey->m_flValue = v;
        pKey->m_iDataType = 3;
    }
}

// @decomp va=0x1404cef50 symbol=W8_HFont_SetData status=cleaned name=CHFontProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_HFont_SetData(void* self, PanelBase* pPanel, void* kv, PropertyDesc* desc)
{
    ISchemeManager* pSM = g_pSchemeMgr_w8j1;
    IScheme* pScheme = pSM->GetIScheme(pPanel->GetScheme());
    if (!pScheme)
        return;
    u32* pOut = reinterpret_cast<u32*>(desc->GetDataPtr(pPanel));
    const char* name = w8j1_kv_get_str(kv, desc->m_pszName, g_szEmpty_w8j1);
    *pOut = pScheme->GetFont(name, pPanel->IsProportional());
}

// @decomp va=0x1404d7ee0 symbol=W8_ContinuousProgressBar_PaintBg status=cleaned name=vgui::ContinuousProgressBar::PaintBackground subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_ContinuousProgressBar_PaintBg(ColorPanel* self)
{
    int w, h;
    self->GetSizeV(w, h);
    g_pSurface_w8j1->DrawSetColorInt(self->m_bgColor);
    g_pSurface_w8j1->DrawFilledRect(0, 0, w, h);
}

// @decomp va=0x1404a33a0 symbol=W8_FrameButton_SetActive status=cleaned name=vgui::FrameButton::SetActive subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W8_FrameButton_SetActive(FrameButtonObj* self, bool bActive)
{
    self->m_bActive = bActive ? 1 : 0;
    if (!bActive)
    {
        self->SetDefaultColor(self->m_disFg, self->m_disBg);
        self->SetArmedColor(self->m_disFg, self->m_disBg);
        self->SetDepressedColor(self->m_disFg, self->m_disBg);
    }
    else
    {
        self->SetDefaultColor(self->m_enFg, self->m_enBg);
        self->SetArmedColor(self->m_enFg, self->m_enBg);
        self->SetDepressedColor(self->m_enFg, self->m_enBg);
    }
}

// @decomp va=0x140523620 symbol=W8_CSchemeMgr_GetPropNormValue status=cleaned name=CSchemeManager::GetProportionalNormalizedValue subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int W8_CSchemeMgr_GetPropNormValue(ISchemeManager* self, int scaledValue)
{
    int baseW, baseH, screenW, screenH;
    if (g_pMode_w8j1->m_nMode != 0)
        self->GetSurface()->GetProportionalBase(baseW, baseH);
    else
        self->GetSurface()->GetScreenSize(baseW, baseH);
    int denom = baseH;
    self->GetSurface()->GetWorkspaceBounds(screenW, screenH);
    return static_cast<int>((static_cast<float>(screenH) / static_cast<float>(denom)) * static_cast<float>(scaledValue));
}

// @decomp va=0x1405236d0 symbol=W8_CSchemeMgr_GetPropScaledFloat status=cleaned name=CSchemeManager::GetProportionalScaledValueFloat subsys=vgui_and_input
extern "C" DECOMP_NOINLINE float W8_CSchemeMgr_GetPropScaledFloat(ISchemeManager* self, float value)
{
    int baseW, baseH, screenW, screenH;
    if (g_pMode_w8j1->m_nMode != 0)
        self->GetSurface()->GetProportionalBase(baseW, baseH);
    else
        self->GetSurface()->GetScreenSize(baseW, baseH);
    int numer = baseH;
    self->GetSurface()->GetWorkspaceBounds(screenW, screenH);
    return (static_cast<float>(numer) / static_cast<float>(screenH)) * value;
}

// @decomp va=0x1404ba480 symbol=W8_ListViewPanel_GetRowsPerPage status=cleaned name=vgui::ListViewPanel::GetRowsPerPage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int W8_ListViewPanel_GetRowsPerPage(ListViewObj* self)
{
    int w, h;
    self->GetSizeV(w, h);
    if (self->m_pHeader->IsVisible())
    {
        int hw, hh;
        self->m_pHeader->GetSizeV(hw, hh);
        return (h - hh) / self->m_nRowH;
    }
    return h / self->m_nRowH;
}
