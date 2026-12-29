// Supporting engine utility, ConVar, KeyValues, RNG, and client-interface methods (physics module range)

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// External runtime / engine interfaces & symbols
// ---------------------------------------------------------------------------

class ICVarQuery
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Init() = 0;
};

class IConsoleDisplayFunc
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void GetConsoleText(char* pchText, size_t bufSize) const = 0;
};

class ConCommandBase
{
public:
    virtual ~ConCommandBase() = 0;
    virtual bool IsCommand() const = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual s32 GetDLLIdentifier() const = 0;

    ConCommandBase* m_pNext;
    bool m_bRegistered;
};

class IConVarSystem
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void UnregisterConCommands(s32 id) = 0;
};

class IUniformRandomStream
{
public:
    virtual void SetSeed(int iSeed) = 0;
    virtual float RandomFloat(float flMinVal, float flMaxVal) = 0;
    virtual float RandomFloatExp(float flMinVal, float flMaxVal, float flExponent) = 0;
    virtual int RandomInt(int iMinVal, int iMaxVal) = 0;
};

class IClientModeVTable
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual bool ShouldDrawBlurEffect() = 0;
};

class IClientModeMgr
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual IClientModeVTable* GetClientMode() = 0;
};

class IClientEntityList
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void* GetClientPlayer(int nSlot) = 0;
};

class IVGuiPaintHelper
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual bool IsChildPaintBlocked() = 0;
};

class IBaseClientRenderTargetsImpl
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void InitRenderTargets() = 0;
};

extern "C" {
    s64 g_nKeyValuesMemoryUsed;
    ICVarQuery* g_pCVarQuery;
    extern u8 g_DefaultCVarQuery[1];
    extern u8 g_DefaultCVarQueryConnect[1];
    void* g_pVoiceMgr;
    IVGuiPaintHelper* g_pVGuiPaintHelper;
    IClientEntityList* g_pClientEntityList;
    IClientModeMgr* g_pClientModeMgr;
    IConVarSystem* g_pCVar;
    bool g_bConVarConnected;
    s32 g_nConVarDLLIdentifier;
    void* g_pAppSystemFactory;
    extern u8 g_DefaultAppSystemFactory[1];
    s32 g_nAppSystemConnectCount;
    void* g_pMaterialSystem;
    void* g_pMaterialSystemSave;
    void* g_pMaterialSystemConfig;
    extern u8 g_ClientRenderTargets[8];

    void Support_OperatorDelete(void* ptr, size_t size);
    ConCommandBase* CCvar_FindCommandBaseInternal(void* list, const char* name);
    void VoiceMgr_WarnNull();
    float C_Player_GetAirSlowMoScale(void* player);
    void CAimAssistTargets_RemoveInternal(void* list, void** pEnt);
    void* ClientModeShared_GetAnimMapTable();
    void* ClientModeShared_LookupAnimMap(void* table, const char* name);
    int C_Player_GetObserverMode(void* player);
    int CVTFTexture_ComputeFaceSize_1405A34A0(void* self, int mip, int mipCount);
    int Support_strcmp(const char* a, const char* b);
    void CHLClient_SetupPlayerView(void* player, void* view);
    void CMatSystemSurface_DrawSetTextColorRGBA(void* self, int r, int g, int b, int a);
    void ClientSidePickup_Spawn(int a, int b, void* c, int d, int e, int f);
    void RegisterConVarsInternal(int a, int b);
    void* Support_memset(void* dst, int val, size_t count);
    void* Support_memmove(void* dst, const void* src, size_t count);
    void* CColorCorrectionMgr_AddColorCorrection(void* self, const char* name, const char* file, s32 flags);
    s32 CColorCorrectionMgr_SetLookupWeight(void* self, void* handle, bool bEnable);
    void* ClientModeShared_GetMessageMapTable();
    void* ClientModeShared_LookupMessageMap(void* table, const char* name);
    void* ClientModeShared_GetKBMapTable();
    void* ClientModeShared_LookupKBMap(void* table, const char* name);
    void CCvar_ClearCommandHash(void* hash, bool bClear);
    void CCvar_InsertCommandHash(void* hash, ConCommandBase* cmd);
    float Support_ceilf(float x);

    extern void* g_IClassMap_vftable;
    extern void* g_IHandleEntity_vftable;
    extern void* g_IClientModelRenderable_vftable;
    extern void* g_IClientThinkable_vftable;
    extern void* g_IClientMode_vftable;
    extern void* g_C_PlayerState_vftable;
    extern void* g_C_BaseEntityClassList_vftable;
}

