// Source Engine: ModelInfoClient, EngineVGui, DebugOverlay, NetworkStringTable,
// EngineClient, VRenderView, EngineTrace, ClientState & engine destructors

#include "tier0/platform.h"
#include "tier1/keyvalues_lookup.h"
#include "tier0/sized_delete.h"

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);

#include "mathlib/vector.h"

// ============================================================================
// Interfaces & Data Structures
// ============================================================================

struct ConVar_t
{
    u8           m_pad00[0x40];
    void*        m_pIConVarVtable; // +0x40
    ConVar_t*    m_pParent;        // +0x48
    u8           m_pad50[0x08];
    const char*  m_pszString;      // +0x58
    u8           m_pad60[0x0C];
    int          m_nValue;         // +0x6C
};

struct IConVarSetter
{
    virtual void Slot00() = 0;
    virtual void SetValueInt(int nVal) = 0; // +0x08
};

struct ICvar
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual ConVar_t* FindVar(const char* pName) = 0; // +0x80
};

struct IGameUI
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0;
    virtual void SetProgressBarStatusText(void* fn) = 0; // +0x18
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0;
    virtual void OnGameUIActivated() = 0; // +0x38
    virtual void Slot08() = 0; virtual void Slot09() = 0;
    virtual void OnLevelLoadingStarted(const char* levelName, bool bShowProgressDialog) = 0; // +0x50
    virtual void OnLevelLoadingFinished(bool bError, const char* failureReason, const char* extendedReason) = 0; // +0x58
    virtual void Slot12() = 0;
    virtual void OnDisconnectFromServer() = 0; // +0x68
    virtual void OnConnectToServer() = 0;      // +0x70
};

struct IVGuiPanel
{
    virtual u64  GetVPanel() = 0; // +0x00
    virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0; virtual void Slot04() = 0;
    virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0; virtual void Slot08() = 0;
    virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0;
    virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0;
    virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0;
    virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0; virtual void Slot24() = 0;
    virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0; virtual void Slot28() = 0;
    virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0;
    virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void SetVisible(bool state) = 0;  // +0x130
    virtual bool IsVisible() = 0;             // +0x138
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0; virtual void Slot91() = 0;
    virtual void Slot92() = 0; virtual void Slot93() = 0; virtual void Slot94() = 0; virtual void Slot95() = 0;
    virtual void Slot96() = 0; virtual void Slot97() = 0; virtual void Slot98() = 0;
    virtual void UpdateToolsUI() = 0;         // +0x318
    virtual void Slot100() = 0; virtual void Slot101() = 0; virtual void Slot102() = 0; virtual void Slot103() = 0;
    virtual void Slot104() = 0; virtual void Slot105() = 0; virtual void Slot106() = 0; virtual void Slot107() = 0;
    virtual void Slot108() = 0; virtual void Slot109() = 0; virtual void Slot110() = 0; virtual void Slot111() = 0;
    virtual void Slot112() = 0; virtual void Slot113() = 0; virtual void Slot114() = 0; virtual void Slot115() = 0;
    virtual void Slot116() = 0; virtual void Slot117() = 0; virtual void Slot118() = 0; virtual void Slot119() = 0;
    virtual void Slot120() = 0; virtual void Slot121() = 0; virtual void Slot122() = 0; virtual void Slot123() = 0;
    virtual void Slot124() = 0; virtual void Slot125() = 0; virtual void Slot126() = 0; virtual void Slot127() = 0;
    virtual void Slot128() = 0; virtual void Slot129() = 0; virtual void Slot130() = 0; virtual void Slot131() = 0;
    virtual void Slot132() = 0; virtual void Slot133() = 0; virtual void Slot134() = 0; virtual void Slot135() = 0;
    virtual void Slot136() = 0; virtual void Slot137() = 0; virtual void Slot138() = 0; virtual void Slot139() = 0;
    virtual void Slot140() = 0; virtual void Slot141() = 0;
    virtual void SetKeyBoardInputEnabled(bool state) = 0; // +0x470
};

struct IVGuiSurface
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0;
    virtual void SetCursor(int cursor) = 0; // +0x218
};

struct IAudioSystem
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0;
    virtual void PauseGameAudio() = 0; // +0x98
};

struct CEngineVGui
{
    void**      m_vtable;        // +0x00
    u8          m_pad08[0x48];   // +0x08
    IVGuiPanel* m_pStaticGameUI; // +0x50
    IVGuiPanel* m_pPanel58;      // +0x58
    IVGuiPanel* m_pGameUIPanel;  // +0x60
    IVGuiPanel* m_pTransition;   // +0x68
    IVGuiPanel* m_pToolsPanel;   // +0x70
    u8          m_pad78[0x28];   // +0x78
    bool        m_bLoading;      // +0xA0
    u8          m_padA1[3];      // +0xA1
    u32         m_nLoadState;    // +0xA4
    u32         m_nLoadSubState; // +0xA8
    u32         m_padAC;         // +0xAC
    double      m_flLoadStart;   // +0xB0
    u8          m_padB8[0x28];   // +0xB8
    u32         m_nFieldE0;      // +0xE0
    u32         m_padE4;         // +0xE4
    u8          m_nFlags;        // +0xE8
    u8          m_padE9[7];      // +0xE9
    IVGuiPanel* m_pExtraTools;   // +0xF0
    u32         m_nFieldF8;      // +0xF8
};

struct IModelLoader
{
    virtual void        Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual const char* GetName(const void* pModel) = 0;      // +0x20
    virtual void        Slot05() = 0;
    virtual void*       GetExtraData(const void* pModel) = 0; // +0x30
};

struct IMDLCache
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void* GetStudioHdr(u16 hMDL, void* pItem) = 0; // +0x68
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0; virtual void Slot21() = 0;
    virtual void Slot22() = 0; virtual void Slot23() = 0; virtual void Slot24() = 0; virtual void Slot25() = 0;
    virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void* GetAnimData(u16 hMDL, void* pOut) = 0; // +0xE0
    virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0;
    virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void* GetStudioHdrEx(void* pArg1, u16 hMDL) = 0; // +0x130
};

struct Model_t
{
    u8     m_pad00[0x110];
    int    m_nType;      // +0x110
    u32    m_nFlags;     // +0x114
    Vector m_vMins;      // +0x118
    Vector m_vMaxs;      // +0x124
    u8     m_pad130[0x10];
    u16    m_hMDL;       // +0x140
    u8     m_pad142[0x1E];
    u16    m_hStudioMDL; // +0x160
};

struct StudioHdrSimple_t
{
    u8     m_pad00[0x6C];
    Vector m_vHullMin;      // +0x6C
    Vector m_vHullMax;      // +0x78
    u8     m_pad84[0xBC];
    s32    m_nKeyValueOff;  // +0x140
    s32    m_nKeyValueSize; // +0x144
};

