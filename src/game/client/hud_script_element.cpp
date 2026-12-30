#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"

// ---------------------------------------------------------------------------
// Source Engine scripted HUD elements and HudAutoText (hud_and_rui)
// ---------------------------------------------------------------------------

class IVGuiHudPanel
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void Repaint() = 0; // +0x28
    virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0;
    virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0; virtual void vf68() = 0;
    virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0; virtual void vf88() = 0;
    virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0; virtual void vfa8() = 0;
    virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual const char* GetName() = 0; // +0xc0
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0;
    virtual bool IsVisible() = 0; // +0x138
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void SetEnabled(bool bState) = 0; // +0x1f0
    virtual bool IsEnabled() = 0; // +0x1f8
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void RequestFocus(int direction) = 0; // +0x230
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
    virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0; virtual void vf648() = 0;
    virtual void vf650() = 0; virtual void vf658() = 0;
    virtual bool IsGridButtonListPanel() = 0; // +0x660
    virtual void vf668() = 0; virtual void vf670() = 0; virtual void vf678() = 0; virtual void vf680() = 0;
    virtual void vf688() = 0; virtual void vf690() = 0; virtual void vf698() = 0; virtual void vf6a0() = 0;
    virtual void vf6a8() = 0; virtual void vf6b0() = 0; virtual void vf6b8() = 0; virtual void vf6c0() = 0;
    virtual void vf6c8() = 0; virtual void vf6d0() = 0; virtual void vf6d8() = 0; virtual void vf6e0() = 0;
    virtual void vf6e8() = 0; virtual void vf6f0() = 0; virtual void vf6f8() = 0; virtual void vf700() = 0;
    virtual void vf708() = 0; virtual void vf710() = 0; virtual void vf718() = 0; virtual void vf720() = 0;
    virtual void vf728() = 0; virtual void vf730() = 0; virtual void vf738() = 0; virtual void vf740() = 0;
    virtual void vf748() = 0; virtual void vf750() = 0; virtual void vf758() = 0; virtual void vf760() = 0;
    virtual void vf768() = 0; virtual void vf770() = 0;
    virtual void LoadControlSettings(const char* dialogResourceName, const char* pathID, void* pResourceData, void* pConditions) = 0; // +0x778

    u8 pad08[0x100];
    u8 m_nPanelFlags; // +0x108
    u8 pad109[0x0f];
    u8 m_bFlag118; // +0x118
    u8 m_bFlag119; // +0x119
    u8 pad11a[0x22];
    int m_nBaseX;    // +0x13c
    int m_nBaseY;    // +0x140
    int m_nBaseWide; // +0x144
    int m_nBaseTall; // +0x148
    u8 pad14c[0xb8];
    float m_flAlpha; // +0x204
};

struct HudAutoTextState_t
{
    u8 pad0[0x08];
    bool m_bEnabled;
};

struct CClientScriptHud
{
    u8 pad0[0xfa20];
    void* m_pScriptVM;
};

struct CClientScriptHudElement
{
    u8 pad0[0x28];
    IVGuiHudPanel* m_pPanel; // +0x28
    void* m_pScriptObject;   // +0x30
    CClientScriptHud* m_pHud; // +0x38
    u8 pad40[0x68];
    u32 m_nElementFlags; // +0xa8
    u8 pad_ac[0x04];
    int m_nScreenClampType; // +0xb0
    float m_flClampX; // +0xb4
    float m_flClampY; // +0xb8
    u8 pad_bc[0x44];
    float m_flClampMargin0; // +0x100
    float m_flClampMargin1; // +0x104
    float m_flClampMargin2; // +0x108
    float m_flClampMargin3; // +0x10c
    u8 pad110[0x0c];
    bool m_bHasEntity; // +0x11c
    u8 pad11d[0x17];
    u8 m_ColorR; // +0x134
    u8 m_ColorG; // +0x135
    u8 m_ColorB; // +0x136
    u8 m_ColorA; // +0x137
    u8 pad138[0x20];
    HudAutoTextState_t* m_pAutoText; // +0x158
};