// ---------------------------------------------------------------------------
// Structures
// ---------------------------------------------------------------------------

struct IHandleEntity
{
    void* vftable;
    u32 m_RefEHandle;
};

struct ClientModeShared
{
    u8 _pad00[0x30];
    float m_flBlurFade;
};

struct CCvar
{
    void* vftable;
    void** m_pGlobalChangeCallbacks;
    u8 _pad10[0x10];
    s32 m_nGlobalChangeCallbackCount;
    u32 _pad24;
    IConsoleDisplayFunc** m_pConsoleDisplayFuncs;
    u8 _pad30[0x10];
    s32 m_nConsoleDisplayFuncCount;
    u32 _pad44;
    s32 m_nNextDLLIdentifier;
    u32 _pad4C;
    ConCommandBase* m_pConCommandList;
    u8 m_ConCommandHash[0xD0];
    s32 m_nMaxSplitScreenSlots;
    u8 _pad12C[0x1C];
    s32 m_nQueuedConVarSetCount;
    u8 _pad14C[0x04];
    bool m_bMaterialThreadSetAllowed;
};

struct CColorCorrectionMgr
{
    void* vftable;
    u8 m_Entries[0x200];
    u8 _pad208[0x20];
    void* m_pDefaultHandle;
};

struct Rect_t
{
    s32 x;
    s32 y;
    s32 width;
    s32 height;
};

struct CKeyValuesSystem
{
    void* vftable;
    s64 m_iMaxKeyValuesSize;
    u8 _pad10[0x18];
    const char* m_pSymbolStrings;
};

class IProcess
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual bool IsComplete() = 0;
};

extern "C" {
    __declspec(dllimport) u32 __stdcall WaitForSingleObject(void* hHandle, u32 dwMilliseconds);
    __declspec(dllimport) s32 __stdcall GetExitCodeProcess(void* hProcess, u32* lpExitCode);
    __declspec(dllimport) s32 __stdcall TerminateProcess(void* hProcess, u32 uExitCode);
}

struct CProcess
{
    void* vftable;
    u8 _pad08[0x08];
    void* m_hStdinWrite;
    u8 _pad18[0x20];
    void* m_hProcess;
    u8 _pad40[0x98];
    u8 m_Stderr[1];
};

struct CProcessUtils
{
    u8 _pad00[0x60];
    bool m_bInitialized;
};

struct CBaseResourcePrecacher
{
    u8 _pad00[0x18];
    void (__fastcall* m_pfnCache)(void* pResource, bool bPrecache);
};

struct CVTFTexture
{
    u8 _pad00[0x1C];
    s32 m_nMipCount;
    u8 _pad20[0x04];
    s32 m_nFrameCount;
    s32 m_nFaceCount;
};

struct CAimAssistTargets
{
    u8 _pad00[0x20];
    u8 m_Targets[1];
};

// ---------------------------------------------------------------------------
// Simple accessors & leaf helpers
// ---------------------------------------------------------------------------

// @decomp va=0x1405a82b0 symbol=IHandleEntity_SetRefEHandle status=cleaned name=IHandleEntity::SetRefEHandle subsys=physics
extern "C" DECOMP_NOINLINE void IHandleEntity_SetRefEHandle(IHandleEntity* self, const u32* handle)
{
    self->m_RefEHandle = *handle;
}

// @decomp va=0x1405b92e0 symbol=ClientModeShared_GetBlurFade status=cleaned name=ClientModeShared::GetBlurFade subsys=physics
extern "C" DECOMP_NOINLINE float ClientModeShared_GetBlurFade(ClientModeShared* self)
{
    return self->m_flBlurFade;
}

