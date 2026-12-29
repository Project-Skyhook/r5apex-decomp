// Client HUD, VGUI panel, chat scheme, menu, and UI helper methods.
#include "tier0/platform.h"
#include <stdint.h>
#include <string.h>

// ===========================================================================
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

// ===========================================================================
// Small client entity list helpers and C_TriggerCylinderHeavy callback.

namespace ClientVideoListHelpers
{

struct Elem130
{
    virtual void V0() = 0;
    void* vtbl_pad[0x25];
    virtual void SetActive(bool b) = 0;   // +0x130
    virtual bool IsActive() = 0;          // +0x138
};

struct ElemObj
{
    void** vtbl;
    u8 pad08[0x468];
    s32 m_iTeam; // +0x470
};

struct ElemList
{
    ElemObj** m_pMemory; // +0x00
    u8 pad08[0x10];
    s32 m_nCount;        // +0x18
};

extern "C" ElemList g_ElemList_1647B4FA8;
extern "C" void VideoElem_Call_140751680(ElemObj*, bool);
extern "C" void VideoElem_Format_140752100(void*, char*);
extern "C" u8 g_bVideoLoop_1414152CD;
extern "C" u8 g_bVideoFlag_14B37D938;
extern "C" f32 g_flVideoSleep_14B37D93C;
extern "C" u64 g_pVideoCheck_141740D20;
extern "C" s32 g_nVideoTick_141717B8C;
extern "C" void* g_pObj_14140B348;
extern "C" void* g_pObj_14140B300;
extern "C" void* g_pObj_14140B348_2;
extern "C" void* g_pObj_14140B358;
extern "C" void* g_pObj_141414FE0;
extern "C" void* g_pObj_1401199E8;
extern "C" s32 g_nVideoMode_14B5B9660;
extern "C" void VideoFn_14095B480(char*);
extern "C" void VideoFn_140956660(s32);
extern "C" void VideoFn_1401C8320(void*, s64);
extern "C" void* g_pVideoCB_14171FF88;
extern "C" void* g_pVideoVM_1414151D0;
extern "C" void VideoCall_141055BF0(void*, void*, void*, void*, void*, void*);
extern "C" void VideoFn_14020BE30();
extern "C" void VideoFn_1402FE5F0();
extern "C" void VideoFn_140229A90();
extern "C" void (*g_pfnSleep_14B2968C8)(u32);

struct GlobalVars
{
    u8 pad00[0x10];
    f32 curtime;
};
extern "C" GlobalVars* g_pGlobals_14171F488;
extern "C" void TriggerCyl_Base_14061B960(void* self);

struct TriggerCylinderSub
{
    void** vtbl;
};

struct TriggerCylinder
{
    u8 pad00[0xf0];
    u32 m_pos[3];          // +0xf0..+0xfb
    u8 pad_fc[0x66c];
    u8 m_bFlag768;         // +0x768
    u8 pad_769[0x283];
    u32 m_prevPos[3];      // +0x9ec..+0x9f7
    f32 m_flLastTime;      // +0x9f8
    u8 pad_9fc[0xc];
    s32 m_nStateA08;       // +0xa08
    u8 pad_a0c[4];
    u8 m_bStateA10;        // +0xa10
    u8 pad_a11[0x83];
    s32 m_nTypeA94;        // +0xa94
    u8 pad_a98[4];
    f32 m_flTimeA9C;       // +0xa9c
    f32 m_flTimeAA0;       // +0xaa0
};

} // namespace ClientVideoListHelpers
namespace ClientVideoListHelpers
{

extern "C" {

// @decomp va=0x1407506b0 symbol=VideoElemList_Deactivate status=cleaned name=VideoElemList::Deactivate subsys=client_entities
DECOMP_NOINLINE void VideoElemList_Deactivate(s32 team)
{
    typedef void (*Fn)(ElemObj*, bool);
    for (s32 i = g_ElemList_1647B4FA8.m_nCount - 1; i >= 0; --i)
    {
        ElemObj* p = g_ElemList_1647B4FA8.m_pMemory[i];
        if (!p)
            continue;
        if (p->m_iTeam == team || p->m_iTeam == 0 || team == 0)
            reinterpret_cast<Fn>(p->vtbl[0x130 / 8])(p, false);
    }
}

// @decomp va=0x140750710 symbol=VideoElemList_Activate status=cleaned name=VideoElemList::Activate subsys=client_entities
DECOMP_NOINLINE void VideoElemList_Activate(s32 team)
{
    typedef void (*Fn)(ElemObj*, bool);
    for (s32 i = g_ElemList_1647B4FA8.m_nCount - 1; i >= 0; --i)
    {
        ElemObj* p = g_ElemList_1647B4FA8.m_pMemory[i];
        if (!p)
            continue;
        if (p->m_iTeam == team || p->m_iTeam == 0 || team == 0)
            reinterpret_cast<Fn>(p->vtbl[0x130 / 8])(p, true);
    }
}

// @decomp va=0x140752ab0 symbol=VideoElemList_AnyActive status=cleaned name=VideoElemList::AnyActive subsys=client_entities
DECOMP_NOINLINE bool VideoElemList_AnyActive()
{
    typedef bool (*Fn)(ElemObj*);
    for (s32 i = 0; i < g_ElemList_1647B4FA8.m_nCount; ++i)
    {
        ElemObj* p = g_ElemList_1647B4FA8.m_pMemory[i];
        if (p && reinterpret_cast<Fn>(p->vtbl[0x138 / 8])(p))
            return true;
    }
    return false;
}

// @decomp va=0x1407504e0 symbol=VideoElemList_Invoke status=cleaned name=VideoElemList::Invoke subsys=client_entities
DECOMP_NOINLINE void VideoElemList_Invoke(s32 team)
{
    for (s32 i = g_ElemList_1647B4FA8.m_nCount - 1; i >= 0; --i)
    {
        ElemObj* p = g_ElemList_1647B4FA8.m_pMemory[i];
        if (!p)
            continue;
        if (p->m_iTeam == team || p->m_iTeam == 0 || team == 0)
            VideoElem_Call_140751680(p, true);
    }
}

// @decomp va=0x140752b20 symbol=VideoElemList_FindByPath status=cleaned name=VideoElemList::FindByPath subsys=client_entities
DECOMP_NOINLINE bool VideoElemList_FindByPath(void* ctx)
{
    char path[260];
    VideoElem_Format_140752100(ctx, path);
    for (s32 i = 0; i < g_ElemList_1647B4FA8.m_nCount; ++i)
    {
        u8* p = reinterpret_cast<u8*>(g_ElemList_1647B4FA8.m_pMemory[i]);
        if (!p)
            continue;
        if (*reinterpret_cast<u16*>(p + 0x2d4) == 0xffff)
            continue;
        if (*reinterpret_cast<u64*>(p + 0x2d8) == 0)
            continue;
        const char* a = reinterpret_cast<const char*>(p + 0x308);
        const char* b = path;
        s64 rem = 260;
        bool eq = true;
        while (rem-- > 0)
        {
            u8 c = static_cast<u8>(*a);
            if (c != static_cast<u8>(*b))
            {
                eq = false;
                break;
            }
            if (c == 0)
                break;
            ++a;
            ++b;
        }
        if (eq)
            return true;
    }
    return false;
}

// @decomp va=0x140752830 symbol=VideoThreadProc status=cleaned name=VideoThreadProc subsys=client_entities
DECOMP_NOINLINE u32 VideoThreadProc(void*)
{
    typedef void (*FnF)(void*, f32);
    typedef void (*FnV)(void*);
    if (g_bVideoLoop_1414152CD)
    {
        do
        {
            reinterpret_cast<FnF>((*reinterpret_cast<void***>(g_pObj_14140B348))[0x220 / 8])(g_pObj_14140B348, g_flVideoSleep_14B37D93C);
            if (g_pVideoCheck_141740D20)
            {
                ++g_nVideoTick_141717B8C;
                if (g_bVideoFlag_14B37D938)
                    VideoFn_14020BE30();
            }
            reinterpret_cast<FnV>((*reinterpret_cast<void***>(g_pObj_14140B300))[0x40 / 8])(g_pObj_14140B300);
            VideoFn_1402FE5F0();
            reinterpret_cast<FnV>((*reinterpret_cast<void***>(g_pObj_14140B348_2))[0x258 / 8])(g_pObj_14140B348_2);
            VideoFn_140229A90();
            reinterpret_cast<FnV>((*reinterpret_cast<void***>(g_pObj_14140B348_2))[0x228 / 8])(g_pObj_14140B348_2);
            g_pfnSleep_14B2968C8(16);
        } while (g_bVideoLoop_1414152CD);
    }
    return 0;
}

} // extern "C"
} // namespace ClientVideoListHelpers

