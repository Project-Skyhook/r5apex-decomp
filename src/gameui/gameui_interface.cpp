#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine GameUI interface, loading progress, and BaseModUI panels
// ---------------------------------------------------------------------------

struct CGameUI
{
    void* vftable;
    void* m_pFactory;
    u8 pad10[0x18c];
    bool m_bShowingLoadScreen; // +0x19c
};

struct CGameUIPostInitObj
{
    u8 pad0[0x10];
    bool m_bInitialized;
};

struct CLoadingProgressData
{
    u8 pad0[0x200];
    char m_szSpTextTitle[0x100]; // +0x200
    char m_szSpTextDesc[0x100];  // +0x300
    int m_nBackgroundType;       // +0x400
    bool m_bFadeoutEnabled;      // +0x404
    bool m_bDetenteActive;       // +0x405
    bool m_bSpTextActive;        // +0x406
    bool m_bSpTextFlag;          // +0x407
};

struct CBaseModPanelMgr
{
    u8 pad0[0x310];
    s64 m_hConfirmationPanel;    // +0x310
    s64 m_hLoadingProgressPanel; // +0x318
};

class IVGuiHandleMgr
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0;
    virtual void* HandleToPanel(s64 hPanel) = 0; // +0x98
};

class IVGuiIPanelGameUI
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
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
    virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void* GetPanel(void* vpanel, const char* moduleName) = 0; // +0x270
};

class IBaseModSubPanel
{
public:
    virtual void Destroy(int flags) = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0;
    virtual void ReleaseResource(int handle) = 0; // +0x58
};

class ILoadingDiscPanel
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0;
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0; virtual void vfc0() = 0;
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void Destroy(int flags) = 0; // +0x128
    virtual void vf130() = 0; virtual void vf138() = 0; virtual void vf140() = 0; virtual void vf148() = 0;
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void SetParent(void* pParent) = 0; // +0x188

    u8 pad08[0x2d0];
    ILoadingDiscPanel* m_pChildPanel; // +0x2d8
};

struct CLoadingDisc
{
    void* vftable;
    ILoadingDiscPanel* m_pLoadingPanel; // +0x08
    ILoadingDiscPanel* m_pPausedPanel;  // +0x10
};

class IVGuiLocalizeGameUI
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0;
    virtual const wchar_t* Find(const char* tokenName) = 0; // +0x58
    virtual void vf60() = 0; virtual void vf68() = 0;
    virtual void ConvertUnicodeToANSI(const wchar_t* unicode, char* ansi, int ansiBufferSize) = 0; // +0x70
};

class IVGuiButton
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void SetEnabled(bool bState) = 0; // +0x1f0
    virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0;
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
    virtual void vf5d8() = 0;
    virtual void OnSliderActivated() = 0; // +0x5e0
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
    virtual void vf788() = 0; virtual void vf790() = 0; virtual void vf798() = 0; virtual void vf7a0() = 0;
    virtual void vf7a8() = 0; virtual void vf7b0() = 0; virtual void vf7b8() = 0; virtual void vf7c0() = 0;
    virtual void vf7c8() = 0; virtual void vf7d0() = 0; virtual void vf7d8() = 0; virtual void vf7e0() = 0;
    virtual void vf7e8() = 0; virtual void vf7f0() = 0; virtual void vf7f8() = 0; virtual void vf800() = 0;
    virtual void vf808() = 0; virtual void vf810() = 0; virtual void vf818() = 0; virtual void vf820() = 0;
    virtual void vf828() = 0; virtual void vf830() = 0; virtual void vf838() = 0; virtual void vf840() = 0;
    virtual void vf848() = 0; virtual void vf850() = 0; virtual void vf858() = 0; virtual void vf860() = 0;
    virtual void vf868() = 0;
    virtual void UpdateSelection(void* pArg) = 0; // +0x870
    virtual void vf878() = 0; virtual void vf880() = 0; virtual void vf888() = 0; virtual void vf890() = 0;
    virtual void vf898() = 0; virtual void vf8a0() = 0; virtual void vf8a8() = 0; virtual void vf8b0() = 0;
    virtual void vf8b8() = 0; virtual void vf8c0() = 0; virtual void vf8c8() = 0; virtual void vf8d0() = 0;
    virtual void vf8d8() = 0; virtual void vf8e0() = 0; virtual void vf8e8() = 0; virtual void vf8f0() = 0;
    virtual void vf8f8() = 0; virtual void vf900() = 0; virtual void vf908() = 0; virtual void vf910() = 0;
    virtual void vf918() = 0;
    virtual void RefreshBindings() = 0; // +0x920
    virtual void vf928() = 0; virtual void vf930() = 0; virtual void vf938() = 0; virtual void vf940() = 0;
    virtual void vf948() = 0; virtual void vf950() = 0; virtual void vf958() = 0; virtual void vf960() = 0;
    virtual void vf968() = 0; virtual void vf970() = 0; virtual void vf978() = 0; virtual void vf980() = 0;
    virtual void vf988() = 0; virtual void vf990() = 0; virtual void vf998() = 0; virtual void vf9a0() = 0;
    virtual void SetControlState(int state, bool bFlag) = 0; // +0x9a8

    u8 pad08[0x2cb];
    bool m_bSliderSuppressed; // +0x2d3
    u8 pad2d4[0x11c];
    IVGuiButton* m_pBindingsList; // +0x3f0
    u8 pad3f8[0x8d];
    bool m_bStateDirty; // +0x485
};