struct INetworkStringDict
{
    virtual void  Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0;
    virtual void  Slot03() = 0; virtual void Slot04() = 0; virtual void Slot05() = 0;
    virtual void  Slot06() = 0;
    virtual void  UpdateDictionary(int idx) = 0; // +0x38
    virtual void  Slot08() = 0;
    virtual void* Element(int idx) = 0;          // +0x48
};

struct NetStringUserData_t
{
    void* m_pData; // +0x00
    int   m_nLen;  // +0x08
};

struct CNetworkStringTable
{
    void**              m_vtable;           // +0x00
    u8                  m_pad08[0x24];      // +0x08
    u32                 m_nDictFlags;       // +0x2C
    u8                  m_pad30[0x18];      // +0x30
    INetworkStringDict* m_pItems;           // +0x48
    INetworkStringDict* m_pItemsClientSide; // +0x50
};

struct DebugOverlayItem_t
{
    u8  m_pad00[0x4C];
    int m_nCreationTick; // +0x4C
    int m_nOverlayTick;  // +0x50
};

struct IEngineClientSimple
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual bool IsPaused() = 0; // +0x128
};

// ============================================================================
// External APIs & globals
// ============================================================================

extern "C" {
extern IMDLCache*          g_pMDLCache;
extern ICvar*              g_pCVar;
extern IGameUI*            g_pGameUI;
extern IAudioSystem*       g_pAudioSystem;
extern IVGuiSurface*       g_pVGuiSurface_14D40B3B0;
extern u8                  g_ModelLoader[64];
extern u8                  g_EngineClient[64];
extern u8                  g_EngineVGuiToolsState[];
extern void                EngineVGui_ProgressCallback();

extern ConVar_t*           g_pDebugOverlayConVar;
extern int                 g_nDebugOverlayState;
extern int                 g_nDebugOverlayTick1;
extern int                 g_nDebugOverlayTick2;
extern int                 g_nDebugOverlayTick3;
extern DebugOverlayItem_t* g_pDebugOverlayList;
extern u8                  g_DebugOverlayLock[0x28];
extern bool                g_bDebugOverlayClip;
extern Vector              g_vDebugOverlayClipMin;
extern Vector              g_vDebugOverlayClipMax;
extern Vector              g_vDebugOverlayCamPos;
extern bool                g_bDebugOverlayCamSet;
extern bool                g_bEnginePaused;
extern bool                g_bClientActive;
extern bool                g_bHasOverlayDraw;
extern bool                g_bLoadError;
extern char                g_szLoadFailReason[];
extern char                g_szLoadExtReason[];
extern int                 g_nSavedSyncOpens;
extern bool                g_bVGuiLoadingActive;
extern bool                g_bVGuiLoadingFlag2;

extern void*               g_CVEfxVtable;
extern void*               g_CVoiceServerVtable;
extern void*               g_CPrecacheSystemVtable;

extern double Plat_FloatTime();
extern void   DebugOverlay_DebugDebugOverlays(const void* a, u16 b, int c, float d);

extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCS);
}

// ============================================================================
// Deleting destructors
// ============================================================================

// @decomp va=0x14027e730 symbol=CVEfx_VectorDtor status=cleaned name=CVEfx::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* CVEfx_VectorDtor(void** self, u32 flags)
{
    *self = &g_CVEfxVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x14029a3b0 symbol=CVoiceServer_ScalarDtor status=cleaned name=CVoiceServer::`scalar deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* CVoiceServer_ScalarDtor(void** self, u32 flags)
{
    *self = &g_CVoiceServerVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x1402a17a0 symbol=CPrecacheSystem_ScalarDtor status=cleaned name=CPrecacheSystem::`scalar deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* CPrecacheSystem_ScalarDtor(void** self, u32 flags)
{
    *self = &g_CPrecacheSystemVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x28);
    }
    return self;
}

// ============================================================================
// CModelInfoClient
// ============================================================================

// @decomp va=0x140257dd0 symbol=CModelInfoClient_GetModelName status=cleaned name=CModelInfoClient::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CModelInfoClient_GetModelName(void* /*self*/, const Model_t* pModel)
{
    if (!pModel)
        return "?";
    return ((IModelLoader*)g_ModelLoader)->GetName(pModel);
}

// @decomp va=0x140257e30 symbol=CModelInfoClient_GetModelBounds status=cleaned name=CModelInfoClient::vfunc_8 subsys=engine_core
extern "C" DECOMP_NOINLINE void CModelInfoClient_GetModelBounds(void* /*self*/, const Model_t* pModel, Vector* pMins, Vector* pMaxs)
{
    if (pModel->m_nType != 3)
    {
        pMins->x = pModel->m_vMins.x;
        pMins->y = pModel->m_vMins.y;
        pMins->z = pModel->m_vMins.z;
        pMaxs->x = pModel->m_vMaxs.x;
        pMaxs->y = pModel->m_vMaxs.y;
        pMaxs->z = pModel->m_vMaxs.z;
        return;
    }
    StudioHdrSimple_t* pHdr = (StudioHdrSimple_t*)((IModelLoader*)g_ModelLoader)->GetExtraData(pModel);
    pMins->x = pHdr->m_vHullMin.x;
    pMins->y = pHdr->m_vHullMin.y;
    pMins->z = pHdr->m_vHullMin.z;
    pMaxs->x = pHdr->m_vHullMax.x;
    pMaxs->y = pHdr->m_vHullMax.y;
    pMaxs->z = pHdr->m_vHullMax.z;
}

// @decomp va=0x140257ee0 symbol=CModelInfoClient_GetModelRenderBounds status=cleaned name=CModelInfoClient::vfunc_9 subsys=engine_core
extern "C" DECOMP_NOINLINE void CModelInfoClient_GetModelRenderBounds(void* /*self*/, const Model_t* pModel, Vector* pMins, Vector* pMaxs)
{
    pMins->x = pModel->m_vMins.x;
    pMins->y = pModel->m_vMins.y;
    pMins->z = pModel->m_vMins.z;
    pMaxs->x = pModel->m_vMaxs.x;
    pMaxs->y = pModel->m_vMaxs.y;
    pMaxs->z = pModel->m_vMaxs.z;
}

// @decomp va=0x140258270 symbol=CModelInfoClient_HasFlag8 status=cleaned name=CModelInfoClient::vfunc_14 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CModelInfoClient_HasFlag8(void* /*self*/, const Model_t* pModel)
{
    return pModel && (pModel->m_nFlags & 8);
}

// @decomp va=0x1402582d0 symbol=CModelInfoClient_HasFlag1 status=cleaned name=CModelInfoClient::vfunc_15 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CModelInfoClient_HasFlag1(void* /*self*/, const Model_t* pModel)
{
    return pModel && (pModel->m_nFlags & 1);
}