struct CHudScriptElements
{
    u8 pad0[0x50];
    u8 m_PanelBase[0x2d8]; // embedded panel at +0x50
    int m_nState;          // +0x328
    bool m_bInitialized;   // +0x32c
};

struct HudAnimController_t
{
    u8 pad0[0x2e8];
    u16 m_nPosXSym;
    u16 m_nPosYSym;
    u16 m_nWideSym;
    u16 m_nTallSym;
};

struct HudCrosshairBounds_t
{
    float m_flMin;
    float m_flMax;
};

struct CHudCrosshairData
{
    u8 pad0[0x1374];
    float m_flSpreadX;
    float m_flSpreadY;
    float m_flSpreadZ;
    u8 pad1380[0x110];
    float m_flSlotOffsets[5]; // +0x1490
    u8 pad14a4[0x14];
    bool m_bSlotActiveA[5];   // +0x14b8
    u8 pad14bd[0x17];
    bool m_bSlotActiveB[5];   // +0x14d4
    u8 pad14d9[0x03];
    HudCrosshairBounds_t m_SlotBounds[5]; // +0x14dc
};

struct HudAsyncLoader_t
{
    void* m_pData; // +0x00
    bool m_bLoaded; // +0x08
    u8 pad09[0x3f];
    int m_hAsyncFile; // +0x48
    u8 pad4c[0x04];
    void* m_pBufferA; // +0x50
    u8 pad58[0x08];
    void* m_pBufferB; // +0x60
};

struct HudPriorityItem_t
{
    u8 pad0[0x20];
    float m_flPriority;
};

struct CSoundEntity
{
    u8 pad0[0x38];
    int m_nEntIndex;
};

struct CSomEventNode_t
{
    u32 m_nFlags;
    int m_nMode;
    u8 pad08[0x410];
    const char* m_pszEventName; // +0x418
};

struct HudPanelSlot_t
{
    IVGuiHudPanel* m_pPanel;
};

extern "C" {
extern const char g_szEmptyStr[];
extern const char g_szBasePanelDesc[];
extern char g_szNestedPanelDescBuf[0x400];
extern char g_szProgressBarDescBuf[0x400];
extern const char g_szSoundEntEmptyFmt[];
extern const char g_szSoundNullEmptyFmt[];
extern const char g_szInvalidSlotErr[];
extern const char g_szAutoTextEnableErr[];
extern const char g_szAutoTextDisableErr[];
extern int g_nSoundQueueType;
extern int g_nSoundQueueEntIndex;
extern int g_nSomInitDepth;
extern bool g_bSomInitializing;
extern void* g_pSomStreamA;
extern void* g_pSomStreamB;
extern int g_nVisGroupCount;
extern bool g_bVisGroupVisible[];
extern u8 g_HudMgrStorage[];
extern CHudScriptElements* g_pHudScriptElements;

void CClientScriptHud_DestroyElement(CClientScriptHud* pHud, CClientScriptHudElement* pElem);
void CClientScriptHudElement_SetScaleOverTime(CClientScriptHudElement* self, float flScaleX, float flScaleY, float flDuration, int nInterp);
void CClientScriptHudElement_SetPosOverTime(CClientScriptHudElement* self, int x, int y, float flDuration, int nInterp);
void CClientScriptHudElement_SetEntityImpl(CClientScriptHudElement* self, void* pEnt, int a2, int a3, float flOffset, int nMode);
void CClientScriptHudElement_SetPosImpl(CClientScriptHudElement* self, int x, int y);
void CClientScriptHudElement_SetSizeImpl(CClientScriptHudElement* self, int w, int h);
void HudAutoText_SetAutoText(CClientScriptHudElement* self, int nType, const char* pszArg1, const char* pszArg2, int nArg3, float flArg4);
int V_snprintf(char* pDest, int maxLen, const char* pFormat, ...);
const char* Ent_GetScriptDebugName(CSoundEntity* pEnt);
void CSOM_AddEventToQueue(const char* pszSoundName);
void CSOM_DispatchEvent(int nEvent);
void CSOM_Initialize();
bool SomStream_IsReady(void* pStream);
void SomStream_Flush(void* pStream);
void GridButtonListPanel_Init(IVGuiHudPanel* pPanel, int nCount, int nRows, int nCols);
void VGuiPanel_SetWide(IVGuiHudPanel* pPanel, int w);
void VGuiPanel_SetTall(IVGuiHudPanel* pPanel, int h);
HudAnimController_t* GetHudAnimController();
void AnimController_CancelAnim(HudAnimController_t* pCtrl, IVGuiHudPanel* pPanel, u16 nSym, u16 nAll);
void* Panel_GetBaseAnimMap();
void* Panel_FindOrCreateAnimMap(void* pBaseMap, const char* pszClassName);
void* HudMgr_FindElement(void* pHudMgr, const char* pszName);
void CHudScriptElements_DispatchA(void* pElem, void* pArg);
void CHudScriptElements_DispatchB(void* pElem, void* pArg);
void CHudScriptElements_DispatchC(void* pElem, void* pArg);
void FS_CloseAsyncFile(int hFile);
}

