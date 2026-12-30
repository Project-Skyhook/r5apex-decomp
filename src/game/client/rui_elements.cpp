#include "vscript/client_script_class.h"
#include "vscript/script_cast.h"
#include "vscript/script_diagnostics.h"

using ClientScript::g_HudElemScriptClassDesc_142337A70;

// ---------------------------------------------------------------------------
// Source Engine scripted HUD element accessors, panel controls,
// auto-text helpers, label/button/list/progress-bar wrappers
// ---------------------------------------------------------------------------

class IHudAutoText
{
public:
    virtual void Destroy(int flags) = 0; // +0x00
    bool m_bEnabled;                     // +0x08
};

struct HudLabelTextData_t
{
    u8 pad00[0x48];
    int m_nTextWidth; // +0x48
};

class IVGuiScriptPanel
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void Repaint() = 0; // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0;
    virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0; virtual void vf68() = 0;
    virtual void vf70() = 0;
    virtual void RequestFocus(int direction) = 0; // +0x78
    virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual const char* GetName() = 0; // +0xc0
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0;
    virtual void SetVisible(bool bVisible) = 0; // +0x130
    virtual bool IsVisible() = 0; // +0x138
    virtual bool CanTakeFocus() = 0; // +0x140
    virtual bool IsMouseInputEnabled() = 0; // +0x148
    virtual void SetMouseInputEnabled(bool bState) = 0; // +0x150
    virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0;
    virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0;
    virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0;
    virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0;
    virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void SetEnabled(bool bState) = 0; // +0x1f0
    virtual bool IsEnabled() = 0; // +0x1f8
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0;
    virtual bool HasFocus() = 0; // +0x230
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
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0;
    virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0;
    virtual void vf3b8() = 0; virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0;
    virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0;
    virtual void vf418() = 0; virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0;
    virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0;
    virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0;
    virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0;
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0;
    virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0;
    virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0;
    virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0;
    virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0;
    virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0;
    virtual void vf5f8() = 0; virtual void vf600() = 0;
    virtual bool IsLabel() = 0; // +0x608
    virtual bool IsButton() = 0; // +0x610
    virtual bool IsDialogListButton() = 0; // +0x618
    virtual bool IsSliderControl() = 0; // +0x620
    virtual bool IsColoredPanel() = 0; // +0x628
    virtual bool IsProgressBar() = 0; // +0x630
    virtual bool IsList() = 0; // +0x638
    virtual bool IsListPanel() = 0; // +0x640
    virtual bool IsTextEntry() = 0; // +0x648
    virtual bool IsRichText() = 0; // +0x650
    virtual bool IsImagePanel() = 0; // +0x658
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
    virtual void vf820() = 0;
    virtual void RichTextScrollToEnd() = 0; // +0x828

    u8 pad08[0x100];
    u8 m_nPanelFlags;            // +0x108
    u8 pad109[0x33];
    int m_nBaseX;                // +0x13c
    int m_nBaseY;                // +0x140
    int m_nBaseWide;             // +0x144
    int m_nBaseTall;             // +0x148
    u8 pad14c[0x04];
    void* m_pScriptElements[16]; // +0x150
    u8 pad1d0[0x34];
    float m_flAlpha;             // +0x204
    u8 pad208[0x74];
    int m_nBarOrientation;       // +0x27c
    int m_nBarPad280;            // +0x280
    int m_nBarFillDirection;     // +0x284
    HudLabelTextData_t* m_pLabelTextData; // +0x288
    u8 pad290[0x70];
    u16 m_nListCount;            // +0x300
    u8 pad302[0x06];
    void* m_pLabelCallbackFn;    // +0x308
    void* m_pLabelCallbackUser;  // +0x310
    u8 pad318[0x190];
    int m_nDialogListIndex;      // +0x4a8
    u8 pad4ac[0xb4];
    int m_nDialogListCount;      // +0x560
};

struct CScriptHudHost
{
    u8 pad00[0xfa20];
    void* m_pScriptVM; // +0xfa20
    int m_nHudSlot;    // +0xfa28
};