// @decomp va=0x1402582f0 symbol=CModelInfoClient_HasFlag2 status=cleaned name=CModelInfoClient::vfunc_16 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CModelInfoClient_HasFlag2(void* /*self*/, const Model_t* pModel)
{
    return pModel && (pModel->m_nFlags & 2);
}

// @decomp va=0x140258310 symbol=CModelInfoClient_IsNotFlag20 status=cleaned name=CModelInfoClient::vfunc_17 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CModelInfoClient_IsNotFlag20(void* /*self*/, const Model_t* pModel)
{
    return pModel && !(pModel->m_nFlags & 0x20);
}

// @decomp va=0x140258290 symbol=CModelInfoClient_HasFlag4 status=cleaned name=CModelInfoClient::vfunc_21 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CModelInfoClient_HasFlag4(void* /*self*/, const Model_t* pModel)
{
    return pModel && (pModel->m_nFlags & 4);
}

// @decomp va=0x140258880 symbol=CModelInfoClient_GetModelKeyValueText status=cleaned name=CModelInfoClient::vfunc_22 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CModelInfoClient_GetModelKeyValueText(void* /*self*/, const Model_t* pModel)
{
    if (!pModel || pModel->m_nType != 3)
        return NULL;
    StudioHdrSimple_t* pHdr = (StudioHdrSimple_t*)g_pMDLCache->GetStudioHdr(pModel->m_hMDL, NULL);
    if (!pHdr || !pHdr->m_nKeyValueSize)
        return NULL;
    return (const char*)pHdr + pHdr->m_nKeyValueOff;
}

// @decomp va=0x140258210 symbol=CModelInfoClient_GetStudioHdrByModel status=cleaned name=CModelInfoClient::vfunc_27 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CModelInfoClient_GetStudioHdrByModel(void* /*self*/, Model_t* pModel)
{
    return g_pMDLCache->GetStudioHdrEx(pModel, pModel->m_hStudioMDL);
}

// @decomp va=0x140258bc0 symbol=CModelInfoClient_GetStudioModel status=cleaned name=CModelInfoClient::vfunc_31 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CModelInfoClient_GetStudioModel(void* /*self*/, const Model_t* pModel)
{
    if (!pModel || pModel->m_nType != 3)
        return NULL;
    return g_pMDLCache->GetStudioHdr(pModel->m_hMDL, NULL);
}

// @decomp va=0x140258250 symbol=CModelInfoClient_GetAnimData status=cleaned name=CModelInfoClient::vfunc_34 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CModelInfoClient_GetAnimData(void* /*self*/, const Model_t* pModel, void* pOut)
{
    return g_pMDLCache->GetAnimData(pModel->m_hStudioMDL, pOut);
}

// @decomp va=0x140257db0 symbol=CModelInfoClient_GetMDLHandle status=cleaned name=CModelInfoClient::vfunc_36 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 CModelInfoClient_GetMDLHandle(void* /*self*/, const Model_t* pModel)
{
    if (pModel->m_nType == 3)
        return pModel->m_hMDL;
    return 0xFFFF;
}

// @decomp va=0x1402582b0 symbol=CModelInfoClient_HasFlag400 status=cleaned name=CModelInfoClient::vfunc_37 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CModelInfoClient_HasFlag400(void* /*self*/, const Model_t* pModel)
{
    return pModel && (pModel->m_nFlags & 0x400);
}

// ============================================================================
// CEngineVGui
// ============================================================================

// @decomp va=0x140283070 symbol=CEngineVGui_IsGameUIVisible status=cleaned name=CEngineVGui::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineVGui_IsGameUIVisible(CEngineVGui* self)
{
    return self->m_pGameUIPanel && self->m_pGameUIPanel->IsVisible();
}

// @decomp va=0x140282f00 symbol=CEngineVGui_ActivateGameUI status=cleaned name=CEngineVGui::vfunc_6 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_ActivateGameUI(CEngineVGui* self)
{
    if ((self->m_nFlags & 0x10) || !g_pGameUI)
        return;

    if (g_pAudioSystem)
    {
        g_pAudioSystem->PauseGameAudio();
    }
    self->m_pGameUIPanel->SetVisible(true);
    self->m_pTransition->SetVisible(true);
    self->m_pStaticGameUI->SetKeyBoardInputEnabled(false);
    g_pVGuiSurface_14D40B3B0->SetCursor(2);
    g_pGameUI->OnGameUIActivated();
}

// @decomp va=0x140282c50 symbol=CEngineVGui_InitToolsUI status=cleaned name=CEngineVGui::vfunc_15 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_InitToolsUI(CEngineVGui* self)
{
    self->m_pExtraTools = (IVGuiPanel*)g_EngineVGuiToolsState;
    g_pGameUI->SetProgressBarStatusText((void*)EngineVGui_ProgressCallback);
}

// @decomp va=0x140283660 symbol=CEngineVGui_UpdateToolsUI status=cleaned name=CEngineVGui::vfunc_23 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_UpdateToolsUI(CEngineVGui* self)
{
    if (self->m_pExtraTools)
    {
        self->m_pExtraTools->UpdateToolsUI();
    }
}

// @decomp va=0x1402830d0 symbol=CEngineVGui_OnLevelLoadingStarted status=cleaned name=CEngineVGui::vfunc_29 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_OnLevelLoadingStarted(CEngineVGui* self, const char* levelName)
{
    ConVar_t* pVar = g_pCVar->FindVar("fs_report_sync_opens");
    if (pVar)
    {
        int val = pVar->m_pParent->m_nValue;
        g_nSavedSyncOpens = val;
        if (val > 1)
        {
            ((IConVarSetter*)&pVar->m_pIConVarVtable)->SetValueInt(0);
        }
    }
    IGameUI* pUI = g_pGameUI;
    self->m_bLoading = true;
    pUI->OnLevelLoadingStarted(levelName, true);
    self->m_flLoadStart = Plat_FloatTime();
    self->m_nFieldE0 = 0;
    *(u64*)&self->m_nLoadState = 0;
    self->m_nFieldF8 = 0;
    if (self->m_bLoading)
    {
        CEngineVGui_ActivateGameUI(self);
        self->m_bLoading = false;
    }
    else
    {
        self->m_bLoading = false;
    }
}

// @decomp va=0x140283190 symbol=CEngineVGui_OnLevelLoadingFinished status=cleaned name=CEngineVGui::vfunc_30 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_OnLevelLoadingFinished(CEngineVGui* __restrict self)
{
    if (!g_pGameUI)
        return;

    g_pGameUI->OnLevelLoadingFinished(g_bLoadError, g_szLoadFailReason, g_szLoadExtReason);
    self->m_nLoadState = 0;
    g_bLoadError = false;
    g_szLoadFailReason[0] = '\0';
    g_szLoadExtReason[0] = '\0';
    if (g_nSavedSyncOpens > 1)
    {
        ConVar_t* pVar = g_pCVar->FindVar("fs_report_sync_opens");
        if (pVar)
        {
            ((IConVarSetter*)&pVar->m_pIConVarVtable)->SetValueInt(g_nSavedSyncOpens);
        }
    }
}