// @decomp va=0x14097f7b0 symbol=CClientScriptHudElement_GetBaseWidth status=cleaned name=CClientScriptHudElement::GetBaseWidth subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int CClientScriptHudElement_GetBaseWidth(CClientScriptHudElement* self)
{
    return self->m_pPanel->m_nBaseWide;
}

// @decomp va=0x14097f800 symbol=CClientScriptHudElement_GetBaseHeight status=cleaned name=CClientScriptHudElement::GetBaseHeight subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int CClientScriptHudElement_GetBaseHeight(CClientScriptHudElement* self)
{
    return self->m_pPanel->m_nBaseTall;
}

// @decomp va=0x1409805e0 symbol=CClientScriptHudElement_GetBaseX status=cleaned name=CClientScriptHudElement::GetBaseX subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int CClientScriptHudElement_GetBaseX(CClientScriptHudElement* self)
{
    return self->m_pPanel->m_nBaseX;
}

// @decomp va=0x140980630 symbol=CClientScriptHudElement_GetBaseY status=cleaned name=CClientScriptHudElement::GetBaseY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int CClientScriptHudElement_GetBaseY(CClientScriptHudElement* self)
{
    return self->m_pPanel->m_nBaseY;
}

// @decomp va=0x14097da80 symbol=CClientScriptHudElement_Destroy status=cleaned name=CClientScriptHudElement::Destroy subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_Destroy(CClientScriptHudElement* self)
{
    CClientScriptHud_DestroyElement(self->m_pHud, self);
}

// @decomp va=0x140987230 symbol=CClientScriptHudElement_SetPanelFlag10 status=cleaned name=CClientScriptHudElement::SetPanelFlag10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetPanelFlag10(CClientScriptHudElement* self)
{
    self->m_pPanel->m_nPanelFlags |= 0x10;
}

// @decomp va=0x140987280 symbol=CClientScriptHudElement_ClearPanelFlag10 status=cleaned name=CClientScriptHudElement::ClearPanelFlag10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_ClearPanelFlag10(CClientScriptHudElement* self)
{
    self->m_pPanel->m_nPanelFlags &= ~0x10;
}

// @decomp va=0x140982ba0 symbol=CClientScriptHudElement_GetAlpha status=cleaned name=CClientScriptHudElement::GetAlpha subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int CClientScriptHudElement_GetAlpha(CClientScriptHudElement* self)
{
    return (int)self->m_pPanel->m_flAlpha;
}

// @decomp va=0x14097df10 symbol=CClientScriptHudElement_IsVisible status=cleaned name=CClientScriptHudElement::IsVisible subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool CClientScriptHudElement_IsVisible(CClientScriptHudElement* self)
{
    return self->m_pPanel->IsVisible();
}