extern "C" {
extern void* g_pLoadingBackgroundDialog;
extern CLoadingProgressData* g_pLoadingProgressData;
extern CBaseModPanelMgr* g_pBaseModPanelMgr;
extern void* g_pGameUIFactoryGlobal;
extern u8 g_GameUIGlobalInstance[];
extern IVGuiHandleMgr* g_pVGuiHandleMgr;
extern IVGuiIPanelGameUI* g_pVGuiIPanelGameUI;
extern const char g_szGameUIModuleName[];
extern bool g_bGameUIShutdown;
extern IBaseModSubPanel* g_pGameUISubPanel;
extern IBaseModSubPanel* g_pGameUIResourceMgr;
extern bool g_bGameUIResourceActive;
extern int g_nGameUIResourceHandle;
extern IVGuiLocalizeGameUI* g_pGameUILocalize;
extern const wchar_t g_wszEmptyDemoStr[];
extern u8 g_TypeDesc_Panel[];
extern u8 g_TypeDesc_Button[];

CGameUIPostInitObj* GameUI_GetPostInitObj();
int BaseModPanelMgr_GetActiveScreenType(CBaseModPanelMgr* pMgr);
void GameUI_CopyString(char* pDest, const char* pSrc, int maxLen);
void GameUI_PreTransitionCleanup();
void LoadingProgress_TransitionToMainMenu(void* pPanel);
void* DynamicCast_RTTI(void* pObj, int vfDelta, void* pSrcType, void* pDstType, int isReference);
void* GameUI_GetBaseAnimMap();
void* GameUI_FindOrCreateAnimMap(void* pBaseMap, const char* pszClassName);
void BasePanel_OnCursorExited(IVGuiButton* self);
void BasePanel_ApplySettings(IVGuiButton* self);
void VideoOptions_Refresh(IVGuiButton* self);
void SliderControl_BaseVFunc(IVGuiButton* self);
void SliderControl_UpdateThumb(IVGuiButton* self, bool bForce);
void CPlayerList_BaseVFunc(IVGuiButton* self, void* pArg);
void BaseModButton_PostStateChange(IVGuiButton* self);
}

// @decomp va=0x140923350 symbol=CGameUI_ShowingLoadScreen status=cleaned name=CGameUI::ShowingLoadScreen subsys=client_entities
extern "C" DECOMP_NOINLINE bool CGameUI_ShowingLoadScreen(CGameUI* self)
{
    return self->m_bShowingLoadScreen;
}

// @decomp va=0x140923d40 symbol=CGameUI_SetLoadingBackgroundDialog status=cleaned name=CGameUI::SetLoadingBackgroundDialog subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_SetLoadingBackgroundDialog(CGameUI* self, void* pPanel)
{
    (void)self;
    g_pLoadingBackgroundDialog = pPanel;
}