struct CHudScriptElem
{
    u8 pad00[0x28];
    IVGuiScriptPanel* m_pPanel; // +0x28
    void* m_pScriptObject;      // +0x30
    CScriptHudHost* m_pHud;     // +0x38
    u8 pad40[0x60];
    bool m_bVisible;            // +0xa0
    u8 pad_a1[0x03];
    int m_nZPos;                // +0xa4
    u32 m_nElementFlags;        // +0xa8
    u8 pad_ac[0x11];
    bool m_bFlagBD;             // +0xbd
    u8 pad_be[0x5e];
    bool m_bHasEntity;          // +0x11c
    u8 pad11d;
    bool m_bHiddenByClamp;      // +0x11e
    u8 pad11f[0x15];
    u32 m_uColorRGBA;           // +0x134
    u8 pad138[0x20];
    IHudAutoText* m_pAutoText;  // +0x158
};

struct CHudAnimCtrl
{
    u8 pad00[0x2e4];
    u16 m_nColorSym; // +0x2e4
};

struct ScriptPairResult_t
{
    u64 m_uHandle; // +0x00
    u32 m_uPad;    // +0x08
    u32 m_uFlags;  // +0x0c
};

extern "C" {
extern const char g_szEnableAutoTextErr[];
extern const char g_szDisableAutoTextErr[];

void CScriptHudHost_DestroyElem(CScriptHudHost* pHud, CHudScriptElem* pElem);
void HudLabel_OnTextUpdate(IVGuiScriptPanel* pPanel, void* pArg, CHudScriptElem* pElem);
float ProgressBar_GetProgress(IVGuiScriptPanel* pPanel);
ScriptPairResult_t* HudElem_GetSizeImpl(CHudScriptElem* self, ScriptPairResult_t* pOut);
ScriptPairResult_t* HudElem_GetPosImpl(CHudScriptElem* self, ScriptPairResult_t* pOut);
ScriptPairResult_t* HudElem_GetAbsPosImpl(CHudScriptElem* self, ScriptPairResult_t* pOut);
ScriptPairResult_t* HudElem_GetScreenSizeImpl(CHudScriptElem* self, ScriptPairResult_t* pOut);
ScriptPairResult_t* HudElem_GetBasePosImpl(CHudScriptElem* self, ScriptPairResult_t* pOut);
ScriptPairResult_t* HudElem_GetBaseSizeImpl(CHudScriptElem* self, ScriptPairResult_t* pOut);
ScriptPairResult_t* HudElem_GetColorImpl(CHudScriptElem* self, ScriptPairResult_t* pOut);
void HudElem_ApplyColorImpl(CHudScriptElem* self, u32 uColorRGBA);
CHudAnimCtrl* HudElem_GetAnimCtrl();
void HudAnimCtrl_CancelAnim(CHudAnimCtrl* pCtrl, IVGuiScriptPanel* pPanel, u16 nSym, u16 nAll);
float HudElem_GetFloat_9830e0(CHudScriptElem* self);
bool DialogListButton_IsActive(IVGuiScriptPanel* pPanel);
bool HudElem_GetBool_9844f0(CHudScriptElem* self);
bool HudElem_GetBool_984580(CHudScriptElem* self);
const char* HudElem_GetStr_984a20(CHudScriptElem* self);
const char* HudElem_GetStr_984ad0(CHudScriptElem* self);
float HudElem_GetScaleXImpl(CHudScriptElem* self);
float HudElem_GetScaleYImpl(CHudScriptElem* self);
const char* HudElem_GetTextEntryStrImpl(CHudScriptElem* self);
void TextEntry_SetFocus(IVGuiScriptPanel* pPanel, bool bFocus);
void Panel_SetRuiStateA(IVGuiScriptPanel* pPanel, int nA, bool bB);
void Panel_ClearRuiState(IVGuiScriptPanel* pPanel);
}

static DECOMP_FORCEINLINE CHudScriptElem* CastHudElem(void* pObj)
{
    if (!pObj)
        return nullptr;
    return ScriptNative::Cast<CHudScriptElem>(pObj, pObj, &g_HudElemScriptClassDesc_142337A70);
}