// @decomp va=0x14097e010 symbol=CClientScriptHudElement_GetName status=cleaned name=CClientScriptHudElement::GetName subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* CClientScriptHudElement_GetName(CClientScriptHudElement* self)
{
    return self->m_pPanel->GetName();
}

// @decomp va=0x14097eef0 symbol=CClientScriptHudElement_IsLabel status=cleaned name=CClientScriptHudElement::IsLabel subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool CClientScriptHudElement_IsLabel(CClientScriptHudElement* self)
{
    return self->m_pPanel->IsLabel();
}

// @decomp va=0x140987080 symbol=CClientScriptHudElement_IsEnabled status=cleaned name=CClientScriptHudElement::IsEnabled subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool CClientScriptHudElement_IsEnabled(CClientScriptHudElement* self)
{
    return self->m_pPanel->IsEnabled();
}

// @decomp va=0x1409870e0 symbol=CClientScriptHudElement_SetEnabled status=cleaned name=CClientScriptHudElement::SetEnabled subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetEnabled(CClientScriptHudElement* self, bool bState)
{
    self->m_pPanel->SetEnabled(bState);
}

// @decomp va=0x140987140 symbol=CClientScriptHudElement_RequestFocus status=cleaned name=CClientScriptHudElement::RequestFocus subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_RequestFocus(CClientScriptHudElement* self, int direction)
{
    self->m_pPanel->RequestFocus(direction);
}

// @decomp va=0x140984070 symbol=CClientScriptHudElement_ClearEntity status=cleaned name=CClientScriptHudElement::ClearEntity subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_ClearEntity(CClientScriptHudElement* self)
{
    self->m_nElementFlags &= ~1u;
    self->m_bHasEntity = false;
}

// @decomp va=0x140980ba0 symbol=CClientScriptHudElement_SetClampBounds status=cleaned name=CClientScriptHudElement::SetClampBounds subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetClampBounds(CClientScriptHudElement* self, float flX, float flY)
{
    self->m_flClampX = flX;
    self->m_flClampY = flY;
}

// @decomp va=0x140982b30 symbol=CClientScriptHudElement_SetAlpha status=cleaned name=CClientScriptHudElement::SetAlpha subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetAlpha(CClientScriptHudElement* self, int nAlpha)
{
    self->m_pPanel->m_flAlpha = (float)nAlpha;
}

// @decomp va=0x140980b30 symbol=CClientScriptHudElement_ResetAlpha status=cleaned name=CClientScriptHudElement::ResetAlpha subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_ResetAlpha(CClientScriptHudElement* self)
{
    self->m_pPanel->m_flAlpha = 255.0f;
    self->m_nElementFlags &= ~0x10u;
}

// @decomp va=0x1409806a0 symbol=CClientScriptHudElement_SetScreenClampType status=cleaned name=CClientScriptHudElement::SetScreenClampType subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetScreenClampType(CClientScriptHudElement* self, int nClampType)
{
    if ((u32)nClampType <= 2)
    {
        self->m_nScreenClampType = nClampType;
        return;
    }
    DevWarning_8ddb70("Invalid screen clamp type (%d).", nClampType);
}

// @decomp va=0x14096b730 symbol=CHudCrosshair_SetSpread status=cleaned name=CHudCrosshair::SetSpread subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CHudCrosshair_SetSpread(CHudCrosshairData* self, float x, float y, float z)
{
    self->m_flSpreadX = x;
    self->m_flSpreadY = y;
    self->m_flSpreadZ = z;
}

// @decomp va=0x140981380 symbol=CClientScriptHudElement_SetBasePos status=cleaned name=CClientScriptHudElement::SetBasePos subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetBasePos(CClientScriptHudElement* self, int x, int y)
{
    self->m_pPanel->m_nBaseX = x;
    self->m_pPanel->m_nBaseY = y;
    CClientScriptHudElement_SetPosImpl(self, x, y);
}