// ===========================================================================
namespace GameUIDisconnect
{

struct UIPanel
{
    u8  pad[0x46c];
    s32 m_nState;       // +0x46c
    u8  pad470[7];
    u8  m_bActive;      // +0x477
};

struct IKeyValuesSystem
{
    virtual void* Unused0() = 0;
    virtual void* AllocKeyValuesMemory(s32 size) = 0;
    virtual void* Unused2() = 0;
    virtual void* Unused3() = 0;
    virtual void* Unused4() = 0;
    virtual void* Unused5() = 0;
    virtual void* Unused6() = 0;
    virtual void* Unused7() = 0;
    virtual void* Unused8() = 0;
    virtual void* Unused9() = 0;
    virtual s32 GetSymbolForStringCaseSensitive(s32* pHCaseInsensitive, const char* name, bool bCreate) = 0;
};

struct KVEvent
{
    u32   m_iKeyName;    // +0x00
    u32   m_pad04;       // +0x04
    void* m_pSub;        // +0x08
    void* m_pPeer;       // +0x10
    void* m_pChain;      // +0x18
    u8    m_pad20[8];    // +0x20
    s32   m_iDataType;   // +0x28
    u8    m_pad2c[4];    // +0x2c
    void* m_p30;         // +0x30
    void* m_p38;         // +0x38
    void* m_p40;         // +0x40
    void* m_p48;         // +0x48
};

static_assert(sizeof(KVEvent) == 0x50, "KVEvent size");

struct CGameUI
{
    void OnDisconnect_OLD(void*, void*);
    void OnDisconnect_V26(void*);
};

} // namespace GameUIDisconnect