// @decomp va=0x14059a050 symbol=CCvar_SetMaxSplitScreenSlots status=cleaned name=CCvar::SetMaxSplitScreenSlots subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_SetMaxSplitScreenSlots(CCvar* self, s32 slots)
{
    self->m_nMaxSplitScreenSlots = slots;
}

// @decomp va=0x14059a060 symbol=CCvar_GetMaxSplitScreenSlots status=cleaned name=CCvar::GetMaxSplitScreenSlots subsys=physics
extern "C" DECOMP_NOINLINE s32 CCvar_GetMaxSplitScreenSlots(CCvar* self)
{
    return self->m_nMaxSplitScreenSlots;
}

// @decomp va=0x1405988b0 symbol=CCvar_IsMaterialThreadSetAllowed status=cleaned name=CCvar::IsMaterialThreadSetAllowed subsys=physics
extern "C" DECOMP_NOINLINE bool CCvar_IsMaterialThreadSetAllowed(CCvar* self)
{
    return self->m_bMaterialThreadSetAllowed;
}

// @decomp va=0x14059d780 symbol=CKeyValuesSystem_GetMemoryUsed status=cleaned name=CKeyValuesSystem::GetMemoryUsed subsys=physics
extern "C" DECOMP_NOINLINE s64 CKeyValuesSystem_GetMemoryUsed(CKeyValuesSystem* self)
{
    (void)self;
    return g_nKeyValuesMemoryUsed;
}

// @decomp va=0x14059f240 symbol=CProcess_GetStderr status=cleaned name=CProcess::GetStderr subsys=physics
extern "C" DECOMP_NOINLINE void* CProcess_GetStderr(CProcess* self)
{
    return self->m_Stderr;
}

// @decomp va=0x1405a9a40 symbol=CColorCorrectionMgr_Name status=cleaned name=CColorCorrectionMgr::Name subsys=physics
extern "C" DECOMP_NOINLINE const char* CColorCorrectionMgr_Name(void* self)
{
    (void)self;
    return "Color Correction Mgr";
}

// @decomp va=0x1405b49d0 symbol=CCascadeLightManager_Name status=cleaned name=CCascadeLightManager::Name subsys=physics
extern "C" DECOMP_NOINLINE const char* CCascadeLightManager_Name(void* self)
{
    (void)self;
    return "CCascadeLightManager";
}

// @decomp va=0x1405983a0 symbol=CCvar_FindCommandBase status=cleaned name=CCvar::FindCommandBase subsys=physics
extern "C" DECOMP_NOINLINE ConCommandBase* CCvar_FindCommandBase(CCvar* self, const char* name)
{
    return CCvar_FindCommandBaseInternal(self->m_ConCommandHash, name);
}

// @decomp va=0x140597fd0 symbol=CCvar_AllocateDLLIdentifier status=cleaned name=CCvar::AllocateDLLIdentifier subsys=physics
extern "C" DECOMP_NOINLINE s32 CCvar_AllocateDLLIdentifier(CCvar* self)
{
    return self->m_nNextDLLIdentifier++;
}

// @decomp va=0x140598a00 symbol=CCvar_HasQueuedMaterialThreadConVarSets status=cleaned name=CCvar::HasQueuedMaterialThreadConVarSets subsys=physics
extern "C" DECOMP_NOINLINE bool CCvar_HasQueuedMaterialThreadConVarSets(CCvar* self)
{
    return self->m_nQueuedConVarSetCount > 0;
}

// @decomp va=0x14059d0e0 symbol=CKeyValuesSystem_RegisterSizeofKeyValues status=cleaned name=CKeyValuesSystem::RegisterSizeofKeyValues subsys=physics
extern "C" DECOMP_NOINLINE void CKeyValuesSystem_RegisterSizeofKeyValues(CKeyValuesSystem* self, s64 size)
{
    if (size > self->m_iMaxKeyValuesSize)
    {
        self->m_iMaxKeyValuesSize = size;
    }
}

// @decomp va=0x1405a0230 symbol=CUniformRandomStream_RandomIntZeroMax status=cleaned name=CUniformRandomStream::RandomIntZeroMax subsys=physics
extern "C" DECOMP_NOINLINE int CUniformRandomStream_RandomIntZeroMax(IUniformRandomStream* self)
{
    return self->RandomInt(0, 0x7FFF);
}