// @decomp va=0x140981400 symbol=CClientScriptHudElement_SetBaseSize status=cleaned name=CClientScriptHudElement::SetBaseSize subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetBaseSize(CClientScriptHudElement* self, int w, int h)
{
    self->m_pPanel->m_nBaseWide = w;
    self->m_pPanel->m_nBaseTall = h;
    CClientScriptHudElement_SetSizeImpl(self, w, h);
}

// @decomp va=0x14095bd60 symbol=CHudScriptElements_GetAnimMap status=cleaned name=CHudScriptElements::GetAnimMap subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudScriptElements_GetAnimMap()
{
    return Panel_FindOrCreateAnimMap(Panel_GetBaseAnimMap(), "CHudScriptElements");
}

// @decomp va=0x14095be90 symbol=CNestedPanel_GetAnimMap status=cleaned name=CNestedPanel::GetAnimMap subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CNestedPanel_GetAnimMap()
{
    return Panel_FindOrCreateAnimMap(Panel_GetBaseAnimMap(), "CNestedPanel");
}

// @decomp va=0x140974d10 symbol=CHudDamageIndicator_GetAnimMap status=cleaned name=CHudDamageIndicator::GetAnimMap subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudDamageIndicator_GetAnimMap()
{
    return Panel_FindOrCreateAnimMap(Panel_GetBaseAnimMap(), "CHudDamageIndicator");
}

// @decomp va=0x140976d40 symbol=CHudProgressBar_GetAnimMap status=cleaned name=vgui::CHudProgressBar::GetAnimMap subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CHudProgressBar_GetAnimMap()
{
    return Panel_FindOrCreateAnimMap(Panel_GetBaseAnimMap(), "CHudProgressBar");
}

// @decomp va=0x140979a00 symbol=CMouseMovementCapturePanel_GetAnimMap status=cleaned name=CMouseMovementCapturePanel::GetAnimMap subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void* CMouseMovementCapturePanel_GetAnimMap()
{
    return Panel_FindOrCreateAnimMap(Panel_GetBaseAnimMap(), "CMouseMovementCapturePanel");
}

// @decomp va=0x14096c080 symbol=CHudCrosshair_ClearSlotActiveA status=cleaned name=CHudCrosshair::ClearSlotActiveA subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CHudCrosshair_ClearSlotActiveA(CHudCrosshairData* self, int nSlot)
{
    if ((u32)nSlot <= 4)
    {
        self->m_bSlotActiveA[nSlot] = false;
        return;
    }
    DevWarning_8ddb70(g_szInvalidSlotErr);
}

// @decomp va=0x14096c0e0 symbol=CHudCrosshair_ClearSlotActiveB status=cleaned name=CHudCrosshair::ClearSlotActiveB subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CHudCrosshair_ClearSlotActiveB(CHudCrosshairData* self, int nSlot)
{
    if ((u32)nSlot <= 4)
    {
        self->m_bSlotActiveB[nSlot] = false;
        return;
    }
    DevWarning_8ddb70(g_szInvalidSlotErr);
}

// @decomp va=0x14097ebc0 symbol=CClientScriptHudElement_EnableAutoText status=cleaned name=CClientScriptHudElement::EnableAutoText subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_EnableAutoText(CClientScriptHudElement* self)
{
    HudAutoTextState_t* pAuto = self->m_pAutoText;
    if (!pAuto)
    {
        DevWarning_8ddb70(g_szAutoTextEnableErr);
        return;
    }
    pAuto->m_bEnabled = true;
}

// @decomp va=0x14097ec40 symbol=CClientScriptHudElement_DisableAutoText status=cleaned name=CClientScriptHudElement::DisableAutoText subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_DisableAutoText(CClientScriptHudElement* self)
{
    HudAutoTextState_t* pAuto = self->m_pAutoText;
    if (!pAuto)
    {
        DevWarning_8ddb70(g_szAutoTextDisableErr);
        return;
    }
    pAuto->m_bEnabled = false;
}

