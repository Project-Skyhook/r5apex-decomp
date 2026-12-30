// @decomp-flags /fp:precise
// HUD element visibility, sizing, and property animation API.

#include "vscript/client_script_class.h"
#include "vscript/script_cast.h"
#include "vscript/script_diagnostics.h"

using ClientScript::g_HudElemScriptClassDesc_142337A70;

// ---------------------------------------------------------------------------
// Script HUD element panel accessors and control helpers
// ---------------------------------------------------------------------------

namespace HudElementApi
{

struct Color32
{
    u8 r, g, b, a;
};

struct SQVal
{
    u32 val;
    u32 pad0;
    u32 pad1;
    u32 type;
};

struct SQArrayHandle
{
    void* pObj;
    u32   pad0;
    u32   flags;
};

struct DialogListEntry
{
    u8          pad_00[0x20];
    const char* pszText;   // +0x20
    u8          pad_28[0x10];
    void*       pActive;   // +0x38
    u8          pad_40[0x08];
};

struct AnimSystem
{
    u8  pad_00[0x2e4];
    u16 symColor;  // +0x2e4
    u8  pad_2e6[0x04];
    u16 symYPos;   // +0x2ea
    u16 symWide;   // +0x2ec
    u16 symTall;   // +0x2ee
};

struct SubListener
{
    virtual void vf000() = 0;
    virtual void OnNotify(int code) = 0; // +0x08
};

struct VPanelInterface
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual void SetPos(void* vp, int x, int y) = 0;          // +0x10
    virtual void GetPos(void* vp, int& x, int& y) = 0;        // +0x18
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0;
    virtual void SetSize(void* vp, int w, int h) = 0;         // +0x58
    virtual void vf060() = 0;
    virtual void SetRotation(void* vp, float deg) = 0;        // +0x68
    virtual float GetRotation(void* vp) = 0;                  // +0x70
    virtual void vf078() = 0; virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0;
    virtual void vf0b8() = 0; virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0;
    virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0;
    virtual void vf0f8() = 0; virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0;
    virtual void vf118() = 0; virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0;
    virtual int IsVisible(void* vp) = 0;                      // +0x1c0
    virtual void vf1c8() = 0;
    virtual void SetVisible(void* vp, int visible) = 0;       // +0x1d0
};

struct HudPanelBase
{
    virtual void* GetVPanel() = 0;                            // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0; virtual void vf020() = 0;
    virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0; virtual void vf080() = 0;
    virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0; virtual void vf0a0() = 0;
    virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual const char* GetName() = 0;                        // +0x0c0
    virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0; virtual void vf0e0() = 0;
    virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0;
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0;
    virtual void vf208() = 0; virtual void vf210() = 0;
    virtual void SetFgColor(Color32 c) = 0;                   // +0x218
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
    virtual void vf600() = 0; virtual void vf608() = 0;
    virtual bool IsButton() = 0;                              // +0x610
    virtual bool IsDialogListButton() = 0;                    // +0x618
    virtual void vf620() = 0;
    virtual bool IsImagePanel() = 0;                          // +0x628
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
    virtual Color32 GetImageColor() = 0;                      // +0x790
    virtual void SetImageColor(Color32 c) = 0;                // +0x798
    virtual void vf7a0() = 0; virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0;
    virtual void vf7c0() = 0; virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0;
    virtual void vf7e0() = 0; virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0;
    virtual void vf800() = 0; virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0;
    virtual void vf820() = 0; virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0;
    virtual void vf840() = 0; virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0;
    virtual void vf860() = 0; virtual void vf868() = 0; virtual void vf870() = 0; virtual void vf878() = 0;
    virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0; virtual void vf898() = 0;
    virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0; virtual void vf8b8() = 0;
    virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0;
    virtual bool IsButtonSelected() = 0;                      // +0x8d8
    virtual void SetButtonEnabled(bool enabled) = 0;          // +0x8e0