namespace GameUIDisconnect
{

extern "C"
{
    extern s32 g_nPanelCount_1647B4FD0;
    extern UIPanel** g_ppPanels_1647B4FB8;
    extern const char* g_pszDisconnectSound_1417200E8;
    extern void* g_pSoundSystem_14D4151F0;
    extern void* g_pGameUIRoot_14D4DCFB0;
    extern void* g_pKeyValuesSystem_141F105C0;
    extern void* g_pMatchFramework_14D40B3C0;

    void EmitSound_141055BF0(void* pSys, const char* pszSound, s32 a, s32 b, void* c, void* d);
}

static FORCEINLINE void OnDisconnectHelper(CGameUI* self)
{
    (void)self;
    for (s32 i = g_nPanelCount_1647B4FD0 - 1; i >= 0; --i)
    {
        UIPanel* p = g_ppPanels_1647B4FB8[i];
        if (p && p->m_bActive)
        {
            typedef void (*CloseFn)(UIPanel*, bool);
            CloseFn fn = (*(CloseFn**)p)[0x130 / 8];
            fn(p, false);
            p->m_nState = 1;
            const char* pszSound = g_pszDisconnectSound_1417200E8;
            if (pszSound)
            {
                EmitSound_141055BF0(g_pSoundSystem_14D4151F0, pszSound, 0, 0, nullptr, nullptr);
            }
        }
    }
    if (g_pGameUIRoot_14D4DCFB0)
    {
        IKeyValuesSystem* kvSys = (IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0;
        KVEvent* kv = (KVEvent*)kvSys->AllocKeyValuesMemory(0x50);
        if (kv)
        {
            kv->m_iKeyName &= 0xff000000;
            *((u8*)kv + 3) = 0;
            kv->m_iDataType = 0;
            kv->m_p38 = nullptr;
            kv->m_p30 = nullptr;
            kv->m_p40 = nullptr;
            kv->m_pSub = nullptr;
            kv->m_pPeer = nullptr;
            kv->m_pChain = nullptr;
            s32 hCase = -1;
            s32 sym = kvSys->GetSymbolForStringCaseSensitive(&hCase, "DisconnectedFromGame", true);
            kv->m_iKeyName = (kv->m_iKeyName & 0xff000000) | (hCase & 0x00ffffff);
            *((u8*)kv + 3) = (u8)sym;
            *(u16*)((u8*)kv + 0x2a) = (u16)(sym >> 8);
        }
        else
        {
            kv = nullptr;
        }
        typedef void (*PostMsgFn)(void*, void*, void*, s32, float);
        void* pMF = g_pMatchFramework_14D40B3C0;
        PostMsgFn fn = (*(PostMsgFn**)pMF)[0xb8 / 8];
        fn(pMF, g_pGameUIRoot_14D4DCFB0, kv, 0, 0.0f);
    }
}

// @decomp va=0x140923200 symbol=?OnDisconnect_OLD@CGameUI@GameUIDisconnect@@QEAAXPEAX0@Z status=cleaned name=CGameUI::OnDisconnectFromServer_OLD subsys=client_entities
DECOMP_NOINLINE void CGameUI::OnDisconnect_OLD(void*, void*)
{
    OnDisconnectHelper(this);
}

// @decomp va=0x1409240a0 symbol=?OnDisconnect_V26@CGameUI@GameUIDisconnect@@QEAAXPEAX@Z status=cleaned name=CGameUI::OnDisconnectFromServer subsys=client_entities
DECOMP_NOINLINE void CGameUI::OnDisconnect_V26(void*)
{
    OnDisconnectHelper(this);
}
} // namespace GameUIDisconnect

// ===========================================================================
extern "C"
{
    void LogDiff_140907930(void* a, void* b, void* c, const char* fmt, ...);
    void LogVal_140908670(void* a, void* b, void* c, s32 mode, const char* fmt, ...);

    extern void* g_pKeyValuesSystem_141F105C0;
}

namespace ClientColorAndGridList
{

struct Color4 { u8 r, g, b, a; };

// @decomp va=0x1409084d0 symbol=?DescribeColor@ClientColorAndGridList@@YAXPEAX00HPEBUColor4@1@1@Z status=cleaned name=DescribeColor subsys=client_entities
DECOMP_NOINLINE void DescribeColor(void* a, void* b, void* c, s32 same, const Color4* net, const Color4* pred)
{
    if (!same)
    {
        LogDiff_140907930(a, b, c,
            "color differs (net %d %d %d %d pred %d %d %d %d)\n",
            net->r, net->g, net->b, net->a,
            pred->r, pred->g, pred->b, pred->a);
    }
    LogVal_140908670(a, b, c, same, "color (%d %d %d %d)\n", net->r, net->g, net->b, net->a);
}

struct IKeyValuesSystem
{
    virtual void* Unused0() = 0;
    virtual void* AllocKeyValuesMemory(s32 size) = 0;
    virtual void* Unused2() = 0;
    virtual void* Unused3() = 0;
    virtual void* Unused4() = 0;
    virtual void* Unused5() = 0;
    virtual void* Unused6() = 0;
    virtual void* Unused7() = 0;
    virtual void* Unused8() = 0;
    virtual void* Unused9() = 0;
    virtual s32 GetSymbolForStringCaseSensitive(s32* pHCaseInsensitive, const char* name, bool bCreate) = 0;
};

struct KVEvent
{
    u32   m_iKeyName;
    u32   m_pad04;
    void* m_pSub;
    void* m_pPeer;
    void* m_pChain;
    u8    m_pad20[8];
    s32   m_iDataType;
    u8    m_pad2c[4];
    void* m_p30;
    void* m_p38;
    void* m_p40;
    void* m_p48;
};

struct GridButtonListPanel
{
    void OnSelectionChanged();
};

// @decomp va=0x14092fd20 symbol=?OnSelectionChanged@GridButtonListPanel@ClientColorAndGridList@@QEAAXXZ status=cleaned name=GridButtonListPanel::OnSelectionChanged subsys=client_entities
DECOMP_NOINLINE void GridButtonListPanel::OnSelectionChanged()
{
    IKeyValuesSystem* kvSys = (IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0;
    KVEvent* kv = (KVEvent*)kvSys->AllocKeyValuesMemory(0x50);
    if (kv)
    {
        kv->m_iKeyName &= 0xff000000u;
        *((u8*)kv + 3) = 0;
        kv->m_iDataType = 0;
        kv->m_p38 = nullptr;
        kv->m_p30 = nullptr;
        kv->m_p40 = nullptr;
        kv->m_pSub = nullptr;
        kv->m_pPeer = nullptr;
        kv->m_pChain = nullptr;
        s32 hCase = -1;
        s32 sym = kvSys->GetSymbolForStringCaseSensitive(&hCase, "ButtonSelectionChanged", true);
        kv->m_iKeyName = (kv->m_iKeyName & 0xff000000u) | (hCase & 0x00ffffffu);
        *((u8*)kv + 3) = (u8)sym;
        *(u16*)((u8*)kv + 0x2a) = (u16)(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }
    typedef void (*PostFn)(GridButtonListPanel*, KVEvent*);
    (*(PostFn**)this)[0x1c0 / 8](this, kv);
}

} // namespace ClientColorAndGridList

// ===========================================================================
extern "C"
{
    void  BaseCall_1404C6FD0(void* self);
    void* GetOwner_1407D8850(void* p);
    s32   GetMode_14092B210(void* p);

    extern void* g_pSys_14D415020;
    extern u8    g_GlobalPanel_1422D0710[];
    extern void* g_pGameUI_14D4DCFE8;
}

namespace ClientSmallVguiLeaves
{

// @decomp va=0x1408b1960 symbol=?SendCmdIndex@ClientSmallVguiLeaves@@YAXH@Z status=cleaned name=SendCmdIndex subsys=client_entities
DECOMP_NOINLINE void SendCmdIndex(s32 idx)
{
    typedef void (*Fn)(void*, s32, s32);
    (*(Fn**)g_pSys_14D415020)[0x18 / 8](g_pSys_14D415020, 0, idx - 1);
}

// @decomp va=0x14092a260 symbol=?RepaintGlobal@ClientSmallVguiLeaves@@YAXPEAX@Z status=cleaned name=RepaintGlobal subsys=client_entities
DECOMP_NOINLINE void RepaintGlobal(void* self)
{
    BaseCall_1404C6FD0(self);
    typedef void (*Fn)(void*, s32);
    (*(Fn**)g_GlobalPanel_1422D0710)[0x240 / 8](g_GlobalPanel_1422D0710, 0);
}

// @decomp va=0x14090cc90 symbol=?GetParticleOwnerInfo@ClientSmallVguiLeaves@@YAPEAXPEAE@Z status=cleaned name=C_BaseParticleEntity::GetParticleOwnerInfo subsys=client_entities
DECOMP_NOINLINE void* GetParticleOwnerInfo(u8* self)
{
    void* o = GetOwner_1407D8850(self - 0xa00);
    typedef void* (*Fn)(void*);
    return (*(Fn**)o)[0x40 / 8](o);
}

// @decomp va=0x140926900 symbol=?NotifyImages@ClientSmallVguiLeaves@@YA_NPEAEH_N@Z status=cleaned name=NotifyImages subsys=client_entities
DECOMP_NOINLINE bool NotifyImages(u8* self, s32 arg, bool b)
{
    bool ret = false;
    void** arr = (void**)(self + 0x150);
    for (int i = 0; i < 2; ++i)
    {
        if (arr[i])
        {
            typedef bool (*Fn)(void*, s32, bool);
            if ((*(Fn**)arr[i])[0x18 / 8](arr[i], arg, b))
                ret = true;
        }
    }
    return ret;
}

// @decomp va=0x1408b29c0 symbol=?CheckFlag3A93@ClientSmallVguiLeaves@@YA_NPEAE@Z status=cleaned name=CheckFlag3A93 subsys=client_entities
DECOMP_NOINLINE bool CheckFlag3A93(u8* ent)
{
    typedef bool (*Fn)(u8*);
    if (ent && (*(Fn**)ent)[0x4b8 / 8](ent))
        return *(bool*)(ent + 0x3a93);
    return false;
}

// @decomp va=0x140924ff0 symbol=?IsLoadingProgressScreenShowing@ClientSmallVguiLeaves@@YA_NXZ status=cleaned name=CGameUI::IsLoadingProgressScreenShowing subsys=client_entities
DECOMP_NOINLINE bool IsLoadingProgressScreenShowing()
{
    if (g_pGameUI_14D4DCFE8 && GetMode_14092B210(g_pGameUI_14D4DCFE8) == 2)
        return true;
    return false;
}

} // namespace ClientSmallVguiLeaves

// ===========================================================================
extern "C"
{
    void  SelectItem_1409304F0(void* self, s32 idx);
    void* KV_InitInt_140472FB0(void* mem, const char* name, const char* key, s32 val);
    void  PanelSound_140945050(void* panel, s32 soundId);

    extern void* g_pKeyValuesSystem_141F105C0;
}

namespace ClientGridButtonEvents
{

struct IKeyValuesSystem
{
    virtual void* Unused0() = 0;
    virtual void* AllocKeyValuesMemory(s32 size) = 0;
    virtual void  FreeKeyValuesMemory(void* pMem) = 0;
    virtual void* Unused3() = 0;
    virtual const char* GetStringForSymbol(s32 symbol) = 0;
    virtual void* Unused5() = 0;
    virtual void* Unused6() = 0;
    virtual void* Unused7() = 0;
    virtual void* Unused8() = 0;
    virtual void* Unused9() = 0;
    virtual s32 GetSymbolForStringCaseSensitive(s32* pHCaseInsensitive, const char* name, bool bCreate) = 0;
};

struct KVEvent
{
    u32   m_iKeyName;
    u32   m_pad04;
    void* m_pSub;
    void* m_pPeer;
    void* m_pChain;
    u8    m_pad20[8];
    s32   m_iDataType;
    u8    m_pad2c[4];
    void* m_p30;
    void* m_p38;
    void* m_p40;
    void* m_p48;
};

static FORCEINLINE KVEvent* AllocKVEvent(const char* name)
{
    IKeyValuesSystem* kvSys = (IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0;
    KVEvent* kv = (KVEvent*)kvSys->AllocKeyValuesMemory(0x50);
    if (kv)
    {
        kv->m_iKeyName &= 0xff000000u;
        *((u8*)kv + 3) = 0;
        kv->m_iDataType = 0;
        kv->m_p38 = nullptr;
        kv->m_p30 = nullptr;
        kv->m_p40 = nullptr;
        kv->m_pSub = nullptr;
        kv->m_pPeer = nullptr;
        kv->m_pChain = nullptr;
        s32 hCase = -1;
        s32 sym = kvSys->GetSymbolForStringCaseSensitive(&hCase, name, true);
        kv->m_iKeyName = (kv->m_iKeyName & 0xff000000u) | (hCase & 0x00ffffffu);
        *((u8*)kv + 3) = (u8)sym;
        *(u16*)((u8*)kv + 0x2a) = (u16)(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }
    return kv;
}

struct GridButtonListPanel
{
    void OnItemSelected(s32 idx);
};

// @decomp va=0x140930630 symbol=?OnItemSelected@GridButtonListPanel@ClientGridButtonEvents@@QEAAXH@Z status=cleaned name=GridButtonListPanel::OnItemSelected subsys=client_entities
DECOMP_NOINLINE void GridButtonListPanel::OnItemSelected(s32 idx)
{
    typedef void (*FocusFn)(GridButtonListPanel*, s32);
    typedef void (*PostFn)(GridButtonListPanel*, KVEvent*);
    (*(FocusFn**)this)[0x848 / 8](this, idx);
    SelectItem_1409304F0(this, idx);
    KVEvent* kv = AllocKVEvent("ButtonSelectionChanged");
    (*(PostFn**)this)[0x1c0 / 8](this, kv);
}

struct GridButton
{
    u8    m_pad00[0x18];
    s32   m_nState;
    u8    m_pad1c[0x134];
    void* m_pAnim[2];
    u8    m_pad160[0x618];
    s32   m_nIndex;
    u8    m_b77c;

    void OnMouseReleased();
};

// @decomp va=0x14092ef10 symbol=?OnMouseReleased@GridButton@ClientGridButtonEvents@@QEAAXXZ status=cleaned name=GridButton::OnMouseReleased subsys=client_entities
DECOMP_NOINLINE void GridButton::OnMouseReleased()
{
    typedef void (*PostFn)(GridButton*, KVEvent*);
    typedef void (*RepaintFn)(GridButton*, s32, s32);
    typedef void (*VoidFn)(GridButton*);
    typedef bool (*BoolFn)(GridButton*);
    typedef void (*SetVisFn)(GridButton*, s32, bool);
    typedef void (*AnimFn)(void*, s32);

    if (m_nState != 5)
    {
        void* mem = ((IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0)->AllocKeyValuesMemory(0x50);
        KVEvent* kv = mem ? (KVEvent*)KV_InitInt_140472FB0(mem, "ItemClicked", "itemID", m_nIndex) : nullptr;
        (*(PostFn**)this)[0x1c0 / 8](this, kv);
        if (m_b77c)
        {
            PanelSound_140945050(this, 0x6c);
            void* mem2 = ((IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0)->AllocKeyValuesMemory(0x50);
            KVEvent* kv2 = mem2 ? (KVEvent*)KV_InitInt_140472FB0(mem2, "ItemClicked", "itemID", m_nIndex) : nullptr;
            (*(PostFn**)this)[0x1c0 / 8](this, kv2);
            for (int i = 0; i < 2; ++i)
            {
                if (m_pAnim[i])
                    (*(AnimFn**)m_pAnim[i])[1](m_pAnim[i], 2);
            }
        }
    }
    (*(RepaintFn**)this)[0x240 / 8](this, 0, 0);
    (*(VoidFn**)this)[0x28 / 8](this);
    if (!(*(BoolFn**)this)[0x920 / 8](this))
        (*(VoidFn**)this)[0x908 / 8](this);
    if ((*(BoolFn**)this)[0x1f8 / 8](this))
    {
        (*(SetVisFn**)this)[0x9a8 / 8](this, 1, false);
        (*(SetVisFn**)this)[0x9a8 / 8](this, 3, true);
        (*(SetVisFn**)this)[0x9a8 / 8](this, 2, false);
    }
    else
    {
        (*(SetVisFn**)this)[0x9a8 / 8](this, 1, false);
        (*(SetVisFn**)this)[0x9a8 / 8](this, 3, false);
        (*(SetVisFn**)this)[0x9a8 / 8](this, 2, true);
    }
}

} // namespace ClientGridButtonEvents

// ===========================================================================
extern "C"
{
    void KV_Clear_140473210(void* kv);
    bool KV_LoadFromFile_140473670(void* kv, void* fs, const char* name, const char* pathID, void* extra);
    void BaseLoadControl_1404A78C0(void* self, const char* res, const char* pathID, void* kv, void* overrides);
    void BuildApply_14048EB60(void* buildGroup, void* kv, void* overrides);

    extern void* g_pKeyValuesSystem_141F105C0;
    extern void* g_pFileSystem_14D40B390;
}

namespace ClientResPanelLoad
{

struct IKeyValuesSystem
{
    virtual void* Unused0() = 0;
    virtual void* AllocKeyValuesMemory(s32 size) = 0;
    virtual void  FreeKeyValuesMemory(void* pMem) = 0;
    virtual void* Unused3() = 0;
    virtual const char* GetStringForSymbol(s32 symbol) = 0;
    virtual void* Unused5() = 0;
    virtual void* Unused6() = 0;
    virtual void* Unused7() = 0;
    virtual void* Unused8() = 0;
    virtual void* Unused9() = 0;
    virtual s32 GetSymbolForStringCaseSensitive(s32* pHCaseInsensitive, const char* name, bool bCreate) = 0;
};

struct KVEvent
{
    u32      m_iKeyName;
    u32      m_pad04;
    void*    m_pSub;
    void*    m_pPeer;
    void*    m_pChain;
    u8       m_pad20[8];
    s8       m_iDataType;
    u8       m_pad29;
    u16      m_iKeySymHigh;
    u8       m_pad2c[4];
    KVEvent* m_pPeerNext;
    KVEvent* m_pSubHead;
};

static FORCEINLINE KVEvent* AllocKVEvent(const char* name)
{
    IKeyValuesSystem* kvSys = (IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0;
    KVEvent* kv = (KVEvent*)kvSys->AllocKeyValuesMemory(0x50);
    if (kv)
    {
        kv->m_iKeyName &= 0xff000000u;
        *((u8*)kv + 3) = 0;
        *(s32*)&kv->m_iDataType = 0;
        kv->m_pSubHead = nullptr;
        kv->m_pPeerNext = nullptr;
        *(void**)((u8*)kv + 0x40) = nullptr;
        kv->m_pSub = nullptr;
        kv->m_pPeer = nullptr;
        kv->m_pChain = nullptr;
        s32 hCase = -1;
        s32 sym = kvSys->GetSymbolForStringCaseSensitive(&hCase, name, true);
        kv->m_iKeyName = (kv->m_iKeyName & 0xff000000u) | (hCase & 0x00ffffffu);
        *((u8*)kv + 3) = (u8)sym;
        kv->m_iKeySymHigh = (u16)(sym >> 8);
    }
    else
    {
        kv = nullptr;
    }
    return kv;
}

struct ResPanel
{
    u8    m_pad00[0x3b8];
    void* m_p3b8;

    void LoadControlSettings(const char* res, const char* pathID, KVEvent* kv, KVEvent* overrides);
};

// @decomp va=0x140928ff0 symbol=?LoadControlSettings@ResPanel@ClientResPanelLoad@@QEAAXPEBD0PEAUKVEvent@2@1@Z status=cleaned name=ResPanel::LoadControlSettings subsys=client_entities
DECOMP_NOINLINE void ResPanel::LoadControlSettings(const char* res, const char* pathID, KVEvent* kv, KVEvent* overrides)
{
    m_p3b8 = nullptr;
    KVEvent* useKv = kv;
    if (!kv)
    {
        useKv = AllocKVEvent(res);
        void* fs = g_pFileSystem_14D40B390 ? (u8*)g_pFileSystem_14D40B390 + 8 : nullptr;
        if (KV_LoadFromFile_140473670(useKv, fs, res, pathID, nullptr) && overrides && overrides->m_pSubHead)
        {
            typedef void* (*GetBuildFn)(ResPanel*);
            void* bg = (*(GetBuildFn**)this)[0x7a0 / 8](this);
            BuildApply_14048EB60(bg, useKv, overrides);
        }
    }
    BaseLoadControl_1404A78C0(this, res, pathID, useKv, overrides);
    if (useKv != kv && useKv)
    {
        KV_Clear_140473210(useKv);
        ((IKeyValuesSystem*)&g_pKeyValuesSystem_141F105C0)->FreeKeyValuesMemory(useKv);
    }
}

} // namespace ClientResPanelLoad

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client vgui/BaseModUI/CGameUI & VM-checked virtual methods
// ---------------------------------------------------------------------------

struct CL6_VObj { void* vtbl; };

extern CL6_VObj*  g_pCL6Engine;
extern CL6_VObj*  g_pCL6Scheme;
extern CL6_VObj*  g_pCL6Panel;
extern CL6_VObj*  g_pCL6Surface;
extern CL6_VObj*  g_pCL6Sound;
extern CL6_VObj*  g_pCL6Input;
extern CL6_VObj*  g_pCL6Particles;
extern CL6_VObj   g_CL6MatSys;
extern CL6_VObj   g_CL6KVPool;
extern u8*        g_pCL6ActiveDlg;
extern void*      g_pCL6PanelTypeInfo;
extern void*      g_pCL6ExpectedVM;
extern int        g_nCL6MainThread;
extern void*      g_CL6TLSTable[2][512];
extern void*      g_pCL6VM_A;
extern void*      g_pCL6VM_B;
extern const char g_szCL6WarnA[], g_szCL6WarnB[], g_szCL6WarnC[], g_szCL6WarnD[], g_szCL6WarnE[];
extern const char g_szCL6SndA[], g_szCL6SndB[];
extern u8*        g_pCL6Arr_8CE;

extern "C" __declspec(dllimport) int CL6_GetCurThreadSlot(void);
extern "C" void CL6_Warning(const char* fmt, ...);
extern "C" void CL6_Call_2475D0(const char* name);
extern "C" void CL6_Call_94AC10(u8* pObj);
extern "C" void CL6_Call_4D3670(u8* self, void* arg);
extern "C" void CL6_Call_78E990(u8 a, u64 b);
extern "C" void CL6_Call_4C72B0(u8* self, int key);

static __forceinline void* CL6_GetCurVM(void)
{
    int slot = (CL6_GetCurThreadSlot() != g_nCL6MainThread);
    s64 idx = ((int*)g_CL6TLSTable)[slot];
    if (idx)
    {
        void* pVM = g_CL6TLSTable[slot][idx];
        if (pVM)
            return pVM;
    }
    return slot ? g_pCL6VM_B : g_pCL6VM_A;
}

static __forceinline u8* CL6_FindPanel(s64 hPanel)
{
    if (hPanel == -1)
        return nullptr;
    typedef void* (__fastcall* GetPanelFn)(CL6_VObj*, s64);
    void* vp = (*(GetPanelFn*)((u8*)g_pCL6Scheme->vtbl + 0x98))(g_pCL6Scheme, hPanel);
    if (!vp)
        return nullptr;
    typedef u8* (__fastcall* GetObjFn)(CL6_VObj*, void*, void*);
    return (*(GetObjFn*)((u8*)g_pCL6Panel->vtbl + 0x270))(g_pCL6Panel, vp, &g_pCL6PanelTypeInfo);
}








// @decomp va=0x14093aab0 symbol=DropDownMenu_vfunc189 status=cleaned name=BaseModUI::DropDownMenu::vfunc_189 subsys=client_entities
extern "C" DECOMP_NOINLINE void DropDownMenu_vfunc189(u8* self, void* arg)
{
    if (arg == *(void**)(self + 0x2d8))
    {
        typedef u8* (__fastcall* GetParentFn)(u8*);
        if ((*(GetParentFn*)(*(u8**)self + 0x170))(self))
        {
            u8* pParent = (*(GetParentFn*)(*(u8**)self + 0x170))(self);
            typedef void (__fastcall* NotifyFn)(u8*, u8*);
            (*(NotifyFn*)(*(u8**)pParent + 0x5e8))(pParent, self);
            return;
        }
    }
    CL6_Call_4D3670(self, arg);
}


// @decomp va=0x140936400 symbol=ChatRoomList_vfunc108 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_108 subsys=client_entities
extern "C" DECOMP_NOINLINE void ChatRoomList_vfunc108(u8* self)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    typedef void (__fastcall* IntFn)(u8*, int);
    if (!(*(BoolFn*)(*(u8**)self + 0x230))(self))
        (*(IntFn*)(*(u8**)self + 0x78))(self, 0);
    self[0x35d] = 1;
    if (self[0x360])
        CL6_Call_78E990(self[0x3cc], *(u64*)(self + 0x400));
    else
        CL6_Call_78E990(8, 0);
}

// @decomp va=0x14083fef0 symbol=PSQ_vfunc45 status=cleaned name=C_ParticleSystemQuery::vfunc_45 subsys=client_entities
extern "C" DECOMP_NOINLINE void PSQ_vfunc45(void* self, void* pEnt, u32 flags, void* a, void* b)
{
    (void)self;
    if (!pEnt || (flags & 0x28000000u))
        return;
    typedef bool (__fastcall* BoolFn)(CL6_VObj*);
    if ((*(BoolFn*)((u8*)g_CL6MatSys.vtbl + 0x80))(&g_CL6MatSys))
    {
        typedef void (__fastcall* Fn)(CL6_VObj*, void*, void*);
        (*(Fn*)((u8*)g_CL6MatSys.vtbl + 0x60))(&g_CL6MatSys, b, a);
    }
}


// @decomp va=0x14091d210 symbol=CL6_91D210 status=cleaned name=sub_14091d210 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL6_91D210(const char* key)
{
    char buf[0x800];
    typedef void (__fastcall* LocalizeFn)(CL6_VObj*, const char*, char*, int);
    (*(LocalizeFn*)((u8*)g_pCL6Surface->vtbl + 0x68))(g_pCL6Surface, key, buf, 0x800);
    typedef void (__fastcall* PrintFn)(CL6_VObj*, const char*, int, int);
    (*(PrintFn*)((u8*)g_pCL6Input->vtbl + 0xa0))(g_pCL6Input, buf, 1, 0);
}



// @decomp va=0x140936490 symbol=ChatRoomList_vfunc110 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_110 subsys=client_entities
extern "C" DECOMP_NOINLINE void ChatRoomList_vfunc110(u8* self, int key)
{
    if (!self[0x360])
        return;
    typedef void (__fastcall* PlaySndFn)(CL6_VObj*, const char*);
    typedef void (__fastcall* ActionFn)(CL6_VObj*, u64);
    if (key == 0x6d)
    {
        (*(PlaySndFn*)((u8*)g_pCL6Sound->vtbl + 0x338))(g_pCL6Sound, g_szCL6SndA);
        (*(ActionFn*)((u8*)g_pCL6Engine->vtbl + 0xc20))(g_pCL6Engine, *(u64*)(self + 0x400));
    }
    else if (key == 0x6c)
    {
        (*(PlaySndFn*)((u8*)g_pCL6Sound->vtbl + 0x338))(g_pCL6Sound, g_szCL6SndB);
        (*(ActionFn*)((u8*)g_pCL6Engine->vtbl + 0x5e8))(g_pCL6Engine, *(u64*)(self + 0x400));
        CL6_Call_78E990(self[0x3cc], *(u64*)(self + 0x400));
    }
}



// @decomp va=0x14092b0e0 symbol=CL6_92B0E0 status=cleaned name=sub_14092b0e0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CL6_92B0E0(u8* self)
{
    for (s64 i = 0; i < 4; ++i)
    {
        u8* pObj = CL6_FindPanel(*(s64*)(self + i * 8 + 0x308));
        if (pObj)
        {
            typedef bool (__fastcall* BoolFn)(u8*);
            if ((*(BoolFn*)(*(u8**)pObj + 0x138))(pObj))
                return true;
        }
    }
    return false;
}

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client vgui & entity scalar deleting destructors
// ---------------------------------------------------------------------------

struct F2_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern F2_IMemAlloc* g_pF2MemAlloc;
extern "C" F2_IMemAlloc* F2_CreateGlobalMemAlloc(void);

static __forceinline void F2_FreeDirect(void* pMem)
{
    F2_IMemAlloc* a = g_pF2MemAlloc;
    if (!a)
    {
        a = F2_CreateGlobalMemAlloc();
        g_pF2MemAlloc = a;
    }
    a->Free(pMem);
}

static __forceinline void F2_PurgeMemory(void** ppMem, s64* pAllocCnt, s64 growSize)
{
    if (growSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            F2_IMemAlloc* a = g_pF2MemAlloc;
            if (!a)
            {
                a = F2_CreateGlobalMemAlloc();
                p = *ppMem;
                g_pF2MemAlloc = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}

extern void* g_pF2Vtbl_HL2Root;
extern void* g_pF2Vtbl_CvarChk;
extern void* g_pF2Vtbl_ChkBase;
extern void* g_pF2Vtbl_UIGameData;
extern void* g_pF2Vtbl_PS0, *g_pF2Vtbl_PS10, *g_pF2Vtbl_PS18, *g_pF2Vtbl_PS20, *g_pF2Vtbl_PS28;

struct F2_EntInfo
{
    void* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8 pad_10[0x10];
};

struct F2_VecInt
{
    int* m_pMemory;         // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    int m_Size;             // +0x18
};

extern F2_EntInfo g_F2EntList[];
extern F2_VecInt g_F2PropList;

extern "C" void F2_DeleteSized(void* p, size_t sz);
extern "C" void F2_DestroyHL2RootBase(void* p);
extern "C" void F2_DestroyCvarChkBase(void* p);
extern "C" void F2_DestroyGridListBase(void* p);
extern "C" void F2_DestroyUIGameDataSub(void* p);
extern "C" void F2_DestroyPropBase(void* p);

struct F2_VecRaw
{
    void* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    int m_Size;
    ~F2_VecRaw()
    {
        m_Size = 0;
        F2_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
        F2_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
    }
};


// @decomp va=0x140923680 symbol=CCvarToggleCheckButton_vfunc37 status=cleaned name=CCvarToggleCheckButton::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CCvarToggleCheckButton_vfunc37(u8* self, u32 flags)
{
    *(void**)self = &g_pF2Vtbl_CvarChk;
    void* pBuf = *(void**)(self + 0x498);
    if (pBuf)
    {
        F2_IMemAlloc* a = g_pF2MemAlloc;
        if (!a)
        {
            a = F2_CreateGlobalMemAlloc();
            pBuf = *(void**)(self + 0x498);
            g_pF2MemAlloc = a;
        }
        a->Free(pBuf);
    }
    *(void**)self = &g_pF2Vtbl_ChkBase;
    u8* pChild = *(u8**)(self + 0x478);
    if (pChild)
    {
        typedef void (__fastcall* DtorFn)(void*, int);
        (*(DtorFn*)(*(u8**)pChild + 0x30))(pChild, 1);
    }
    F2_DestroyCvarChkBase(self);
    if (flags & 1)
        F2_DeleteSized(self, 0x4a8);
    return self;
}



static __forceinline void* F2_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    F2_EntInfo* pInfo = &g_F2EntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine vgui & BaseModUI control virtual method implementations
// ---------------------------------------------------------------------------

struct VG_VObj
{
    void* vtbl;
};

extern VG_VObj* g_pVGCvar;
extern VG_VObj* g_pVGInput;
extern VG_VObj* g_pVGSurface;
extern VG_VObj* g_pVGScheme;
extern VG_VObj* g_pVGPanel;
extern VG_VObj* g_pVGEngine;
extern VG_VObj  g_VGKeyValuesPool;
extern u8       g_VGStaticCvar[0x40];
extern u8       g_VGStaticCvarBody[];
extern u8       g_bVGStaticCvarFlag;
extern u8       g_bVGDialogFlag;
extern void*    g_pVGPanelTypeInfo;
extern u8*      g_pVGActiveDialog;
extern u8*      g_pVGFlyout;

extern "C" void VG_Shutdown4980F0(u8* self);
extern "C" void VG_CloseFlyout93BD40(u8* pFlyout, u32 a);






// @decomp va=0x1409283a0 symbol=BaseModUI_CBaseModFrame_vfunc309 status=cleaned name=BaseModUI::CBaseModFrame::vfunc_309 subsys=client_entities
extern "C" DECOMP_NOINLINE void BaseModUI_CBaseModFrame_vfunc309(u8* self)
{
    u8* pDlg = g_pVGActiveDialog;
    if (pDlg)
    {
        s64 hPanel = *(s64*)(pDlg + 0x328);
        if (hPanel != -1)
        {
            typedef void* (__fastcall* GetPanelFn)(VG_VObj*, s64);
            void* vp = (*(GetPanelFn*)((u8*)g_pVGScheme->vtbl + 0x98))(g_pVGScheme, hPanel);
            if (vp)
            {
                typedef u8* (__fastcall* GetObjFn)(VG_VObj*, void*, void*);
                u8* pObj = (*(GetObjFn*)((u8*)g_pVGPanel->vtbl + 0x270))(g_pVGPanel, vp, &g_pVGPanelTypeInfo);
                if (pObj)
                {
                    typedef bool (__fastcall* BoolFn)(u8*);
                    typedef void (__fastcall* SetVisFn)(u8*, bool);
                    typedef void (__fastcall* VoidFn)(u8*);
                    if ((*(BoolFn*)(*(u8**)self + 0x9c8))(self))
                    {
                        (*(SetVisFn*)(*(u8**)pObj + 0x130))(pObj, true);
                        (*(VoidFn*)(*(u8**)pObj + 0x208))(pObj);
                    }
                    else
                    {
                        (*(SetVisFn*)(*(u8**)pObj + 0x130))(pObj, false);
                    }
                }
            }
        }
    }
    *(float*)(self + 0x204) = 255.0f;
    typedef void (__fastcall* VoidFn)(u8*);
    (*(VoidFn*)(*(u8**)self + 0x850))(self);
    u8* pChild = *(u8**)(self + 0x3b8);
    if (pChild)
        (*(VoidFn*)(*(u8**)pChild + 0x5d8))(pChild);
    if (g_pVGFlyout)
    {
        typedef bool (__fastcall* BoolFn)(u8*);
        if ((*(BoolFn*)(*(u8**)g_pVGFlyout + 0x138))(g_pVGFlyout))
        {
            u8* pFly = g_pVGFlyout;
            g_pVGFlyout = nullptr;
            VG_CloseFlyout93BD40(pFly, 0);
        }
    }
}

// ===========================================================================
// Client entity, VGUI, and Squirrel helpers (Wave 9 batch1)


struct B1_BaseObj
{
    void** vtbl;
};

struct B1_EntInfo
{
    void* m_pEnt;
    s32 m_nSerial;
    u8 _pad[0x14];
};

struct B1_NetVarDesc
{
    const char* m_pName;
    s32 m_nCat;
    s32 m_nType;
    s32 m_nIdx;
    u8 _pad[0x24];
}; // sizeof = 0x38

struct B1_SQObj
{
    u32 m_type;
    u32 _pad;
    u64 m_val;
}; // sizeof = 0x10

struct B1_SQShared
{
    u8 _pad0[0x4428];
    void* m_pErrCtx;
    u8 _pad1[0x8];
    s32 m_nErrFlag;
};

struct B1_SQVM
{
    u8 _pad0[0x54];
    s32 m_nStackBase;
    B1_SQObj* m_pArgs;
    B1_SQShared* m_pShared;
    u8 _pad1[0x10];
    s32 m_nTop;
    u8 _pad2[0xc];
    B1_SQObj* m_pStack;
};

struct B1_SQRefObj : B1_BaseObj
{
    s32 m_nRefCount;
};

struct B1_SQString : B1_BaseObj
{
    u8 _pad[0x38];
    char m_szText[1];
};

struct B1_DataTable
{
    s32 m_nCount;
    u8 _pad[4];
    u8* m_pColInfo;
};

struct B1_KV
{
    u8 _pad0[3];
    u8 m_iKeyNameLow;     // +0x03
    u8 _pad1[0x24];
    u8 m_iDataType;       // +0x28
    u8 _pad2[1];
    u16 m_iKeyNameHigh;   // +0x2a
    u8 _pad3[4];
    B1_KV* m_pPeer;       // +0x30
    B1_KV* m_pSub;        // +0x38
};

struct B1_WeaponModSlot
{
    s16 m_nModIdx;
    u8 _pad[6];
};

struct B1_WeaponDesc
{
    u8 _pad0[0x2438];
    B1_WeaponModSlot m_slots[1];
    u8 _pad1[0x20f8];
    u32 m_nNumMods; // +0x4538
};

struct B1_ModEntry
{
    u8 _pad0[0x6e4];
    char m_szStrings[1];
};

struct B1_WeaponData2
{
    u8 _pad0[0x12e8];
    const char* m_pSlotNames[1];
};

struct B1_ModTableEntry
{
    u16 m_nModIdx;
    u16 m_nCount;
    u8 _pad[4];
};

struct B1_WeaponFull
{
    u8 _pad0[0x6e4];
    char m_szPool[0xc04];
    const char* m_pNames[0x22a]; // +0x12e8
    u8 _pad1[0x4];
    B1_ModTableEntry m_table[0x1f]; // +0x243c
    u8 _pad2[4];
    u16 m_items[1]; // +0x2538
};

struct B1_SettingDef
{
    u16 m_nType;
    u16 _pad;
    u32 m_nOffset; // low 24 bits
};

struct B1_SettingsBlock
{
    u8 _pad0[8];
    u8* m_pData;      // +0x08
    void* m_pDict;    // +0x10
    void* m_pOwner;   // +0x18
    u8 m_bReadOnly;   // +0x20
};

struct B1_TraceFilterBase : B1_BaseObj
{
    u8 _pad0[0xd0];
    B1_BaseObj* m_pIgnore; // +0xd8
};

struct B1_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t n) = 0;
};

struct B1_PanelMgr : B1_BaseObj
{
    u8 _pad[0x308];
    s64 m_hMenu; // +0x310
};

struct B1_HandleObj
{
    u32 m_hEnt;
};

struct B1_ScriptEnt
{
    u8 _pad[8];
    u32 m_hEnt;
};

struct B1_ModMapEntry
{
    u16 m_nOffset;
    u8 _pad[0x1e];
};

struct B1_UTLStr
{
    u8 _pad[0x10];
    char m_szBuf[1];
};

extern "C" {
extern B1_NetVarDesc g_b1NetVars[];
extern B1_BaseObj* g_b1GuiSys;
extern u8 g_b1FlagE8;
extern u8 g_b1FlagF8;
extern B1_BaseObj* g_b1EngineClient;
extern B1_PanelMgr* g_b1PanelMgr;
extern B1_BaseObj* g_b1PanelList;
extern B1_BaseObj* g_b1PanelCast;
extern u8 g_b1PanelKey[];
extern const char s_b1Empty[];
extern const char s_b1FmtPlaylist[];
extern const char s_b1NullStr[];
extern const char s_b1CantFindWpn[];
extern const char s_b1NotConn[];
extern const char s_b1String[];
extern const char s_b1WrongArg[];
extern const char s_b1TableErr[];
extern const char s_b1LookupFail[];
extern const char s_b1ExpectedStr[];
extern const char s_b1SettingBadType[];
extern const char s_b1SettingMissing[];
extern const char* g_b1TypeBoolName;
extern const char s_b1MissingWpnMod[];
extern B1_DataTable* g_b1DataTable;
extern B1_BaseObj* g_b1KeySymbolMgr;
extern const char s_b1Commands[];
extern u8 g_b1ModMap[];
extern const char** g_b1ModNames;
extern B1_ScriptEnt** g_b1ScriptEnts;
extern s32 g_b1ScriptEntCount;
extern B1_BaseObj g_b1EntHandleMgr;
extern const char s_b1BtnErr[];
extern const char s_b1NotBool[];

B1_BaseObj* B1_ResolveNetVarEnt(u8* ent, B1_NetVarDesc* desc);
void B1_EmitCmd(void* dst, const char* cmd);
void B1_Warning(const char* fmt, ...);
const char* B1_GetMenuName();
void B1_SetFrameTitle(void* frame, const char* title);
void B1_FrameBase_v106(void* frame);
bool B1_TraceFilterBase_ShouldHit(B1_TraceFilterBase* self, B1_BaseObj* pEntity, s32 mask);
void B1_SQ_ToString(B1_SQVM* vm, B1_SQObj* src, B1_SQObj* dst);
void B1_SQ_TypeError(B1_SQVM* vm, const char* fmt, ...);
s32 B1_DataTable_FindStr(B1_DataTable* dt, s32 col, const char* str);
void B1_SQ_PushInt(B1_SQVM* vm, s32 val);
void B1_SQ_PushString(B1_SQVM* vm, const char* s, s32 len);
void B1_SQ_PushBool(B1_SQVM* vm, bool val);
void B1_SQ_RaiseError(void* ctx, B1_SQVM* vm);
s32 B1_SQ_RawGet(B1_SQVM* vm, s32 idx);
void B1_SQ_PushObject(B1_SQVM* vm, const B1_SQObj* obj);
void B1_SQ_ArrayAppend(B1_SQVM* vm, s32 idx);
void B1_SQ_NewArray(B1_SQVM* vm, s32 size);
B1_SettingsBlock* B1_SQ_GetSettingsBlock(B1_SQVM* vm);
B1_SettingDef* B1_Settings_Find(void* dict, const char* name);
void B1_Settings_Sync(void* owner, u32 offset, u32 size, void* dst);
void B1_Weapon_AddMod(u8* wpn, const char* name);
B1_WeaponDesc* B1_FindWeaponDesc(const char* name);
void* B1_GetScriptVM();
void B1_SQ_NewTable(void* vm, B1_SQObj* out, bool bFlag);
void B1_SQ_TableAppend(void* vm, u64 table, const char* name);
B1_KV* B1_KV_FindKey(B1_KV* kv, const char* name, bool bCreate);
const char* B1_KV_GetString(B1_KV* kv, const char* key, const char* def);
const char* B1_Stristr(const char* haystack, const char* needle);
s32 B1_Stricmp(const char* a, const char* b);
B1_SQObj* B1_GetEntScriptObj(u8* ent);
}

// @decomp symbol=B1_EmitGuiCommand_804C10 status=cleaned va=0x140804c10
extern "C" void B1_EmitGuiCommand_804C10(void* dst, const char* cmd, const char* alt)
{
    if (!cmd[0] && !alt[0])
        return;
    typedef s32 (__fastcall *FnBegin)(B1_BaseObj*);
    typedef void (__fastcall *FnEnd)(B1_BaseObj*, s32);
    typedef void (__fastcall *FnFlush)(B1_BaseObj*, s32, s32);
    s32 tok = ((FnBegin)g_b1GuiSys->vtbl[1])(g_b1GuiSys);
    if (cmd[0] && (!g_b1FlagE8 || g_b1FlagF8))
        B1_EmitCmd(dst, cmd);
    ((FnEnd)g_b1GuiSys->vtbl[0])(g_b1GuiSys, tok);
    ((FnFlush)g_b1GuiSys->vtbl[3])(g_b1GuiSys, 0, 1);
}

// @decomp symbol=B1_SQ_TableGetString_8EE670 status=cleaned va=0x1408ee670
extern "C" s32 B1_SQ_TableGetString_8EE670(B1_SQVM* vm)
{
    s32 ret;
    u32 idx2 = (u32)(vm->m_nTop - 2);
    if (vm->m_pStack[idx2].m_type != 0xa000020u)
    {
        B1_Warning(s_b1TableErr);
        ret = 0;
    }
    else if (B1_SQ_RawGet(vm, -2) < 0)
    {
        B1_Warning(s_b1LookupFail);
        ret = 0;
    }
    else
    {
        u32 idx1 = (u32)(vm->m_nTop - 1);
        if (vm->m_pStack[idx1].m_type != 0x8000010u)
        {
            B1_Warning(s_b1ExpectedStr);
            ret = 0;
        }
        else
        {
            B1_SQString* str = (B1_SQString*)vm->m_pStack[idx1].m_val;
            B1_SQ_PushString(vm, str->m_szText, -1);
            ret = 1;
        }
    }
    if (vm->m_pShared->m_nErrFlag)
    {
        B1_SQ_RaiseError(vm->m_pShared->m_pErrCtx, vm);
        return -1;
    }
    return ret;
}