// @decomp va=0x140981ec0 symbol=CClientScriptHudElement_SetColor status=cleaned name=CClientScriptHudElement::SetColor subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetColor(CClientScriptHudElement* self, u8 r, u8 g, u8 b, u8 a)
{
    self->m_ColorA = a;
    self->m_ColorR = r;
    self->m_ColorG = g;
    self->m_ColorB = b;
}

// @decomp va=0x140985b30 symbol=CClientScriptHudElement_ReturnToBaseScaleOverTime status=cleaned name=CClientScriptHudElement::ReturnToBaseScaleOverTime subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_ReturnToBaseScaleOverTime(CClientScriptHudElement* self, float flDuration, int nInterp)
{
    CClientScriptHudElement_SetScaleOverTime(self, 1.0f, 1.0f, flDuration, nInterp);
}

// @decomp va=0x140983cb0 symbol=CClientScriptHudElement_Script_SetEntity status=cleaned name=CClientScriptHudElement::Script_SetEntity subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_Script_SetEntity(CClientScriptHudElement* self, void* pEnt, int a2, int a3, float flOffset)
{
    CClientScriptHudElement_SetEntityImpl(self, pEnt, a2, a3, flOffset, 1);
}

// @decomp va=0x140983d40 symbol=CClientScriptHudElement_Script_SetEntityOverhead status=cleaned name=CClientScriptHudElement::Script_SetEntityOverhead subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_Script_SetEntityOverhead(CClientScriptHudElement* self, void* pEnt, int a2, int a3, float flOffset)
{
    CClientScriptHudElement_SetEntityImpl(self, pEnt, a2, a3, flOffset, 2);
}

// @decomp va=0x14096c680 symbol=CHudCrosshair_AddSlotOffset status=cleaned name=CHudCrosshair::AddSlotOffset subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CHudCrosshair_AddSlotOffset(CHudCrosshairData* self, int nSlot, float flDelta)
{
    if ((u32)nSlot <= 4)
    {
        self->m_flSlotOffsets[nSlot] += flDelta;
        return;
    }
    DevWarning_8ddb70(g_szInvalidSlotErr);
}

// @decomp va=0x14097e170 symbol=CClientScriptHudElement_Script_SetAutoText status=cleaned name=CClientScriptHudElement::Script_SetAutoText subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_Script_SetAutoText(CClientScriptHudElement* self, int nType, int nArg, float flArg)
{
    HudAutoText_SetAutoText(self, nType, g_szEmptyStr, g_szEmptyStr, nArg, flArg);
}

// @decomp va=0x140980720 symbol=CClientScriptHudElement_SetClampMargins status=cleaned name=CClientScriptHudElement::SetClampMargins subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetClampMargins(CClientScriptHudElement* self, float m0, float m1, float m2, float m3)
{
    self->m_flClampMargin3 = m3;
    self->m_flClampMargin0 = m0;
    self->m_flClampMargin1 = m1;
    self->m_flClampMargin2 = m2;
}

// @decomp va=0x14095bbf0 symbol=CSOM_InitWrapper status=cleaned name=CSOM_InitWrapper subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CSOM_InitWrapper()
{
    g_nSomInitDepth++;
    g_bSomInitializing = true;
    CSOM_Initialize();
    g_nSomInitDepth--;
    g_bSomInitializing = false;
}

// @decomp va=0x14097a5d0 symbol=HudVisGroup_SetVisible status=cleaned name=HudVisGroup_SetVisible subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudVisGroup_SetVisible(int nVisGroupID, bool bVisible)
{
    if (nVisGroupID < 0 || nVisGroupID >= g_nVisGroupCount)
    {
        DevWarning_8ddb70("Invalid visGroupID %d", nVisGroupID);
        return;
    }
    g_bVisGroupVisible[nVisGroupID] = bVisible;
}

// @decomp va=0x14095bc20 symbol=CSOM_FlushStreamA status=cleaned name=CSOM_FlushStreamA subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CSOM_FlushStreamA()
{
    if (!SomStream_IsReady(g_pSomStreamA))
    {
        SomStream_Flush(g_pSomStreamA);
    }
}