// @decomp va=0x1405b9380 symbol=CGameClientExports_MutePlayerGameVoice status=cleaned name=CGameClientExports::MutePlayerGameVoice subsys=physics
extern "C" DECOMP_NOINLINE void CGameClientExports_MutePlayerGameVoice(void* self)
{
    (void)self;
    if (!g_pVoiceMgr)
    {
        VoiceMgr_WarnNull();
    }
}

// @decomp va=0x14059d760 symbol=CKeyValuesSystem_GetStringForSymbol status=cleaned name=CKeyValuesSystem::GetStringForSymbol subsys=physics
extern "C" DECOMP_NOINLINE const char* CKeyValuesSystem_GetStringForSymbol(CKeyValuesSystem* self, s32 symbol)
{
    if (symbol == -1)
    {
        return "";
    }
    return self->m_pSymbolStrings + symbol;
}

// @decomp va=0x140597fb0 symbol=CCvar_InstallCVarQuery status=cleaned name=CCvar::InstallCVarQuery subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_InstallCVarQuery(CCvar* self, ICVarQuery* pQuery)
{
    (void)self;
    g_pCVarQuery = pQuery ? pQuery : reinterpret_cast<ICVarQuery*>(g_DefaultCVarQuery);
}

// @decomp va=0x1405b9360 symbol=CGameClientExports_IsPlayerGameVoiceMuted status=cleaned name=CGameClientExports::IsPlayerGameVoiceMuted subsys=physics
extern "C" DECOMP_NOINLINE bool CGameClientExports_IsPlayerGameVoiceMuted(void* self)
{
    (void)self;
    if (!g_pVoiceMgr)
    {
        VoiceMgr_WarnNull();
    }
    return false;
}

// @decomp va=0x140597f60 symbol=CCvar_Init status=cleaned name=CCvar::Init subsys=physics
extern "C" DECOMP_NOINLINE s32 CCvar_Init(CCvar* self)
{
    (void)self;
    g_pCVarQuery->Init();
    return 1;
}

// @decomp va=0x140598fe0 symbol=CCvar_GetConsoleText status=cleaned name=CCvar::GetConsoleText subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_GetConsoleText(CCvar* self, int nIndex, char* pchText, size_t bufSize)
{
    self->m_pConsoleDisplayFuncs[nIndex]->GetConsoleText(pchText, bufSize);
}

// @decomp va=0x1405ad740 symbol=CAimAssistTargets_OnEntityDeleted status=cleaned name=CAimAssistTargets::OnEntityDeleted subsys=physics
extern "C" DECOMP_NOINLINE void CAimAssistTargets_OnEntityDeleted(CAimAssistTargets* self, void* pEnt)
{
    CAimAssistTargets_RemoveInternal(self->m_Targets, &pEnt);
}

// @decomp va=0x1405b9240 symbol=ClientModeShared_GetAnimMap status=cleaned name=ClientModeShared::GetAnimMap subsys=physics
extern "C" DECOMP_NOINLINE void* ClientModeShared_GetAnimMap(void* self)
{
    (void)self;
    return ClientModeShared_LookupAnimMap(ClientModeShared_GetAnimMapTable(), "ClientModeShared");
}

// @decomp va=0x140545fb0 symbol=CMatSystemSurface_ShouldPaintChildPanel status=cleaned name=CMatSystemSurface::ShouldPaintChildPanel subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_ShouldPaintChildPanel(void* self)
{
    (void)self;
    return !g_pVGuiPaintHelper->IsChildPaintBlocked();
}

// @decomp va=0x1405aa3c0 symbol=C_Player_IsThirdPersonObserver status=cleaned name=C_Player::IsThirdPersonObserver subsys=physics
extern "C" DECOMP_NOINLINE bool C_Player_IsThirdPersonObserver(void* self)
{
    int mode = C_Player_GetObserverMode(self);
    return mode != 0 && mode != 4 && mode != 5;
}