// @decomp va=0x140283550 symbol=CEngineVGui_StartLoadingProgress status=cleaned name=CEngineVGui::vfunc_33 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_StartLoadingProgress(CEngineVGui* self)
{
    if (g_pGameUI)
    {
        g_pGameUI->OnLevelLoadingStarted(NULL, true);
        self->m_nFlags &= ~2;
    }
}

// @decomp va=0x140283580 symbol=CEngineVGui_FinishLoadingProgress status=cleaned name=CEngineVGui::vfunc_34 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_FinishLoadingProgress(CEngineVGui* /*self*/)
{
    if (g_pGameUI)
    {
        g_pGameUI->OnLevelLoadingFinished(false, "", "");
    }
}

// @decomp va=0x140282000 symbol=CEngineVGui_StopLoadingScreen status=cleaned name=CEngineVGui::vfunc_36 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_StopLoadingScreen(CEngineVGui* __restrict self)
{
    if (g_bVGuiLoadingActive && g_pGameUI)
    {
        g_pGameUI->OnLevelLoadingFinished(g_bLoadError, g_szLoadFailReason, g_szLoadExtReason);
        self->m_nLoadState = 0;
        g_bLoadError = false;
        g_szLoadFailReason[0] = '\0';
        g_szLoadExtReason[0] = '\0';
        if (g_nSavedSyncOpens > 1)
        {
            ConVar_t* pVar = g_pCVar->FindVar("fs_report_sync_opens");
            if (pVar)
            {
                ((IConVarSetter*)&pVar->m_pIConVarVtable)->SetValueInt(g_nSavedSyncOpens);
            }
        }
    }
    g_bVGuiLoadingFlag2 = false;
    g_bVGuiLoadingActive = false;
}

// @decomp va=0x1402820b0 symbol=CEngineVGui_SetToolsVisible status=cleaned name=CEngineVGui::vfunc_38 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_SetToolsVisible(CEngineVGui* self, bool bVisible)
{
    if (self->m_pToolsPanel)
    {
        self->m_pToolsPanel->SetVisible(bVisible);
    }
}

// @decomp va=0x1402859b0 symbol=CEngineVGui_OnDisconnect status=cleaned name=CEngineVGui::vfunc_39 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_OnDisconnect(CEngineVGui* /*self*/)
{
    if (g_pGameUI)
    {
        g_pGameUI->OnDisconnectFromServer();
    }
}

// @decomp va=0x1402859d0 symbol=CEngineVGui_OnConnect status=cleaned name=CEngineVGui::vfunc_40 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineVGui_OnConnect(CEngineVGui* /*self*/)
{
    if (g_pGameUI)
    {
        g_pGameUI->OnConnectToServer();
    }
}

// ============================================================================
// CIVDebugOverlay
// ============================================================================

// @decomp va=0x140204ae0 symbol=CIVDebugOverlay_IsClientPaused status=cleaned name=CIVDebugOverlay::vfunc_10 subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_IsClientPaused(void* /*self*/)
{
    if (!g_bEnginePaused && g_bClientActive)
    {
        ((IEngineClientSimple*)g_EngineClient)->IsPaused();
    }
}

// @decomp va=0x140209050 symbol=CIVDebugOverlay_SetCameraPos status=cleaned name=CIVDebugOverlay::vfunc_13 subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_SetCameraPos(void* /*self*/, const Vector* pPos)
{
    if (g_bEnginePaused || !g_bClientActive || ((IEngineClientSimple*)g_EngineClient)->IsPaused())
    {
        if (!g_bHasOverlayDraw)
            return;
    }

    EnterCriticalSection(g_DebugOverlayLock);
    g_vDebugOverlayCamPos.x = pPos->x;
    g_vDebugOverlayCamPos.y = pPos->y;
    g_vDebugOverlayCamPos.z = pPos->z;
    g_bDebugOverlayCamSet = true;
    LeaveCriticalSection(g_DebugOverlayLock);
}

// @decomp va=0x140209780 symbol=CIVDebugOverlay_IsOverlayActive status=cleaned name=CIVDebugOverlay::vfunc_17 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CIVDebugOverlay_IsOverlayActive(void* /*self*/, const DebugOverlayItem_t* pItem)
{
    if (pItem->m_nCreationTick != -1)
    {
        return pItem->m_nCreationTick == g_nDebugOverlayTick1;
    }
    if (pItem->m_nOverlayTick != -1)
    {
        return pItem->m_nOverlayTick == g_nDebugOverlayTick2;
    }
    return true;
}

// @decomp va=0x1402097b0 symbol=CIVDebugOverlay_DebugOverlays status=cleaned name=CIVDebugOverlay::vfunc_20 subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_DebugOverlays(void* /*self*/, const void* a, u16 b, int c, float d)
{
    DebugOverlay_DebugDebugOverlays(a, b, c, d);
}

// @decomp va=0x1402097f0 symbol=CIVDebugOverlay_AdvanceTick status=cleaned name=CIVDebugOverlay::vfunc_21 subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_AdvanceTick(void* /*self*/, int nDelta)
{
    if (g_nDebugOverlayState != 3 && nDelta > 0)
    {
        ++g_nDebugOverlayTick3;
    }
}

// @decomp va=0x1402097d0 symbol=CIVDebugOverlay_HasOverlays status=cleaned name=CIVDebugOverlay::vfunc_23 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CIVDebugOverlay_HasOverlays(void* /*self*/)
{
    return g_pDebugOverlayConVar->m_nValue || g_pDebugOverlayList;
}

// @decomp va=0x140209620 symbol=CIVDebugOverlay_ClearClipBox status=cleaned name=CIVDebugOverlay::vfunc_29 subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_ClearClipBox(void* /*self*/)
{
    EnterCriticalSection(g_DebugOverlayLock);
    g_bDebugOverlayClip = false;
    LeaveCriticalSection(g_DebugOverlayLock);
}

// @decomp va=0x140209650 symbol=CIVDebugOverlay_SetClipBox status=cleaned name=CIVDebugOverlay::vfunc_30 subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_SetClipBox(void* /*self*/, const Vector* pMin, const Vector* pMax)
{
    EnterCriticalSection(g_DebugOverlayLock);
    g_vDebugOverlayClipMin.x = pMin->x;
    g_vDebugOverlayClipMin.y = pMin->y;
    g_vDebugOverlayClipMin.z = pMin->z;
    g_vDebugOverlayClipMax.x = pMax->x;
    g_vDebugOverlayClipMax.y = pMax->y;
    g_vDebugOverlayClipMax.z = pMax->z;
    g_bDebugOverlayClip = true;
    LeaveCriticalSection(g_DebugOverlayLock);
}