    u8               pad_008[0x0d8];
    Color32          m_fgColor;      // +0x0e0
    u8               pad_0e4[0x06c];
    SubListener*     m_pListeners[2];// +0x150
    u8               pad_160[0x16c];
    float            m_flCos;        // +0x2cc
    float            m_flSin;        // +0x2d0
    u8               pad_2d4[0x1d4];
    int              m_nListIndex;   // +0x4a8
    u8               pad_4ac[0x09c];
    DialogListEntry* m_pListEntries; // +0x548
};

struct HudCtx
{
    u8    pad_00[0xfa20];
    void* m_pScriptMgr; // +0xfa20
};

struct HudElement
{
    u8            pad_00[0x28];
    HudPanelBase* m_pPanel; // +0x28
    u8            pad_30[0x08];
    HudCtx*       m_pCtx;   // +0x38
    u8            pad_40[0x0f4];
    Color32       m_color;  // +0x134
};

} // namespace HudElementApi

namespace HudElementApi {

extern "C"
{
    extern VPanelInterface* g_pVGuiPanel_he;
    extern const char g_szEmpty_he[];

    AnimSystem* GetHudAnimSystem_he();
    void CancelHudAnim_he(AnimSystem* pSys, HudPanelBase* pPanel, u16 sym, u16 flags);
    void DialogListOp_he(HudPanelBase* pPanel, void* a, void* b);
}

// @decomp va=0x140981ce0 symbol=HudElement_SetVisible status=cleaned name=HudElement_SetVisible subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetVisible(void* pObj, int bVisible)
{
    HudElement* pElem = pObj ? ScriptNative::Cast<HudElement>(pObj, pObj, &g_HudElemScriptClassDesc_142337A70) : nullptr;
    if (!pElem)
    {
        DevWarning_8ddb70("First parameter is not a hud element");
        return;
    }
    VPanelInterface* pVGui = g_pVGuiPanel_he;
    pVGui->SetVisible(pElem->m_pPanel->GetVPanel(), bVisible);
}

// @decomp va=0x140981db0 symbol=HudElement_IsVisible status=cleaned name=HudElement_IsVisible subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElement_IsVisible(void* pObj)
{
    HudElement* pElem = pObj ? ScriptNative::Cast<HudElement>(pObj, pObj, &g_HudElemScriptClassDesc_142337A70) : nullptr;
    if (!pElem)
    {
        DevWarning_8ddb70("First parameter is not a hud element");
        return 0;
    }
    VPanelInterface* pVGui = g_pVGuiPanel_he;
    return pVGui->IsVisible(pElem->m_pPanel->GetVPanel());
}

// @decomp va=0x140982da0 symbol=HudElement_SetSize status=cleaned name=HudElement_SetSize subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_SetSize(HudElement* self, int w, int h)
{
    VPanelInterface* pVGui = g_pVGuiPanel_he;
    pVGui->SetSize(self->m_pPanel->GetVPanel(), w, h);
    HudPanelBase* pPanel1 = self->m_pPanel;
    AnimSystem* pAnim1 = GetHudAnimSystem_he();
    CancelHudAnim_he(pAnim1, pPanel1, pAnim1->symWide, 0xffff);
    HudPanelBase* pPanel2 = self->m_pPanel;
    AnimSystem* pAnim2 = GetHudAnimSystem_he();
    CancelHudAnim_he(pAnim2, pPanel2, pAnim2->symTall, 0xffff);
}

// @decomp va=0x1409832d0 symbol=HudElement_DialogListOp status=cleaned name=HudElement_DialogListOp subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_DialogListOp(void* pObj, void* a, void* b)
{
    HudElement* pElem = pObj ? ScriptNative::Cast<HudElement>(pObj, pObj, &g_HudElemScriptClassDesc_142337A70) : nullptr;
    if (!pElem)
    {
        DevWarning_8ddb70("First parameter is not a hud element");
        return;
    }
    if (!pElem->m_pPanel->IsDialogListButton())
    {
        DevWarning_8ddb70("No DialogListButton element with name '%s'.", pElem->m_pPanel->GetName());
        return;
    }
    DialogListOp_he(pElem->m_pPanel, a, b);
}
} // namespace HudElementApi

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// HUD element animation helpers (position/property/scale interpolation)
// ---------------------------------------------------------------------------

namespace HudAnimApi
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
};