// @decomp va=0x14097da40 symbol=HudElem_Destroy_Script status=cleaned name=sub_14097da40 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Destroy_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        CScriptHudHost_DestroyElem(pElem->m_pHud, pElem);
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x14097da90 symbol=CClientScriptHudElement_SetPanel status=cleaned name=sub_14097da90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetPanel(CHudScriptElem* self, IVGuiScriptPanel* pNewPanel)
{
    if (self->m_pAutoText)
    {
        self->m_pAutoText->Destroy(1);
        self->m_pAutoText = nullptr;
    }
    if (self->m_pPanel)
    {
        self->m_pPanel->m_pScriptElements[self->m_pHud->m_nHudSlot] = nullptr;
    }
    self->m_pPanel = pNewPanel;
    if (pNewPanel)
    {
        pNewPanel->m_pScriptElements[self->m_pHud->m_nHudSlot] = self;
    }
}

// @decomp va=0x14097db10 symbol=HudElem_Show_Script status=cleaned name=sub_14097db10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Show_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        pElem->m_bVisible = true;
        bool bShouldShow = !pElem->m_bHiddenByClamp;
        if (bShouldShow != pElem->m_pPanel->IsVisible())
        {
            pElem->m_pPanel->SetVisible(bShouldShow);
        }
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x14097db90 symbol=CClientScriptHudElement_Show status=cleaned name=sub_14097db90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_Show(CHudScriptElem* self)
{
    self->m_bVisible = true;
    bool bShouldShow = !self->m_bHiddenByClamp;
    if (bShouldShow != self->m_pPanel->IsVisible())
    {
        self->m_pPanel->SetVisible(bShouldShow);
    }
}

// @decomp va=0x14097dbe0 symbol=HudElem_Hide_Script status=cleaned name=sub_14097dbe0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Hide_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        pElem->m_bVisible = false;
        if (pElem->m_pPanel->IsVisible())
        {
            pElem->m_pPanel->SetVisible(false);
        }
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x14097dc50 symbol=CClientScriptHudElement_Hide status=cleaned name=sub_14097dc50 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_Hide(CHudScriptElem* self)
{
    self->m_bVisible = false;
    if (self->m_pPanel->IsVisible())
    {
        self->m_pPanel->SetVisible(false);
    }
}

// @decomp va=0x14097dd20 symbol=CClientScriptHudElement_SetVisible status=cleaned name=sub_14097dd20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetVisible(CHudScriptElem* self, bool bVisible)
{
    self->m_bVisible = bVisible;
    bool bShouldShow = bVisible && !self->m_bHiddenByClamp;
    if (bShouldShow != self->m_pPanel->IsVisible())
    {
        self->m_pPanel->SetVisible(bShouldShow);
    }
}

// @decomp va=0x14097ddc0 symbol=CClientScriptHudElement_UpdateVisibility status=cleaned name=sub_14097ddc0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_UpdateVisibility(CHudScriptElem* self)
{
    bool bShouldShow = self->m_bVisible && !self->m_bHiddenByClamp;
    if (bShouldShow != self->m_pPanel->IsVisible())
    {
        self->m_pPanel->SetVisible(bShouldShow);
    }
}

// @decomp va=0x14097de70 symbol=HudElem_GetZPos_Script status=cleaned name=sub_14097de70 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_GetZPos_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_nZPos;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x14097dec0 symbol=HudElem_IsVisible_Script status=cleaned name=sub_14097dec0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_IsVisible_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pPanel->IsVisible();
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x14097df20 symbol=HudElem_IsMouseInputEnabled_Script status=cleaned name=sub_14097df20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_IsMouseInputEnabled_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pPanel->IsMouseInputEnabled();
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x14097dfc0 symbol=HudElem_GetName_Script status=cleaned name=sub_14097dfc0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* HudElem_GetName_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pPanel->GetName();
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return "";
}

