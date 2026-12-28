#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client chat and main menu panel ApplySchemeSettings routines
// ---------------------------------------------------------------------------

struct Color32UI
{
    u8 r, g, b, a;
    Color32UI() {}
    Color32UI(u8 _r, u8 _g, u8 _b, u8 _a) : r(_r), g(_g), b(_b), a(_a) {}
};

class ISchemeUI
{
public:
    virtual void vf00() = 0;
    virtual const char* GetResourceString(const char* pName) = 0; // +0x08
    virtual void vf10() = 0;
    virtual u32 GetFont(const char* fontName, bool proportional) = 0; // +0x18
    virtual void vf20() = 0;
    virtual Color32UI GetColor(const char* colorName, Color32UI defaultColor) = 0; // +0x28
};

class ISchemeManagerUI
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0; virtual void vf28() = 0;
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0;
    virtual int GetProportionalScaledValue(int normalizedValue) = 0; // +0x58
};

class IMatSystemSurfaceUI
{
public:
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
    virtual void DrawSetTextureFile(int id, const char* filename, int hardwareFilter, bool forceReload) = 0; // +0x140
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual int CreateNewTextureID(bool procedural) = 0; // +0x1a0
};

class IEngineClientUI
{
public:
    virtual u8 pad_fn() = 0;
    // placeholder vtable up to +0x9c0
};

struct IEngineClientRawUI
{
    void** vtbl;
};

class IRuiFontMgrUI
{
public:
    virtual void vf000() = 0;
    // FindRuiFont at +0x500 (slot 0xa0)
    virtual u16 FindFontByName(const char* name) = 0;
};

struct IRuiFontMgrRawUI
{
    void** vtbl;
};

class CChatChildPanelUI
{
public:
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
    virtual void SetBgColor(Color32UI col) = 0; // +0x210
    virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0; virtual void vf230() = 0;
    virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void SetMouseInputEnabled(bool b) = 0; // +0x268
    virtual void vf270() = 0;
    virtual void SetKeyBoardInputEnabled(bool b) = 0; // +0x278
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
    virtual void vf460() = 0; virtual void vf468() = 0;
    virtual void SetVisible(bool b) = 0; // +0x470
    virtual void SetEnabled(bool b) = 0; // +0x478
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
    virtual void vf780() = 0; virtual void vf788() = 0;
    virtual void SetContentAlignment(int a) = 0; // +0x790
    virtual void SetTextInset(int x, int y) = 0; // +0x798
    virtual void vf7a0() = 0;
    virtual void SetHistRuiFont(u16 font) = 0;   // +0x7a8
    virtual void SetHistAsianFont(u16 font) = 0; // +0x7b0
    virtual void SetHistFontH(int h) = 0;        // +0x7b8
    virtual void SetHistBoxH(int h) = 0;         // +0x7c0
    virtual void vf7c8() = 0; virtual void vf7d0() = 0;
    virtual void SetPromptRuiFont(u16 font) = 0; // +0x7d8
    virtual void SetPromptFontH(int h) = 0;      // +0x7e0
    virtual void SetPromptBoxH(int h) = 0;       // +0x7e8
    virtual void SetPromptFont(u32 font) = 0;    // +0x7f0
    virtual void vf7f8() = 0; virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0;
    virtual void vf818() = 0; virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0;
    virtual void vf838() = 0; virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0;
    virtual void vf858() = 0; virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0;
    virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0;
    virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0;
    virtual void SetEntryFont(u32 font) = 0;     // +0x8b8
    virtual void SetEntryRuiFont(u16 font) = 0;  // +0x8c0
    virtual void SetEntryAsianFont(u16 font) = 0;// +0x8c8
    virtual void SetEntryFontH(int h) = 0;       // +0x8d0
    virtual void SetEntryBoxH(int h) = 0;        // +0x8d8
    virtual void vf8e0() = 0; virtual void vf8e8() = 0; virtual void vf8f0() = 0; virtual void vf8f8() = 0;
    virtual void vf900() = 0;
    virtual void SetEntryTextColor(Color32UI col) = 0; // +0x908
};