struct ISchemeManager
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual void vf018() = 0; virtual void vf020() = 0; virtual void vf028() = 0;
    virtual void vf030() = 0; virtual void vf038() = 0; virtual void vf040() = 0;
    virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0;
    virtual void vf078() = 0;
    virtual int GetProportionalScaledValue(u32 scheme, int val) = 0; // +0x80
};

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
    virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual const char* GetName() = 0;                       // +0x0c0
    virtual void vf0c8() = 0;
    virtual u32 GetScheme() = 0;                             // +0x0d0
    virtual void vf0d8() = 0; virtual void vf0e0() = 0; virtual void vf0e8() = 0;
    virtual void vf0f0() = 0; virtual void vf0f8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0;
    virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0() = 0;
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0;
    virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0; virtual void vf298() = 0;
    virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0;
    virtual void vf2e8() = 0; virtual void vf2f0() = 0; virtual void vf2f8() = 0;
    virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0;
    virtual void vf330() = 0; virtual void vf338() = 0; virtual void vf340() = 0;
    virtual void vf348() = 0; virtual void vf350() = 0; virtual void vf358() = 0;
    virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0;
    virtual void vf390() = 0; virtual void vf398() = 0; virtual void vf3a0() = 0;
    virtual void vf3a8() = 0; virtual void vf3b0() = 0; virtual void vf3b8() = 0;
    virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0;
    virtual void vf3f0() = 0; virtual void vf3f8() = 0; virtual void vf400() = 0;
    virtual void vf408() = 0; virtual void vf410() = 0; virtual void vf418() = 0;
    virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0;
    virtual void vf450() = 0; virtual void vf458() = 0; virtual void vf460() = 0;
    virtual void vf468() = 0; virtual void vf470() = 0; virtual void vf478() = 0;
    virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0;
    virtual void vf4b0() = 0; virtual void vf4b8() = 0; virtual void vf4c0() = 0;
    virtual void vf4c8() = 0; virtual void vf4d0() = 0; virtual void vf4d8() = 0;
    virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0;
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0;
    virtual void vf510() = 0; virtual void vf518() = 0; virtual void vf520() = 0;
    virtual void vf528() = 0; virtual void vf530() = 0; virtual void vf538() = 0;
    virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0;
    virtual void vf570() = 0; virtual void vf578() = 0; virtual void vf580() = 0;
    virtual void vf588() = 0; virtual void vf590() = 0; virtual void vf598() = 0;
    virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0;
    virtual void vf5d0() = 0; virtual void vf5d8() = 0; virtual void vf5e0() = 0;
    virtual void vf5e8() = 0; virtual void vf5f0() = 0; virtual void vf5f8() = 0;
    virtual void vf600() = 0;
    virtual bool IsLabel() = 0;                              // +0x608
    virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0;
    virtual void vf628() = 0;
    virtual bool IsProgressBar() = 0;                        // +0x630

    u8  pad_008[0x13c];
    int m_nBaseWide; // +0x144
    int m_nBaseTall; // +0x148
    u8  pad_14c[0x140];
    int m_nScaledLeft;   // +0x28c
    u32 pad_290;
    int m_nScaledRight;  // +0x294
    u8  pad_298[0x038];
    int m_nRawLeft;      // +0x2d0
    int m_nRawRight;     // +0x2d4

    inline void GetPosV(int& x, int& y);
    inline void SetSizeV(int w, int h);
};

struct HudElement
{
    u8         pad_00[0x28];
    PanelBase* m_pPanel; // +0x28
};

struct AnimSystem
{
    u8  pad_00[0x2e4];
    u16 symColor; // +0x2e4
    u8  pad_2e6[0x06];
    u16 symWide;  // +0x2ec
    u16 symTall;  // +0x2ee
};

struct Color32 { u8 r, g, b, a; };

} // namespace HudAnimApi