// @decomp va=0x140924bc0 symbol=CGameUI_SetLoadingProgressFadeoutEnabled status=cleaned name=CGameUI::SetLoadingProgressFadeoutEnabled subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_SetLoadingProgressFadeoutEnabled(CGameUI* self, bool bEnabled)
{
    (void)self;
    g_pLoadingProgressData->m_bFadeoutEnabled = bEnabled;
}

// @decomp va=0x140924bd0 symbol=CGameUI_SetLoadingProgressBackground status=cleaned name=CGameUI::SetLoadingProgressBackground subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_SetLoadingProgressBackground(CGameUI* self, int nType)
{
    (void)self;
    g_pLoadingProgressData->m_nBackgroundType = nType;
}

// @decomp va=0x140924c30 symbol=CGameUI_ClearLoadingProgressDetente status=cleaned name=CGameUI::ClearLoadingProgressDetente subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_ClearLoadingProgressDetente(CGameUI* self)
{
    (void)self;
    g_pLoadingProgressData->m_bDetenteActive = false;
}

// @decomp va=0x140924cb0 symbol=CGameUI_ClearLoadingProgressSpText status=cleaned name=CGameUI::ClearLoadingProgressSpText subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_ClearLoadingProgressSpText(CGameUI* self)
{
    (void)self;
    g_pLoadingProgressData->m_bSpTextActive = false;
}

// @decomp va=0x140923d20 symbol=CGameUI_PostInit status=cleaned name=CGameUI::PostInit subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_PostInit()
{
    GameUI_GetPostInitObj()->m_bInitialized = true;
}

// @decomp va=0x140923d50 symbol=CGameUI_Connect status=cleaned name=CGameUI::Connect subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_Connect(CGameUI* self, void* pFactory)
{
    self->m_pFactory = pFactory;
    g_pGameUIFactoryGlobal = g_GameUIGlobalInstance;
}

// @decomp va=0x140924c40 symbol=CGameUI_SetLoadingProgressSpText status=cleaned name=CGameUI::SetLoadingProgressSpText subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_SetLoadingProgressSpText(CGameUI* self, const char* pszTitle, const char* pszDesc, bool bFlag)
{
    (void)self;
    CLoadingProgressData* pData = g_pLoadingProgressData;
    GameUI_CopyString(pData->m_szSpTextTitle, pszTitle, 0x100);
    GameUI_CopyString(pData->m_szSpTextDesc, pszDesc, 0x100);
    pData->m_bSpTextFlag = bFlag;
    pData->m_bSpTextActive = true;
}

// @decomp va=0x140923db0 symbol=CGameUI_Shutdown status=cleaned name=CGameUI::Shutdown subsys=client_entities
extern "C" DECOMP_NOINLINE void CGameUI_Shutdown()
{
    if (!g_bGameUIShutdown)
    {
        g_bGameUIShutdown = true;
        if (g_pGameUISubPanel)
        {
            g_pGameUISubPanel->Destroy(1);
        }
        g_pGameUISubPanel = nullptr;
    }
    if (g_pGameUIResourceMgr && g_bGameUIResourceActive)
    {
        g_pGameUIResourceMgr->ReleaseResource(g_nGameUIResourceHandle);
        g_nGameUIResourceHandle = -1;
        g_bGameUIResourceActive = false;
    }
}

// @decomp va=0x14074e240 symbol=CLoadingDisc_GetLoadingVPANEL status=cleaned name=CLoadingDisc::GetLoadingVPANEL subsys=client_entities
extern "C" DECOMP_NOINLINE void* CLoadingDisc_GetLoadingVPANEL(CLoadingDisc* self)
{
    if (self->m_pLoadingPanel && self->m_pLoadingPanel->m_pChildPanel)
    {
        return self->m_pLoadingPanel->m_pChildPanel->GetVPanel();
    }
    return nullptr;
}