// @decomp va=0x1405a3570 symbol=CVTFTexture_ComputeTotalSize status=cleaned name=CVTFTexture::ComputeTotalSize subsys=physics
extern "C" DECOMP_NOINLINE s32 CVTFTexture_ComputeTotalSize(CVTFTexture* self)
{
    s32 mipBytes = CVTFTexture_ComputeFaceSize_1405A34A0(self, 0, self->m_nMipCount);
    return mipBytes * (self->m_nFaceCount * self->m_nFrameCount);
}

// ---------------------------------------------------------------------------
// Interface deleting destructors
// ---------------------------------------------------------------------------

// @decomp va=0x1405a8020 symbol=IClassMap_VectorDtor status=cleaned name=IClassMap::VectorDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* IClassMap_VectorDtor(void** self, u32 flags)
{
    *self = &g_IClassMap_vftable;
    if (flags & 1) Support_OperatorDelete(self, 8);
    return self;
}

// @decomp va=0x1405a82c0 symbol=IHandleEntity_ScalarDtor status=cleaned name=IHandleEntity::ScalarDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* IHandleEntity_ScalarDtor(void** self, u32 flags)
{
    *self = &g_IHandleEntity_vftable;
    if (flags & 1) Support_OperatorDelete(self, 0x10);
    return self;
}

// @decomp va=0x1405a83a0 symbol=IClientModelRenderable_VectorDtor status=cleaned name=IClientModelRenderable::VectorDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* IClientModelRenderable_VectorDtor(void** self, u32 flags)
{
    *self = &g_IClientModelRenderable_vftable;
    if (flags & 1) Support_OperatorDelete(self, 8);
    return self;
}

// @decomp va=0x1405a8400 symbol=IClientThinkable_VectorDtor status=cleaned name=IClientThinkable::VectorDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* IClientThinkable_VectorDtor(void** self, u32 flags)
{
    *self = &g_IClientThinkable_vftable;
    if (flags & 1) Support_OperatorDelete(self, 8);
    return self;
}

// @decomp va=0x1405a9a50 symbol=IClientMode_VectorDtor status=cleaned name=IClientMode::VectorDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* IClientMode_VectorDtor(void** self, u32 flags)
{
    *self = &g_IClientMode_vftable;
    if (flags & 1) Support_OperatorDelete(self, 8);
    return self;
}

// @decomp va=0x1405a9f30 symbol=C_PlayerState_ScalarDtor status=cleaned name=C_PlayerState::ScalarDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* C_PlayerState_ScalarDtor(void** self, u32 flags)
{
    *self = &g_C_PlayerState_vftable;
    if (flags & 1) Support_OperatorDelete(self, 0x80);
    return self;
}

// @decomp va=0x1405b9330 symbol=C_BaseEntityClassList_ScalarDtor status=cleaned name=C_BaseEntityClassList::ScalarDeletingDestructor subsys=physics
extern "C" DECOMP_NOINLINE void* C_BaseEntityClassList_ScalarDtor(void** self, u32 flags)
{
    *self = &g_C_BaseEntityClassList_vftable;
    if (flags & 1) Support_OperatorDelete(self, 0x10);
    return self;
}

// ---------------------------------------------------------------------------
// CCvar / Client / Surface / Random / UTF8 logic functions
// ---------------------------------------------------------------------------

// @decomp va=0x140597f80 symbol=CCvar_QueryInterface status=cleaned name=CCvar::QueryInterface subsys=physics
extern "C" DECOMP_NOINLINE void* CCvar_QueryInterface(CCvar* self, const char* pInterfaceName)
{
    if (Support_strcmp(pInterfaceName, "VEngineCvar007") == 0)
    {
        return self;
    }
    return nullptr;
}

// @decomp va=0x1405bb280 symbol=CHLClient_GetPlayerView status=cleaned name=CHLClient::GetPlayerView subsys=physics
extern "C" DECOMP_NOINLINE bool CHLClient_GetPlayerView(void* self, void* playerView)
{
    (void)self;
    void* pPlayer = g_pClientEntityList->GetClientPlayer(-1);
    CHLClient_SetupPlayerView(pPlayer, playerView);
    return true;
}