// @decomp va=0x1402096e0 symbol=CIVDebugOverlay_GetClipBox status=cleaned name=CIVDebugOverlay::vfunc_31 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CIVDebugOverlay_GetClipBox(void* /*self*/, Vector* pMin, Vector* pMax)
{
    EnterCriticalSection(g_DebugOverlayLock);
    if (g_bDebugOverlayClip)
    {
        pMin->x = g_vDebugOverlayClipMin.x;
        pMin->y = g_vDebugOverlayClipMin.y;
        pMin->z = g_vDebugOverlayClipMin.z;
        pMax->x = g_vDebugOverlayClipMax.x;
        pMax->y = g_vDebugOverlayClipMax.y;
        pMax->z = g_vDebugOverlayClipMax.z;
        LeaveCriticalSection(g_DebugOverlayLock);
        return true;
    }
    LeaveCriticalSection(g_DebugOverlayLock);
    return false;
}

// ============================================================================
// CNetworkStringTable
// ============================================================================

// @decomp va=0x14025dee0 symbol=CNetworkStringTable_GetStringUserData status=cleaned name=CNetworkStringTable::vfunc_15 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CNetworkStringTable_GetStringUserData(CNetworkStringTable* self, int nStringNumber, int* pLength)
{
    INetworkStringDict* pDict = self->m_pItems;
    if (self->m_pItemsClientSide && nStringNumber < -1)
    {
        pDict = self->m_pItemsClientSide;
        nStringNumber = -nStringNumber;
    }
    NetStringUserData_t* pItem = (NetStringUserData_t*)pDict->Element(nStringNumber);
    if (pLength)
    {
        *pLength = pItem->m_nLen;
    }
    return pItem->m_pData;
}

// @decomp va=0x14025dfb0 symbol=CNetworkStringTable_UpdateDict status=cleaned name=CNetworkStringTable::vfunc_27 subsys=engine_core
extern "C" DECOMP_NOINLINE void CNetworkStringTable_UpdateDict(CNetworkStringTable* self, int idx)
{
    if (!(self->m_nDictFlags & 1))
        return;
    if (self->m_pItemsClientSide && idx < -1)
        return;
    self->m_pItems->UpdateDictionary(idx);
}

// ============================================================================
// Engine Interface Destructors, CEngineTrace, CVRenderView, CClientState & CEngineClient
// ============================================================================

struct IClientNetworkable_t
{
    virtual void        Slot00() = 0;
    virtual const char* GetClassName() = 0; // +0x08
};

struct IHandleEntity_t
{
    virtual void* GetEntity() = 0; // +0x00
};

struct Edict_t
{
    u8                    m_pad00[0x18];
    IClientNetworkable_t* m_pNetworkable; // +0x18
};

struct Trace_t
{
    u8    m_pad00[0x30];
    float m_flFraction;  // +0x30
    u8    m_pad34[4];
    u8    m_bAllSolid;   // +0x38
    u8    m_bStartSolid; // +0x39
    u8    m_pad3A[0x26];
    void* m_pEnt;        // +0x60
};

struct IClientVGui_t
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void UpdateOverlays() = 0; // +0xA0
};

struct IServerHandler_t
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void OnMessage(void* pData, int nLen) = 0; // +0x20
};

struct IClientStateInner_t
{
    u8  m_pad00[0x1AB0];
    int m_nMode; // +0x1AB0
};

struct CClientState_t
{
    u8                   m_pad00[0x50];
    IClientStateInner_t* m_pInner;      // +0x50
    u8                   m_pad58[0x2E0];
    u8                   m_Buf338[0x18000]; // +0x338
    u8                   m_bFlag18338;  // +0x18338
    u8                   m_pad18339[3];
    int                  m_nField1833C; // +0x1833C
};

struct NetChannelHeader_t
{
    int m_nField00;
    int m_nField04;
    int m_nField08;
};

struct NetChannel_t
{
    u8    m_pad00[0x1EC];
    float m_flField1EC; // +0x1EC
    float m_flField1F0; // +0x1F0
    float m_flField1F4; // +0x1F4
    float m_flField1F8; // +0x1F8
    float m_flField1FC; // +0x1FC
    u8    m_pad200[8];
    int   m_nField208;  // +0x208
    u32   m_pad20C;
    int   m_nField210;  // +0x210
    u8    m_pad214[0xA34];
};
static_assert(sizeof(NetChannel_t) == 0xC48, "NetChannel_t size");

struct DemoHeader_t
{
    u8  m_pad00[0x2C];
    int m_nTick2C; // +0x2C
    int m_nTick30; // +0x30
};

struct IConVarInt_t
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void SetInt(int val) = 0; // +0x80
    u8  m_pad08[0x64];
    int m_nValue; // +0x6C
};

extern "C" {
extern void*             g_IEntityEnumeratorVtable;
extern void*             g_IRecipientFilterVtable;
extern void*             g_CEngineClientVtable;
extern IServerHandler_t* g_pServerHandler;
extern u8                g_EngineVGuiSingleton[64];
extern NetChannel_t*     g_pNetChannel;
extern DemoHeader_t*     g_pDemoPlayer;
extern DemoHeader_t*     g_pDemoRecorder;
extern float             g_flTickInterval;
extern u8                g_RenderLock[0x28];
extern u8                g_MatchLock[0x28];
extern bool              g_bDrawOverlayFlag;
extern Vector            g_vRenderColor;
extern u64               g_nPersistChecksum;
extern u8                g_bPersistMismatch;
extern u64               g_nPersistDataSize;
extern u64               g_nClientSlotCount;
extern u64               g_nClientFrameCount;
extern u8                g_bClientFrameSkip;
extern int               g_nSignonState;
extern int               g_nClientMode;
extern int               g_nClientMaxPlayers;
extern void*             g_pClientLevel;
extern u8                g_ClientStateBase[64];
extern u8                g_bDedicatedFlag;
extern u8                g_bSomeFlag258A;
extern u8                g_bSomeFlag258B;
extern u8                g_bSomeFlag258C;
extern void*             g_pPlaylistKV;
extern void*             g_pPlaylistRoot;
extern void*             g_pPlaylistFilter;
extern void*             g_pPlaylistActive;
extern IConVarInt_t*     g_pConVar252;
extern IConVarInt_t*     g_pConVar110A;
extern IConVarInt_t*     g_pConVar110B;
extern u8                g_PartySearchData[0x1C4];
extern u8                g_MapEntityLump[0x130];
extern int               g_nMatchVal1;
extern int               g_nMatchVal2;
extern int               g_nMatchVal3;
extern int               g_nMatchVal4;
extern u8                g_bMatchFlag1;
extern u8                g_bMatchFlag2;
extern u8                g_bMatchFlag3;
extern u8                g_bMatchFlag4;
extern u8                g_bMatchFlag5;
extern u8                g_bMatchFlag6;

extern void  Engine_memset(void* dst, int val, size_t len);
extern void  Engine_memcpy(void* dst, const void* src, size_t len);
extern void  DebugOverlay_DrawAllOverlays(bool bFlag);
extern void  DebugOverlay_PostDraw();
extern u8    PersistenceProcessDefSourceMsg(const void* pA, void* pB, void* pC);
extern void  ClientState_OnMsg36(void* pMsg);
extern void  Playlists_Load(const char* pData);
extern void  Error(const char* fmt, ...);
extern void  ClientState_OnPersistLoaded();
extern void  ClientState_Call459(void* pState);
extern void* Playlist_QueryKV(void* pKV, void* pFilter, const char* pKey, bool bFlag);
extern bool  Playlist_GetBool94(void* pKV);
extern bool  Playlist_GetBool104(void* pKV);
extern bool  Playlist_GetBool100(void* pKV, bool bDefault);
extern void  Party_UpdatePartySearchStatus(void* pData);
extern void  MapEntityLump_Flatten(void* pLump);
}