// @decomp va=0x14097eb60 symbol=HudElem_EnableAutoText_Script status=cleaned name=sub_14097eb60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_EnableAutoText_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (!pElem->m_pAutoText)
        {
            DevWarning_8ddb70(g_szEnableAutoTextErr);
            return;
        }
        pElem->m_pAutoText->m_bEnabled = true;
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x14097ebe0 symbol=HudElem_DisableAutoText_Script status=cleaned name=sub_14097ebe0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_DisableAutoText_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (!pElem->m_pAutoText)
        {
            DevWarning_8ddb70(g_szDisableAutoTextErr);
            return;
        }
        pElem->m_pAutoText->m_bEnabled = false;
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x14097ec60 symbol=HudElem_IsAutoTextEnabled_Script status=cleaned name=sub_14097ec60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_IsAutoTextEnabled_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pAutoText && pElem->m_pAutoText->m_bEnabled;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x14097ecd0 symbol=HudElem_EnableLabelCallback_Script status=cleaned name=sub_14097ecd0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_EnableLabelCallback_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (pElem->m_pPanel->IsLabel())
        {
            IVGuiScriptPanel* pPanel = pElem->m_pPanel;
            pPanel->m_pLabelCallbackFn = (void*)&HudLabel_OnTextUpdate;
            pPanel->m_pLabelCallbackUser = pElem;
            HudLabel_OnTextUpdate(pPanel, pPanel->m_pLabelTextData, pElem);
        }
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x14097ed50 symbol=CClientScriptHudElement_EnableLabelCallback status=cleaned name=sub_14097ed50 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_EnableLabelCallback(CHudScriptElem* self)
{
    if (self->m_pPanel->IsLabel())
    {
        IVGuiScriptPanel* pPanel = self->m_pPanel;
        pPanel->m_pLabelCallbackFn = (void*)&HudLabel_OnTextUpdate;
        pPanel->m_pLabelCallbackUser = self;
        HudLabel_OnTextUpdate(pPanel, pPanel->m_pLabelTextData, self);
    }
}

// @decomp va=0x14097eda0 symbol=HudElem_DisableLabelCallback_Script status=cleaned name=sub_14097eda0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_DisableLabelCallback_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (pElem->m_pPanel->IsLabel())
        {
            IVGuiScriptPanel* pPanel = pElem->m_pPanel;
            pPanel->m_pLabelCallbackFn = nullptr;
            pPanel->m_pLabelCallbackUser = nullptr;
        }
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x14097ee10 symbol=CClientScriptHudElement_DisableLabelCallback status=cleaned name=sub_14097ee10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_DisableLabelCallback(CHudScriptElem* self)
{
    if (self->m_pPanel->IsLabel())
    {
        IVGuiScriptPanel* pPanel = self->m_pPanel;
        pPanel->m_pLabelCallbackFn = nullptr;
        pPanel->m_pLabelCallbackUser = nullptr;
    }
}