// @decomp va=0x140544b30 symbol=CMatSystemSurface_DrawSetTextColor status=cleaned name=CMatSystemSurface::DrawSetTextColor subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_DrawSetTextColor(void* self, u32 col)
{
    CMatSystemSurface_DrawSetTextColorRGBA(
        self,
        static_cast<u8>(col),
        static_cast<u8>(col >> 8),
        static_cast<u8>(col >> 16),
        static_cast<u8>(col >> 24));
}

// @decomp va=0x1405983b0 symbol=CCvar_FindVar status=cleaned name=CCvar::FindVar subsys=physics
extern "C" DECOMP_NOINLINE ConCommandBase* CCvar_FindVar(CCvar* self, const char* name)
{
    ConCommandBase* pVar = CCvar_FindCommandBaseInternal(self->m_ConCommandHash, name);
    if (!pVar)
    {
        return nullptr;
    }
    return pVar->IsCommand() ? nullptr : pVar;
}

// @decomp va=0x14059f280 symbol=CProcessUtils_Init status=cleaned name=CProcessUtils::Init subsys=physics
extern "C" DECOMP_NOINLINE s32 CProcessUtils_Init(CProcessUtils* self)
{
    if (g_pCVar)
    {
        RegisterConVarsInternal(0, 0);
    }
    self->m_bInitialized = true;
    return 1;
}

// @decomp va=0x1405b49e0 symbol=CBaseClientRenderTargets_InitClientRenderTargets status=cleaned name=CBaseClientRenderTargets::InitClientRenderTargets subsys=physics
extern "C" DECOMP_NOINLINE void CBaseClientRenderTargets_InitClientRenderTargets(void* self, void* pMaterialSystem, void* pConfig)
{
    (void)self;
    void* pSaved = g_pMaterialSystemSave;
    g_pMaterialSystemSave = pMaterialSystem;
    g_pMaterialSystem = pMaterialSystem;
    g_pMaterialSystemConfig = pConfig;
    reinterpret_cast<IBaseClientRenderTargetsImpl*>(g_ClientRenderTargets)->InitRenderTargets();
    g_pMaterialSystemSave = pSaved;
}

// @decomp va=0x140597f10 symbol=CCvar_Disconnect status=cleaned name=CCvar::Disconnect subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_Disconnect(CCvar* self)
{
    (void)self;
    if (g_pCVar && g_bConVarConnected)
    {
        g_pCVar->UnregisterConCommands(g_nConVarDLLIdentifier);
        g_nConVarDLLIdentifier = -1;
        g_bConVarConnected = false;
    }
    g_pCVarQuery = nullptr;
}

// @decomp va=0x14059f020 symbol=CProcess_IsComplete status=cleaned name=CProcess::IsComplete subsys=physics
extern "C" DECOMP_NOINLINE bool CProcess_IsComplete(CProcess* self)
{
    return WaitForSingleObject(self->m_hProcess, 0) != 0x102u;
}

// @decomp va=0x14059f250 symbol=CProcess_GetExitCode status=cleaned name=CProcess::GetExitCode subsys=physics
extern "C" DECOMP_NOINLINE s32 CProcess_GetExitCode(CProcess* self)
{
    u32 exitCode;
    if (GetExitCodeProcess(self->m_hProcess, &exitCode))
    {
        if (exitCode != 0x103u)
        {
            return static_cast<s32>(exitCode);
        }
    }
    return -1;
}

// @decomp va=0x14059eff0 symbol=CProcess_Abort status=cleaned name=CProcess::Abort subsys=physics
extern "C" DECOMP_NOINLINE void CProcess_Abort(CProcess* self)
{
    if (!reinterpret_cast<IProcess*>(self)->IsComplete())
    {
        TerminateProcess(self->m_hProcess, 1u);
    }
}

// @decomp va=0x1405bd2d0 symbol=CHLClient_GrantClientSidePickup status=cleaned name=CHLClient::GrantClientSidePickup subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_GrantClientSidePickup(void* self, int a2, int a3, void* a4, int a5, int a6, int a7)
{
    (void)self;
    ClientSidePickup_Spawn(a2, a3, a4, a5, a6, a7);
}