// @decomp va=0x14095bc50 symbol=CSOM_FlushStreamB status=cleaned name=CSOM_FlushStreamB subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CSOM_FlushStreamB()
{
    if (!SomStream_IsReady(g_pSomStreamB))
    {
        SomStream_Flush(g_pSomStreamB);
    }
}

// @decomp va=0x14097ce60 symbol=HudAnim_CancelPosX status=cleaned name=HudAnim_CancelPosX subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAnim_CancelPosX(IVGuiHudPanel* pPanel)
{
    HudAnimController_t* pAnim = GetHudAnimController();
    AnimController_CancelAnim(pAnim, pPanel, pAnim->m_nPosXSym, 0xffff);
}

// @decomp va=0x14097ce90 symbol=HudAnim_CancelPosY status=cleaned name=HudAnim_CancelPosY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudAnim_CancelPosY(IVGuiHudPanel* pPanel)
{
    HudAnimController_t* pAnim = GetHudAnimController();
    AnimController_CancelAnim(pAnim, pPanel, pAnim->m_nPosYSym, 0xffff);
}

// @decomp va=0x140979000 symbol=CHudProgressBar_GetDescription status=cleaned name=vgui::CHudProgressBar::GetDescription subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* CHudProgressBar_GetDescription()
{
    V_snprintf(g_szProgressBarDescBuf, 0x400, "%s, progress bar", g_szBasePanelDesc);
    return g_szProgressBarDescBuf;
}

// @decomp va=0x1409798f0 symbol=CNestedPanel_GetDescription status=cleaned name=CNestedPanel::GetDescription subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* CNestedPanel_GetDescription()
{
    V_snprintf(g_szNestedPanelDescBuf, 0x400, "%s, string controlSettingsFile", g_szBasePanelDesc);
    return g_szNestedPanelDescBuf;
}

// @decomp va=0x14095b540 symbol=CSOM_DispatchQueuedEvent3 status=cleaned name=CSOM_DispatchQueuedEvent3 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CSOM_DispatchQueuedEvent3(CSomEventNode_t* self)
{
    if (self->m_nMode == 2)
    {
        CSOM_AddEventToQueue(self->m_pszEventName);
        g_nSoundQueueType = 2;
        CSOM_DispatchEvent(3);
    }
}

// @decomp va=0x14095b580 symbol=CSOM_DispatchQueuedEvent4 status=cleaned name=CSOM_DispatchQueuedEvent4 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CSOM_DispatchQueuedEvent4(CSomEventNode_t* self)
{
    if (self->m_nMode == 2)
    {
        CSOM_AddEventToQueue(self->m_pszEventName);
        g_nSoundQueueType = 2;
        CSOM_DispatchEvent(4);
    }
}

// @decomp va=0x14096c100 symbol=CHudCrosshair_SetSlotBounds status=cleaned name=CHudCrosshair::SetSlotBounds subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CHudCrosshair_SetSlotBounds(CHudCrosshairData* self, int nSlot, float flMin, float flMax)
{
    if ((u32)nSlot <= 4)
    {
        self->m_SlotBounds[nSlot].m_flMin = flMin * -0.5f;
        self->m_SlotBounds[nSlot].m_flMax = flMax * 0.5f;
        return;
    }
    DevWarning_8ddb70(g_szInvalidSlotErr);
}

// @decomp va=0x14097a370 symbol=CHudScriptElements_ForwardA status=cleaned name=CHudScriptElements_ForwardA subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CHudScriptElements_ForwardA(void* pArg)
{
    void* pElem = HudMgr_FindElement(g_HudMgrStorage, "CHudScriptElements");
    if (pElem)
    {
        CHudScriptElements_DispatchA(pElem, pArg);
    }
}