// @decomp va=0x14097eea0 symbol=HudElem_IsLabel_Script status=cleaned name=sub_14097eea0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_IsLabel_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pPanel->IsLabel();
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x14097ef00 symbol=HudElem_IsImagePanel_Script status=cleaned name=sub_14097ef00 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_IsImagePanel_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pPanel->IsImagePanel();
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x14097f0d0 symbol=HudElem_GetSize_Script status=cleaned name=sub_14097f0d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE ScriptPairResult_t* HudElem_GetSize_Script(ScriptPairResult_t* pOut, void* pObj)
{
    if (pObj)
    {
        CHudScriptElem* pElem = ScriptNative::Cast<CHudScriptElem>(pOut, pObj, &g_HudElemScriptClassDesc_142337A70);
        if (pElem)
        {
            HudElem_GetSizeImpl(pElem, pOut);
            return pOut;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    pOut->m_uFlags = 0;
    pOut->m_uHandle = 0;
    return pOut;
}

// @decomp va=0x14097f330 symbol=HudElem_GetPos_Script status=cleaned name=sub_14097f330 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE ScriptPairResult_t* HudElem_GetPos_Script(ScriptPairResult_t* pOut, void* pObj)
{
    if (pObj)
    {
        CHudScriptElem* pElem = ScriptNative::Cast<CHudScriptElem>(pOut, pObj, &g_HudElemScriptClassDesc_142337A70);
        if (pElem)
        {
            HudElem_GetPosImpl(pElem, pOut);
            return pOut;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    pOut->m_uFlags = 0;
    pOut->m_uHandle = 0;
    return pOut;
}

// @decomp va=0x14097f5b0 symbol=HudElem_GetAbsPos_Script status=cleaned name=sub_14097f5b0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE ScriptPairResult_t* HudElem_GetAbsPos_Script(ScriptPairResult_t* pOut, void* pObj)
{
    if (pObj)
    {
        CHudScriptElem* pElem = ScriptNative::Cast<CHudScriptElem>(pOut, pObj, &g_HudElemScriptClassDesc_142337A70);
        if (pElem)
        {
            HudElem_GetAbsPosImpl(pElem, pOut);
            return pOut;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    pOut->m_uFlags = 0;
    pOut->m_uHandle = 0;
    return pOut;
}

// @decomp va=0x14097f690 symbol=HudElem_GetScreenSize_Script status=cleaned name=sub_14097f690 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE ScriptPairResult_t* HudElem_GetScreenSize_Script(ScriptPairResult_t* pOut, void* pObj)
{
    if (pObj)
    {
        CHudScriptElem* pElem = ScriptNative::Cast<CHudScriptElem>(pOut, pObj, &g_HudElemScriptClassDesc_142337A70);
        if (pElem)
        {
            HudElem_GetScreenSizeImpl(pElem, pOut);
            return pOut;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    pOut->m_uFlags = 0;
    pOut->m_uHandle = 0;
    return pOut;
}

// @decomp va=0x14097f770 symbol=HudElem_GetBaseWidth_Script status=cleaned name=sub_14097f770 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_GetBaseWidth_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pPanel->m_nBaseWide;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x14097f7c0 symbol=HudElem_GetBaseHeight_Script status=cleaned name=sub_14097f7c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_GetBaseHeight_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pPanel->m_nBaseTall;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x14097f810 symbol=HudElem_GetBasePos_Script status=cleaned name=sub_14097f810 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE ScriptPairResult_t* HudElem_GetBasePos_Script(ScriptPairResult_t* pOut, void* pObj)
{
    if (pObj)
    {
        CHudScriptElem* pElem = ScriptNative::Cast<CHudScriptElem>(pOut, pObj, &g_HudElemScriptClassDesc_142337A70);
        if (pElem)
        {
            HudElem_GetBasePosImpl(pElem, pOut);
            return pOut;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    pOut->m_uFlags = 0;
    pOut->m_uHandle = 0;
    return pOut;
}

// @decomp va=0x14097f8c0 symbol=HudElem_GetBaseSize_Script status=cleaned name=sub_14097f8c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE ScriptPairResult_t* HudElem_GetBaseSize_Script(ScriptPairResult_t* pOut, void* pObj)
{
    if (pObj)
    {
        CHudScriptElem* pElem = ScriptNative::Cast<CHudScriptElem>(pOut, pObj, &g_HudElemScriptClassDesc_142337A70);
        if (pElem)
        {
            HudElem_GetBaseSizeImpl(pElem, pOut);
            return pOut;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    pOut->m_uFlags = 0;
    pOut->m_uHandle = 0;
    return pOut;
}

// @decomp va=0x14097fc40 symbol=HudElem_GetBarProgress_Script status=cleaned name=sub_14097fc40 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float HudElem_GetBarProgress_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (!pElem->m_pPanel->IsProgressBar())
        {
            DevWarning_8ddb70("Hud element is not a progress bar. (%s)", pElem->m_pPanel->GetName());
            return 0.0f;
        }
        return ProgressBar_GetProgress(pElem->m_pPanel);
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0.0f;
}

// @decomp va=0x14097fcc0 symbol=CClientScriptHudElement_GetBarProgress status=cleaned name=sub_14097fcc0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float CClientScriptHudElement_GetBarProgress(CHudScriptElem* self)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        DevWarning_8ddb70("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return 0.0f;
    }
    return ProgressBar_GetProgress(self->m_pPanel);
}

// @decomp va=0x14097ffd0 symbol=CClientScriptHudElement_SetBarFillDirection status=cleaned name=sub_14097ffd0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetBarFillDirection(CHudScriptElem* self, u32 nDir)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        DevWarning_8ddb70("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return;
    }
    self->m_pPanel->m_nBarFillDirection = (nDir < 4u) ? (int)nDir : 0;
}

// @decomp va=0x140980070 symbol=CClientScriptHudElement_SetBarOrientation status=cleaned name=sub_140980070 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetBarOrientation(CHudScriptElem* self, u32 nDir)
{
    if (!self->m_pPanel->IsProgressBar())
    {
        DevWarning_8ddb70("Hud element is not a progress bar. (%s)", self->m_pPanel->GetName());
        return;
    }
    self->m_pPanel->m_nBarOrientation = (nDir < 4u) ? (int)nDir : 0;
}

// @decomp va=0x1409805a0 symbol=HudElem_GetBaseX_Script status=cleaned name=sub_1409805a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_GetBaseX_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pPanel->m_nBaseX;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x1409805f0 symbol=HudElem_GetBaseY_Script status=cleaned name=sub_1409805f0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_GetBaseY_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pPanel->m_nBaseY;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x140980ae0 symbol=HudElem_ResetAlpha_Script status=cleaned name=sub_140980ae0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_ResetAlpha_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        pElem->m_pPanel->m_flAlpha = 255.0f;
        pElem->m_nElementFlags &= ~0x10u;
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x1409812d0 symbol=HudElem_GetFlagBD_Script status=cleaned name=sub_1409812d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_GetFlagBD_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_bFlagBD;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x1409817e0 symbol=HudElem_ResetColor_Script status=cleaned name=sub_1409817e0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_ResetColor_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        HudElem_ApplyColorImpl(pElem, pElem->m_uColorRGBA);
        IVGuiScriptPanel* pPanel = pElem->m_pPanel;
        CHudAnimCtrl* pCtrl = HudElem_GetAnimCtrl();
        HudAnimCtrl_CancelAnim(pCtrl, pPanel, pCtrl->m_nColorSym, 0xFFFF);
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140982080 symbol=HudElem_GetColorAlpha_Script status=cleaned name=sub_140982080 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_GetColorAlpha_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return (int)(u8)(pElem->m_uColorRGBA >> 24);
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x1409828c0 symbol=HudElem_GetColor_Script status=cleaned name=sub_1409828c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE ScriptPairResult_t* HudElem_GetColor_Script(ScriptPairResult_t* pOut, void* pObj)
{
    if (pObj)
    {
        CHudScriptElem* pElem = ScriptNative::Cast<CHudScriptElem>(pOut, pObj, &g_HudElemScriptClassDesc_142337A70);
        if (pElem)
        {
            HudElem_GetColorImpl(pElem, pOut);
            return pOut;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    pOut->m_uFlags = 0;
    pOut->m_uHandle = 0;
    return pOut;
}

// @decomp va=0x140982b50 symbol=HudElem_GetAlpha_Script status=cleaned name=sub_140982b50 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_GetAlpha_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return (int)pElem->m_pPanel->m_flAlpha;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x140982c80 symbol=HudElem_GetTextWidth_Script status=cleaned name=sub_140982c80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_GetTextWidth_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (!pElem->m_pPanel->IsLabel())
        {
            DevWarning_8ddb70("GetTextWidth() - Not valid on non-label element '%s'.", pElem->m_pPanel->GetName());
            return 0;
        }
        return pElem->m_pPanel->m_pLabelTextData->m_nTextWidth;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x1409830a0 symbol=HudElem_GetFloat_9830a0 status=cleaned name=sub_1409830a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float HudElem_GetFloat_9830a0(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return HudElem_GetFloat_9830e0(pElem);
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0.0f;
}

// @decomp va=0x140983380 symbol=HudElem_GetDialogListCount_Script status=cleaned name=sub_140983380 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_GetDialogListCount_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (!pElem->m_pPanel->IsDialogListButton())
        {
            DevWarning_8ddb70("No DialogListButton element with name '%s'.", pElem->m_pPanel->GetName());
            return 0;
        }
        return pElem->m_pPanel->m_nDialogListCount;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x140983400 symbol=HudElem_GetDialogListIndex_Script status=cleaned name=sub_140983400 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_GetDialogListIndex_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (!pElem->m_pPanel->IsDialogListButton())
        {
            DevWarning_8ddb70("No DialogListButton element with name '%s'.", pElem->m_pPanel->GetName());
            return 0;
        }
        return pElem->m_pPanel->m_nDialogListIndex;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return -1;
}

// @decomp va=0x140983680 symbol=HudElem_IsDialogListActive_Script status=cleaned name=sub_140983680 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_IsDialogListActive_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (!pElem->m_pPanel->IsDialogListButton())
        {
            DevWarning_8ddb70("No DialogListButton element with name '%s'.", pElem->m_pPanel->GetName());
            return false;
        }
        return DialogListButton_IsActive(pElem->m_pPanel);
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x1409844b0 symbol=HudElem_GetBool_9844b0 status=cleaned name=sub_1409844b0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_GetBool_9844b0(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return HudElem_GetBool_9844f0(pElem);
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x140984540 symbol=HudElem_GetBool_984540 status=cleaned name=sub_140984540 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_GetBool_984540(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return HudElem_GetBool_984580(pElem);
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x140984800 symbol=HudElem_GetListCount_Script status=cleaned name=sub_140984800 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_GetListCount_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (!pElem->m_pPanel->IsList())
        {
            DevWarning_8ddb70("Hud element is not a list. (%s)", pElem->m_pPanel->GetName());
            return 0;
        }
        return pElem->m_pPanel->m_nListCount;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x1409849e0 symbol=HudElem_GetStr_9849e0 status=cleaned name=sub_1409849e0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* HudElem_GetStr_9849e0(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return HudElem_GetStr_984a20(pElem);
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return nullptr;
}

// @decomp va=0x140984a90 symbol=HudElem_GetStr_984a90 status=cleaned name=sub_140984a90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* HudElem_GetStr_984a90(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return HudElem_GetStr_984ad0(pElem);
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return nullptr;
}

// @decomp va=0x1409850f0 symbol=HudElem_GetScaleX_Script status=cleaned name=sub_1409850f0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float HudElem_GetScaleX_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return HudElem_GetScaleXImpl(pElem);
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0.0f;
}

// @decomp va=0x1409851a0 symbol=HudElem_GetScaleY_Script status=cleaned name=sub_1409851a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE float HudElem_GetScaleY_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return HudElem_GetScaleYImpl(pElem);
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return 0.0f;
}

// @decomp va=0x140987030 symbol=HudElem_IsEnabled_Script status=cleaned name=sub_140987030 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_IsEnabled_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pPanel->IsEnabled();
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x1409870f0 symbol=HudElem_HasFocus_Script status=cleaned name=sub_1409870f0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_HasFocus_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return pElem->m_pPanel->HasFocus();
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x140987150 symbol=HudElem_RequestFocus_Script status=cleaned name=sub_140987150 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudElem_RequestFocus_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (pElem->m_pPanel->CanTakeFocus())
        {
            pElem->m_pPanel->RequestFocus(0);
            return true;
        }
        return false;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return false;
}

// @decomp va=0x1409871f0 symbol=HudElem_SetPanelFlag10_Script status=cleaned name=sub_1409871f0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_SetPanelFlag10_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        pElem->m_pPanel->m_nPanelFlags |= 0x10;
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140987240 symbol=HudElem_ClearPanelFlag10_Script status=cleaned name=sub_140987240 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_ClearPanelFlag10_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        pElem->m_pPanel->m_nPanelFlags &= 0xEF;
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140987620 symbol=HudElem_GetTextEntryStr_Script status=cleaned name=sub_140987620 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* HudElem_GetTextEntryStr_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        return HudElem_GetTextEntryStrImpl(pElem);
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return "";
}

// @decomp va=0x140987900 symbol=HudElem_FocusTextEntry_Script status=cleaned name=sub_140987900 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_FocusTextEntry_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (!pElem->m_pPanel->IsTextEntry())
        {
            DevWarning_8ddb70("No text entry element with name '%s'.", pElem->m_pPanel->GetName());
            return;
        }
        TextEntry_SetFocus(pElem->m_pPanel, true);
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x1409879d0 symbol=HudElem_RichTextScrollToEnd_Script status=cleaned name=sub_1409879d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_RichTextScrollToEnd_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        if (pElem->m_pPanel->IsRichText())
        {
            pElem->m_pPanel->RichTextScrollToEnd();
        }
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140987f70 symbol=HudElem_SetRuiStateA_Script status=cleaned name=sub_140987f70 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_SetRuiStateA_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        Panel_SetRuiStateA(pElem->m_pPanel, 1, true);
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}

// @decomp va=0x140987fc0 symbol=HudElem_ClearRuiState_Script status=cleaned name=sub_140987fc0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_ClearRuiState_Script(void* pObj)
{
    CHudScriptElem* pElem = CastHudElem(pObj);
    if (pElem)
    {
        Panel_ClearRuiState(pElem->m_pPanel);
        return;
    }
    DevWarning_8ddb70("First parameter is not a hud element");
}