// @decomp va=0x1401f9970 symbol=IEntityEnumerator_ScalarDtor status=cleaned name=IEntityEnumerator::`scalar deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* IEntityEnumerator_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IEntityEnumeratorVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x1401fb560 symbol=IRecipientFilter_VectorDtor status=cleaned name=IRecipientFilter::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* IRecipientFilter_VectorDtor(void** self, u32 flags)
{
    *self = &g_IRecipientFilterVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x140220bc0 symbol=CEntityListAlongRay_VectorDtor status=cleaned name=CEntityListAlongRay::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEntityListAlongRay_VectorDtor(void** self, u32 flags)
{
    *self = &g_IEntityEnumeratorVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x2010);
    }
    return self;
}

// @decomp va=0x140259a60 symbol=CTouchLinksClient_ScalarDtor status=cleaned name=CTouchLinks_Client::`scalar deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* CTouchLinksClient_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IEntityEnumeratorVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0xD320);
    }
    return self;
}

// @decomp va=0x140201490 symbol=CEngineClient_ScalarDtor status=cleaned name=CEngineClient::vfunc_463 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_ScalarDtor(void** self, u32 flags)
{
    *self = &g_CEngineClientVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x140220d00 symbol=CEngineTraceServer_GetDebugName status=cleaned name=CEngineTraceServer::vfunc_19 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CEngineTraceServer_GetDebugName(void* /*self*/, const Edict_t* pEnt)
{
    if (pEnt && pEnt->m_pNetworkable)
    {
        return pEnt->m_pNetworkable->GetClassName();
    }
    return "<null>";
}

// @decomp va=0x14021fb00 symbol=CEngineTraceServer_SetTraceEntity status=cleaned name=CEngineTraceServer::vfunc_20 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineTraceServer_SetTraceEntity(void* /*self*/, IHandleEntity_t* pEnt, Trace_t* pTrace)
{
    if (pTrace->m_flFraction < 1.0f || pTrace->m_bAllSolid || pTrace->m_bStartSolid)
    {
        pTrace->m_pEnt = pEnt->GetEntity();
    }
}

// @decomp va=0x14021fab0 symbol=CEngineTraceClient_SetTraceEntity status=cleaned name=CEngineTraceClient::SetTraceEntity subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineTraceClient_SetTraceEntity(void* /*self*/, IHandleEntity_t* pEnt, Trace_t* pTrace)
{
    if (pTrace->m_flFraction < 1.0f || pTrace->m_bAllSolid || pTrace->m_bStartSolid)
    {
        if (!pEnt)
        {
            pTrace->m_pEnt = NULL;
            return;
        }
        pTrace->m_pEnt = pEnt->GetEntity();
    }
}

// @decomp va=0x140285eb0 symbol=CVRenderView_DrawDebugOverlays status=cleaned name=CVRenderView::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_DrawDebugOverlays(void* /*self*/)
{
    EnterCriticalSection(g_RenderLock);
    DebugOverlay_DrawAllOverlays(true);
    LeaveCriticalSection(g_RenderLock);
}

// @decomp va=0x140285ee0 symbol=CVRenderView_DrawOverlaysEx status=cleaned name=CVRenderView::vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_DrawOverlaysEx(void* /*self*/)
{
    ((IClientVGui_t*)g_EngineVGuiSingleton)->UpdateOverlays();
    EnterCriticalSection(g_RenderLock);
    DebugOverlay_DrawAllOverlays(false);
    if (g_bDrawOverlayFlag)
    {
        DebugOverlay_PostDraw();
    }
    LeaveCriticalSection(g_RenderLock);
}

// @decomp va=0x140285f40 symbol=CVRenderView_SetColorModulation status=cleaned name=CVRenderView::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_SetColorModulation(void* /*self*/, const Vector* pColor)
{
    g_vRenderColor.x = pColor->x;
    g_vRenderColor.y = pColor->y;
    g_vRenderColor.z = pColor->z;
}

// @decomp va=0x14028ddb0 symbol=CClientState_ProcessPlaylists status=cleaned name=CClientState::vfunc_10 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessPlaylists(void* /*self*/, u8* pMsg)
{
    Playlists_Load((const char*)(pMsg + 0x21));
    *(int*)(pMsg + 0x7D024) = 0;
    return true;
}

// @decomp va=0x14028d180 symbol=CClientState_ProcessPersistHash status=cleaned name=CClientState::vfunc_25 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessPersistHash(void* /*self*/, u8* pMsg)
{
    if (*(u64*)(pMsg + 0x20) != g_nPersistChecksum)
    {
        Error("Client persistent data definition cache version mismatch with server.\n");
    }
    g_bPersistMismatch = 1;
    return true;
}

// @decomp va=0x14028d160 symbol=CClientState_ProcessPersistDef status=cleaned name=CClientState::vfunc_26 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessPersistDef(void* /*self*/, u8* pMsg)
{
    return PersistenceProcessDefSourceMsg(pMsg + 0x38, *(void**)(pMsg + 0x30), *(void**)(pMsg + 0x20)) != 0;
}

// @decomp va=0x14028d430 symbol=CClientState_ProcessPersistData status=cleaned name=CClientState::vfunc_27 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessPersistData(CClientState_t* self, u8* pMsg)
{
    Engine_memcpy(self->m_Buf338, pMsg + 0x2C, g_nPersistDataSize);
    self->m_bFlag18338 = 1;
    self->m_nField1833C = *(int*)(pMsg + 0x28);
    ClientState_OnPersistLoaded();
    return true;
}

// @decomp va=0x14028d410 symbol=CClientState_ProcessMsg36 status=cleaned name=CClientState::vfunc_36 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessMsg36(CClientState_t* self, void* pMsg)
{
    if (self->m_pInner->m_nMode != 1)
    {
        ClientState_OnMsg36(pMsg);
    }
    return true;
}

// @decomp va=0x14028c990 symbol=CClientState_ProcessMsg37 status=cleaned name=CClientState::vfunc_37 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessMsg37(void* /*self*/, u8* pMsg)
{
    if (g_pServerHandler)
    {
        g_pServerHandler->OnMessage(*(void**)(pMsg + 0x20), *(int*)(pMsg + 0x28));
    }
    return true;
}

// @decomp va=0x140202870 symbol=CEngineClient_IsInGame status=cleaned name=CEngineClient::vfunc_45 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_IsInGame(void* /*self*/)
{
    return !g_bDedicatedFlag && g_pClientLevel && g_nSignonState == 8;
}

// @decomp va=0x1402028a0 symbol=CEngineClient_GetDemoTime status=cleaned name=CEngineClient::vfunc_53 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_GetDemoTime(void* /*self*/)
{
    if (!g_pDemoRecorder)
        return 0.0f;
    return (float)g_pDemoRecorder->m_nTick30 * g_flTickInterval;
}

// @decomp va=0x1401fe2c0 symbol=CEngineClient_PlaylistQuery68 status=cleaned name=CEngineClient::vfunc_68 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_PlaylistQuery68(void* /*self*/, const char* pSection, const char* pKey)
{
    void* pKV = KeyValueTree::FindKey(g_pPlaylistKV, pSection, false);
    if (!pKV)
        return NULL;
    return Playlist_QueryKV(pKV, g_pPlaylistFilter, pKey, true);
}

// @decomp va=0x1401fe300 symbol=CEngineClient_PlaylistQuery69 status=cleaned name=CEngineClient::vfunc_69 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_PlaylistQuery69(void* /*self*/, const char* pSection, const char* pKey)
{
    void* pKV = KeyValueTree::FindKey(g_pPlaylistKV, pSection, false);
    if (!pKV)
        return NULL;
    return Playlist_QueryKV(pKV, g_pPlaylistFilter, pKey, false);
}

// @decomp va=0x1401fe4f0 symbol=CEngineClient_QueryPlaylistTrue status=cleaned name=CEngineClient::vfunc_86 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_QueryPlaylistTrue(void* /*self*/, const char* pKey)
{
    if (!g_pPlaylistActive)
        return NULL;
    return Playlist_QueryKV(g_pPlaylistActive, g_pPlaylistFilter, pKey, true);
}

// @decomp va=0x1401fe520 symbol=CEngineClient_PlaylistQuery87 status=cleaned name=CEngineClient::vfunc_87 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_PlaylistQuery87(void* /*self*/, const char* pKey, const char* pSub)
{
    if (!g_pPlaylistActive)
        return NULL;
    void* pSubKV = KeyValueTree::FindKey(g_pPlaylistRoot, pSub, false);
    return Playlist_QueryKV(g_pPlaylistActive, pSubKV, pKey, true);
}

// @decomp va=0x1401fe570 symbol=CEngineClient_QueryPlaylistFalse status=cleaned name=CEngineClient::vfunc_88 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineClient_QueryPlaylistFalse(void* /*self*/, const char* pKey)
{
    if (!g_pPlaylistActive)
        return NULL;
    return Playlist_QueryKV(g_pPlaylistActive, g_pPlaylistFilter, pKey, false);
}

// @decomp va=0x1401fe600 symbol=CEngineClient_PlaylistBool94 status=cleaned name=CEngineClient::vfunc_94 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_PlaylistBool94(void* /*self*/, const char* pKey)
{
    if (!pKey || !pKey[0])
        return false;
    void* pKV = KeyValueTree::FindKey(g_pPlaylistKV, pKey, false);
    if (!pKV)
        return false;
    return Playlist_GetBool94(pKV);
}

// @decomp va=0x1401fe760 symbol=CEngineClient_PlaylistBool100 status=cleaned name=CEngineClient::vfunc_100 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_PlaylistBool100(void* /*self*/, const char* pKey, bool bDefault)
{
    if (!pKey || !pKey[0])
        return false;
    void* pKV = KeyValueTree::FindKey(g_pPlaylistKV, pKey, false);
    if (!pKV)
        return false;
    return Playlist_GetBool100(pKV, bDefault);
}

// @decomp va=0x1401fe890 symbol=CEngineClient_PlaylistBool104 status=cleaned name=CEngineClient::vfunc_104 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_PlaylistBool104(void* /*self*/, const char* pKey)
{
    if (!pKey || !pKey[0])
        return false;
    void* pKV = KeyValueTree::FindKey(g_pPlaylistKV, pKey, false);
    if (!pKV)
        return false;
    return Playlist_GetBool104(pKV);
}

// @decomp va=0x1401fe8e0 symbol=CEngineClient_ResetPartySearch status=cleaned name=CEngineClient::vfunc_110 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_ResetPartySearch(void* /*self*/)
{
    g_pConVar110A->SetInt(0);
    g_pConVar110B->SetInt(0);
    Engine_memset(g_PartySearchData, 0, 0x1C4);
    Party_UpdatePartySearchStatus(g_PartySearchData);
}

// @decomp va=0x140204b50 symbol=CEngineClient_GetNetFloat1FC status=cleaned name=CEngineClient::vfunc_225 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_GetNetFloat1FC(void* /*self*/, int idx)
{
    if (g_pNetChannel)
        return g_pNetChannel[idx].m_flField1FC;
    return 0.0f;
}

// @decomp va=0x140204b80 symbol=CEngineClient_GetNetFloat1F4 status=cleaned name=CEngineClient::vfunc_226 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_GetNetFloat1F4(void* /*self*/, int idx)
{
    if (g_pNetChannel)
        return g_pNetChannel[idx].m_flField1F4;
    return 0.0f;
}

// @decomp va=0x140204bb0 symbol=CEngineClient_GetNetFloat1F8 status=cleaned name=CEngineClient::vfunc_227 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_GetNetFloat1F8(void* /*self*/, int idx)
{
    if (g_pNetChannel)
        return g_pNetChannel[idx].m_flField1F8;
    return 0.0f;
}

// @decomp va=0x140204be0 symbol=CEngineClient_GetNetFloat1EC status=cleaned name=CEngineClient::vfunc_228 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_GetNetFloat1EC(void* /*self*/, int idx)
{
    if (g_pNetChannel)
        return g_pNetChannel[idx].m_flField1EC;
    return 0.0f;
}

// @decomp va=0x140204c10 symbol=CEngineClient_GetNetFloat1F0 status=cleaned name=CEngineClient::vfunc_229 subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineClient_GetNetFloat1F0(void* /*self*/, int idx)
{
    if (g_pNetChannel)
        return g_pNetChannel[idx].m_flField1F0;
    return 0.0f;
}

// @decomp va=0x140204c40 symbol=CEngineClient_GetNetField210 status=cleaned name=CEngineClient::vfunc_230 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_GetNetField210(void* /*self*/, int idx)
{
    if (g_pNetChannel)
        return g_pNetChannel[idx].m_nField210;
    return 0;
}

// @decomp va=0x140204c70 symbol=CEngineClient_GetNetField208 status=cleaned name=CEngineClient::vfunc_231 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_GetNetField208(void* /*self*/, int idx)
{
    if (g_pNetChannel)
        return g_pNetChannel[idx].m_nField208;
    return 0;
}

// @decomp va=0x140204ca0 symbol=CEngineClient_GetNetField status=cleaned name=CEngineClient::vfunc_232 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_GetNetField(void* /*self*/, int nWhich)
{
    NetChannelHeader_t* pNet = (NetChannelHeader_t*)g_pNetChannel;
    if (!pNet)
        return 0;
    if (nWhich == 0)
        return pNet->m_nField04;
    if (nWhich == 1)
        return pNet->m_nField08;
    return 0;
}

// @decomp va=0x140204ec0 symbol=CEngineClient_CheckState252 status=cleaned name=CEngineClient::vfunc_252 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_CheckState252(void* /*self*/)
{
    return g_pConVar252->m_nValue != 0 && g_nClientMaxPlayers != 3 && g_nClientMode != 1;
}

// @decomp va=0x140204f50 symbol=CEngineClient_CheckFlags258 status=cleaned name=CEngineClient::vfunc_258 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_CheckFlags258(void* /*self*/)
{
    return !g_bSomeFlag258A && g_bSomeFlag258B && g_bSomeFlag258C;
}

// @decomp va=0x140205140 symbol=CEngineClient_GetMapEntitiesString status=cleaned name=CEngineClient::vfunc_262 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CEngineClient_GetMapEntitiesString(void* /*self*/)
{
    MapEntityLump_Flatten(g_MapEntityLump);
    return g_MapEntityLump[0x128] ? *(const char**)(g_MapEntityLump + 0x108) : NULL;
}

// @decomp va=0x140205900 symbol=CEngineClient_IsCurrentFrame status=cleaned name=CEngineClient::vfunc_307 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_IsCurrentFrame(void* /*self*/)
{
    if (g_bClientFrameSkip)
        return false;
    return g_nClientFrameCount == g_nClientSlotCount;
}

// @decomp va=0x1401ff5a0 symbol=CEngineClient_GetDemoTick status=cleaned name=CEngineClient::vfunc_336 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_GetDemoTick(void* /*self*/)
{
    if (g_pDemoPlayer)
        return g_pDemoPlayer->m_nTick30;
    if (!g_pDemoRecorder)
        return 0;
    return g_pDemoRecorder->m_nTick2C;
}

// @decomp va=0x140200d40 symbol=CEngineClient_GetMatchDiff status=cleaned name=CEngineClient::vfunc_435 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_GetMatchDiff(void* /*self*/)
{
    AcquireSRWLockExclusive(g_MatchLock);
    int val = g_nMatchVal3 - g_nMatchVal4;
    ReleaseSRWLockExclusive(g_MatchLock);
    return val;
}

// @decomp va=0x140200d80 symbol=CEngineClient_ConsumeMatchFlag6 status=cleaned name=CEngineClient::vfunc_436 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 CEngineClient_ConsumeMatchFlag6(void* /*self*/)
{
    AcquireSRWLockExclusive(g_MatchLock);
    u8 val = g_bMatchFlag6;
    g_bMatchFlag6 = 0;
    ReleaseSRWLockExclusive(g_MatchLock);
    return val;
}

// @decomp va=0x140200dc0 symbol=CEngineClient_GetMatchFlag1 status=cleaned name=CEngineClient::vfunc_437 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 CEngineClient_GetMatchFlag1(void* /*self*/)
{
    AcquireSRWLockExclusive(g_MatchLock);
    u8 val = g_bMatchFlag1;
    ReleaseSRWLockExclusive(g_MatchLock);
    return val;
}

// @decomp va=0x140201050 symbol=CEngineClient_GetMatchVal1 status=cleaned name=CEngineClient::vfunc_444 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_GetMatchVal1(void* /*self*/)
{
    AcquireSRWLockExclusive(g_MatchLock);
    int val = g_nMatchVal1;
    ReleaseSRWLockExclusive(g_MatchLock);
    return val;
}

// @decomp va=0x140201080 symbol=CEngineClient_GetMatchFlag2 status=cleaned name=CEngineClient::vfunc_445 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 CEngineClient_GetMatchFlag2(void* /*self*/)
{
    AcquireSRWLockExclusive(g_MatchLock);
    u8 val = g_bMatchFlag2;
    ReleaseSRWLockExclusive(g_MatchLock);
    return val;
}

// @decomp va=0x1402010b0 symbol=CEngineClient_GetMatchFlag3 status=cleaned name=CEngineClient::vfunc_446 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 CEngineClient_GetMatchFlag3(void* /*self*/)
{
    AcquireSRWLockExclusive(g_MatchLock);
    u8 val = g_bMatchFlag3;
    ReleaseSRWLockExclusive(g_MatchLock);
    return val;
}

// @decomp va=0x140201250 symbol=CEngineClient_GetMatchVal2 status=cleaned name=CEngineClient::vfunc_451 subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineClient_GetMatchVal2(void* /*self*/)
{
    AcquireSRWLockExclusive(g_MatchLock);
    int val = g_nMatchVal2;
    ReleaseSRWLockExclusive(g_MatchLock);
    return val;
}

// @decomp va=0x140201280 symbol=CEngineClient_GetMatchFlag4 status=cleaned name=CEngineClient::vfunc_452 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 CEngineClient_GetMatchFlag4(void* /*self*/)
{
    AcquireSRWLockExclusive(g_MatchLock);
    u8 val = g_bMatchFlag4;
    ReleaseSRWLockExclusive(g_MatchLock);
    return val;
}

// @decomp va=0x1402012b0 symbol=CEngineClient_GetMatchFlag5 status=cleaned name=CEngineClient::vfunc_453 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 CEngineClient_GetMatchFlag5(void* /*self*/)
{
    AcquireSRWLockExclusive(g_MatchLock);
    u8 val = g_bMatchFlag5;
    ReleaseSRWLockExclusive(g_MatchLock);
    return val;
}

// @decomp va=0x140201440 symbol=CEngineClient_Call459 status=cleaned name=CEngineClient::vfunc_459 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_Call459(void* /*self*/)
{
    if (g_nSignonState >= 2 && g_nClientMode != 1)
    {
        ClientState_Call459(g_ClientStateBase);
    }
}