namespace HudAnimApi {

extern "C"
{
    extern IVGuiPanel* g_pVGuiPanel_ha;

    void AnimHudElementPos_ha(HudElement* self, int x, int y, float duration, u32 interp);
    AnimSystem* GetHudAnimSystem_ha();
    void CancelHudAnim_ha(AnimSystem* sys, PanelBase* panel, u16 sym, u16 flags);
    void StartHudAnimFloat_ha(AnimSystem* sys, PanelBase* panel, const char* prop, float target, float delay, float duration, u32 interp, float accel);
}

inline void PanelBase::GetPosV(int& x, int& y)
{
    IVGuiPanel* pV = g_pVGuiPanel_ha;
    pV->GetPos(GetVPanel(), x, y);
}

inline void PanelBase::SetSizeV(int w, int h)
{
    IVGuiPanel* pV = g_pVGuiPanel_ha;
    pV->SetSize(GetVPanel(), w, h);
}

// @decomp va=0x1409855d0 symbol=HudElement_AnimOffsetXY status=cleaned name=HudElement_AnimOffsetXY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_AnimOffsetXY(HudElement* self, int dx, int dy, float duration, u32 interp)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    AnimHudElementPos_ha(self, x + dx, y + dy, duration, interp);
}

// @decomp va=0x140985700 symbol=HudElement_AnimSetXKeepY status=cleaned name=HudElement_AnimSetXKeepY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_AnimSetXKeepY(HudElement* self, int newX, float duration, u32 interp)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    AnimHudElementPos_ha(self, newX, y, duration, interp);
}

// @decomp va=0x140985820 symbol=HudElement_AnimSetYKeepX status=cleaned name=HudElement_AnimSetYKeepX subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_AnimSetYKeepX(HudElement* self, int newY, float duration, u32 interp)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    AnimHudElementPos_ha(self, x, newY, duration, interp);
}

// @decomp va=0x140985940 symbol=HudElement_AnimOffsetXKeepY status=cleaned name=HudElement_AnimOffsetXKeepY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_AnimOffsetXKeepY(HudElement* self, int dx, float duration, u32 interp)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    AnimHudElementPos_ha(self, x + dx, y, duration, interp);
}

// @decomp va=0x140985a60 symbol=HudElement_AnimOffsetYKeepX status=cleaned name=HudElement_AnimOffsetYKeepX subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_AnimOffsetYKeepX(HudElement* self, int dy, float duration, u32 interp)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    AnimHudElementPos_ha(self, x, y + dy, duration, interp);
}

// @decomp va=0x1409867d0 symbol=HudElement_AnimProperty status=cleaned name=HudElement_AnimProperty subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_AnimProperty(HudElement* self, const char* prop, float target, float duration, float delay, u32 interp, float accel)
{
    if (interp <= 6)
    {
        StartHudAnimFloat_ha(GetHudAnimSystem_ha(), self->m_pPanel, prop, target, duration, delay, interp, accel);
    }
    else
    {
        DevWarning_8ddb70("Invalid animation interpolator (%d).", interp);
    }
}

// @decomp va=0x140985cb0 symbol=HudElement_AnimScaleXY status=cleaned name=HudElement_AnimScaleXY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_AnimScaleXY(HudElement* self, float sx, float sy, float duration, u32 interp)
{
    if (interp <= 6)
    {
        PanelBase* p1 = self->m_pPanel;
        AnimSystem* s1 = GetHudAnimSystem_ha();
        CancelHudAnim_ha(s1, p1, s1->symWide, 0xffff);
        PanelBase* p2 = self->m_pPanel;
        AnimSystem* s2 = GetHudAnimSystem_ha();
        CancelHudAnim_ha(s2, p2, s2->symTall, 0xffff);
        PanelBase* p3 = self->m_pPanel;
        float tw = static_cast<float>(p3->m_nBaseWide) * sx;
        StartHudAnimFloat_ha(GetHudAnimSystem_ha(), p3, "wide", tw, 0.0f, duration, interp, 1.0f);
        PanelBase* p4 = self->m_pPanel;
        float th = static_cast<float>(p4->m_nBaseTall) * sy;
        StartHudAnimFloat_ha(GetHudAnimSystem_ha(), p4, "tall", th, 0.0f, duration, interp, 1.0f);
    }
    else
    {
        DevWarning_8ddb70("Invalid animation interpolator (%d).", interp);
    }
}
} // namespace HudAnimApi