// @decomp va=0x14074df60 symbol=CLoadingDisc_Destroy status=cleaned name=CLoadingDisc::Destroy subsys=client_entities
extern "C" DECOMP_NOINLINE void CLoadingDisc_Destroy(CLoadingDisc* self)
{
    if (self->m_pLoadingPanel)
    {
        self->m_pLoadingPanel->SetParent(nullptr);
        if (self->m_pLoadingPanel)
        {
            self->m_pLoadingPanel->Destroy(1);
        }
    }
    if (self->m_pPausedPanel)
    {
        self->m_pPausedPanel->SetParent(nullptr);
        if (self->m_pPausedPanel)
        {
            self->m_pPausedPanel->Destroy(1);
        }
    }
}

// @decomp va=0x1409a22a0 symbol=KeyboardBindingsPanel_RefreshBindings status=cleaned name=KeyboardBindingsPanel::vfunc_265 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void KeyboardBindingsPanel_RefreshBindings(IVGuiButton* self)
{
    self->m_pBindingsList->RefreshBindings();
}

// @decomp va=0x14094f9b0 symbol=SliderControl_OnActivated status=cleaned name=BaseModUI::SliderControl::vfunc_109 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderControl_OnActivated(IVGuiButton* self)
{
    if (!self->m_bSliderSuppressed)
    {
        self->OnSliderActivated();
    }
}

// @decomp va=0x1409454c0 symbol=BaseModPanel_OnCursorExited status=cleaned name=shared_vfunc_9454c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void BaseModPanel_OnCursorExited(IVGuiButton* self)
{
    BasePanel_OnCursorExited(self);
    self->m_bStateDirty = false;
}

// @decomp va=0x1409af590 symbol=VideoOptionsPanel_ApplySettings status=cleaned name=VideoOptionsPanel::vfunc_139 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void VideoOptionsPanel_ApplySettings(IVGuiButton* self)
{
    BasePanel_ApplySettings(self);
    VideoOptions_Refresh(self);
}

// @decomp va=0x1409408b0 symbol=Panel_PassNavigationToParent_GetAnimMap status=cleaned name=Panel_PassNavigationToParent::vfunc_35 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* Panel_PassNavigationToParent_GetAnimMap()
{
    return GameUI_FindOrCreateAnimMap(GameUI_GetBaseAnimMap(), "Panel_PassNavigationToParent");
}

// @decomp va=0x1409446f0 symbol=SliderControl_GetAnimMap status=cleaned name=BaseModUI::SliderControl::vfunc_35 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* SliderControl_GetAnimMap()
{
    return GameUI_FindOrCreateAnimMap(GameUI_GetBaseAnimMap(), "SliderControl");
}

// @decomp va=0x14099f300 symbol=KeyboardBindingsPanel_GetAnimMap status=cleaned name=KeyboardBindingsPanel::vfunc_35 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* KeyboardBindingsPanel_GetAnimMap()
{
    return GameUI_FindOrCreateAnimMap(GameUI_GetBaseAnimMap(), "KeyboardBindingsPanel");
}

// @decomp va=0x1409a9bc0 symbol=VideoOptionsPanel_GetAnimMap status=cleaned name=VideoOptionsPanel::vfunc_35 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* VideoOptionsPanel_GetAnimMap()
{
    return GameUI_FindOrCreateAnimMap(GameUI_GetBaseAnimMap(), "VideoOptionsPanel");
}

// @decomp va=0x14094f6f0 symbol=SliderControl_UpdateThumbForce status=cleaned name=BaseModUI::SliderControl::vfunc_207 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SliderControl_UpdateThumbForce(IVGuiButton* self)
{
    SliderControl_BaseVFunc(self);
    SliderControl_UpdateThumb(self, true);
}

// @decomp va=0x140948910 symbol=BaseModButton_SetState5 status=cleaned name=shared_vfunc_948910 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void BaseModButton_SetState5(IVGuiButton* self, bool bFlag)
{
    self->SetControlState(5, bFlag);
    BaseModButton_PostStateChange(self);
}

// @decomp va=0x140943890 symbol=CPlayerList_UpdateSelection status=cleaned name=CPlayerList::vfunc_189 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CPlayerList_UpdateSelection(IVGuiButton* self, void* pArg)
{
    self->UpdateSelection(pArg);
    CPlayerList_BaseVFunc(self, pArg);
}