struct CBaseHudChatUI : public CChatChildPanelUI
{
    u8 pad_008[0x2d0];
    u32 m_hFont;                 // +0x2d8
    u16 m_hRuiFont;              // +0x2dc
    u16 m_hRuiAsianFont;         // +0x2de
    int m_nRuiFontHeight;        // +0x2e0
    int m_nRuiBoxHeight;         // +0x2e4
    int m_nAsianBoxHeight;       // +0x2e8
    u8 pad_2ec[4];
    int m_nChatOpen;             // +0x2f0
    u8 pad_2f4[0x0c];
    Color32UI m_FriendlyColor;   // +0x300
    Color32UI m_EnemyColor;      // +0x304
    Color32UI m_NeutralColor;    // +0x308
    Color32UI m_ChatroomColor;   // +0x30c
    u8 pad_310[4];
    Color32UI m_InputBgColor;    // +0x314
    Color32UI m_InputTextColor;  // +0x318
    u8 pad_31c[0x0c];
    CChatChildPanelUI* m_pHistory; // +0x328
};

struct CBaseHudChatInputLineUI : public CChatChildPanelUI
{
    u8 pad_008[0x270];
    CBaseHudChatUI* m_pParent;   // +0x278
    CChatChildPanelUI* m_pPrompt;// +0x280
    CChatChildPanelUI* m_pEntry; // +0x288
};

struct CBaseModPanelUI : public CChatChildPanelUI
{
    u8 pad_008[0x2cd];
    bool m_bSchemeApplied;       // +0x2d5
    u8 pad_2d6[0x12];
    u64 m_pLogoPtr;              // +0x2e8
    u8 pad_2f0[0x14];
    u32 m_hFontDefault;          // +0x304
    u8 pad_308[0x5c];
    int m_nLogoTextureId;        // +0x364
    u8 pad_368[0x40];
    int m_nLogoX;                // +0x3a8
    int m_nLogoY;                // +0x3ac
    int m_nLogoW;                // +0x3b0
    int m_nLogoH;                // +0x3b4
};

extern "C" {
extern IRuiFontMgrRawUI* g_pRuiFontMgrUI;
extern ISchemeManagerUI* g_pVGuiSchemeUI;
extern IMatSystemSurfaceUI* g_pMatSurfaceUI;
extern IEngineClientRawUI* g_pEngineClientUI;
extern void Panel_ApplySchemeSettings_Base(void* self, ISchemeUI* pScheme);
extern int V_atoi_UI(const char* s);
extern void CBaseModPanel_OnLogoLayout(CBaseModPanelUI* self);
}

static inline int GetScaledSchemeInt(ISchemeUI* pScheme, const char* key)
{
    ISchemeManagerUI* pMgr = g_pVGuiSchemeUI;
    return pMgr->GetProportionalScaledValue(V_atoi_UI(pScheme->GetResourceString(key)));
}

static inline u16 FindRuiFontBySchemeKey(ISchemeUI* pScheme, const char* key)
{
    IRuiFontMgrRawUI* pMgr = g_pRuiFontMgrUI;
    typedef u16 (*FindFontFn)(void*, const char*);
    return reinterpret_cast<FindFontFn>(pMgr->vtbl[0x500 / 8])(pMgr, pScheme->GetResourceString(key));
}

// @decomp va=0x1406f23f0 symbol=CBaseHudChatInputLine_ApplySchemeSettings status=cleaned name=CBaseHudChatInputLine::ApplySchemeSettings subsys=client_entities
extern "C" DECOMP_NOINLINE void CBaseHudChatInputLine_ApplySchemeSettings(CBaseHudChatInputLineUI* self, ISchemeUI* pScheme)
{
    Panel_ApplySchemeSettings_Base(self, pScheme);
    self->SetMouseInputEnabled(false);

    self->m_pPrompt->SetPromptFont(self->m_pParent->m_hFont);
    self->m_pPrompt->SetPromptRuiFont(self->m_pParent->m_hRuiFont);
    self->m_pPrompt->SetPromptFontH(self->m_pParent->m_nRuiFontHeight);
    self->m_pPrompt->SetPromptBoxH(self->m_pParent->m_nRuiBoxHeight);
    self->m_pPrompt->SetMouseInputEnabled(true);
    self->m_pPrompt->SetContentAlignment(3);
    self->m_pPrompt->SetTextInset(2, 0);
    self->m_pPrompt->SetVisible(false);

    self->m_pEntry->SetEntryFont(self->m_pParent->m_hFont);
    self->m_pEntry->SetEntryRuiFont(self->m_pParent->m_hRuiFont);
    self->m_pEntry->SetEntryFontH(self->m_pParent->m_nRuiFontHeight);
    self->m_pEntry->SetEntryAsianFont(self->m_pParent->m_hRuiAsianFont);
    self->m_pEntry->SetEntryBoxH(self->m_pParent->m_nRuiBoxHeight);
    self->m_pEntry->SetVisible(true);
    self->m_pEntry->SetBgColor(self->m_pParent->m_InputBgColor);
    self->m_pEntry->SetEntryTextColor(self->m_pParent->m_InputTextColor);
}