// @decomp va=0x14097a3b0 symbol=CHudScriptElements_ForwardB status=cleaned name=CHudScriptElements_ForwardB subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CHudScriptElements_ForwardB(void* pArg)
{
    void* pElem = HudMgr_FindElement(g_HudMgrStorage, "CHudScriptElements");
    if (pElem)
    {
        CHudScriptElements_DispatchB(pElem, pArg);
    }
}

// @decomp va=0x14097a3f0 symbol=CHudScriptElements_ForwardC status=cleaned name=CHudScriptElements_ForwardC subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CHudScriptElements_ForwardC(void* pArg)
{
    void* pElem = HudMgr_FindElement(g_HudMgrStorage, "CHudScriptElements");
    if (pElem)
    {
        CHudScriptElements_DispatchC(pElem, pArg);
    }
}

// @decomp va=0x14097a590 symbol=HudVisGroup_GetVisible status=cleaned name=HudVisGroup_GetVisible subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool HudVisGroup_GetVisible(int nVisGroupID)
{
    if (nVisGroupID < 0 || nVisGroupID >= g_nVisGroupCount)
    {
        DevWarning_8ddb70("Invalid visGroupID %d", nVisGroupID);
        return false;
    }
    return g_bVisGroupVisible[nVisGroupID];
}

// @decomp va=0x140982ec0 symbol=CClientScriptHudElement_SetWidth status=cleaned name=CClientScriptHudElement::SetWidth subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetWidth(CClientScriptHudElement* self, int w)
{
    VGuiPanel_SetWide(self->m_pPanel, w);
    IVGuiHudPanel* pPanel = self->m_pPanel;
    HudAnimController_t* pAnim = GetHudAnimController();
    AnimController_CancelAnim(pAnim, pPanel, pAnim->m_nWideSym, 0xffff);
}

// @decomp va=0x140982f70 symbol=CClientScriptHudElement_SetHeight status=cleaned name=CClientScriptHudElement::SetHeight subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_SetHeight(CClientScriptHudElement* self, int h)
{
    VGuiPanel_SetTall(self->m_pPanel, h);
    IVGuiHudPanel* pPanel = self->m_pPanel;
    HudAnimController_t* pAnim = GetHudAnimController();
    AnimController_CancelAnim(pAnim, pPanel, pAnim->m_nTallSym, 0xffff);
}

// @decomp va=0x1409a7700 symbol=FadeOutSoundOnEntityForLocalPlayer status=cleaned name=FadeOutSoundOnEntityForLocalPlayer subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void FadeOutSoundOnEntityForLocalPlayer(CSoundEntity* pEnt, const char* pszSoundName)
{
    if (!pszSoundName[0])
    {
        if (pEnt)
        {
            const char* pszDebugName = Ent_GetScriptDebugName(pEnt);
            DevWarning_8ddb70(g_szSoundEntEmptyFmt, "FadeOutSoundOnEntityForLocalPlayer", pszDebugName);
            return;
        }
        DevWarning_8ddb70(g_szSoundNullEmptyFmt, "FadeOutSoundOnEntityForLocalPlayer");
        return;
    }
    g_nSoundQueueType = 3;
    g_nSoundQueueEntIndex = pEnt->m_nEntIndex;
    CSOM_AddEventToQueue(pszSoundName);
    CSOM_DispatchEvent(2);
}

// @decomp va=0x140987ce0 symbol=CClientScriptHudElement_InitGridButtonsDetailed status=cleaned name=CClientScriptHudElement::InitGridButtonsDetailed subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void CClientScriptHudElement_InitGridButtonsDetailed(CClientScriptHudElement* self, int nCount, int nRows, int nCols)
{
    if (!self->m_pPanel->IsGridButtonListPanel())
    {
        DevWarning_8ddb70("No GridButtonListPanel element with name '%s'.", self->m_pPanel->GetName());
        return;
    }
    if (nRows == 0 || nCols == 0)
    {
        DevWarning_8ddb70("GridButtonListPanel '%s' can't have rows or columns set to 0.", self->m_pPanel->GetName());
        return;
    }
    GridButtonListPanel_Init(self->m_pPanel, nCount, nRows, nCols);
}
