#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include "vscript/script_diagnostics.h"
#include "mathlib/vector.h"

// ---------------------------------------------------------------------------
// Source Engine client entities, C_BaseAnimating, C_PlayerWaypoint,
// C_PropData, C_PrecacheRegister, CCascadeLightManager, and enumerators
// ---------------------------------------------------------------------------

struct KeyBindingListenerVec_t
{
    void** m_pElements; // +0x00
    s64 m_nAllocCount;  // +0x08
    s64 m_nGrowSize;    // +0x10
    int m_nSize;        // +0x18
    int m_nPad;         // +0x1c
};

struct CKeyBindingListenerMgr
{
    void* vftable;
    KeyBindingListenerVec_t m_Buckets[1];
};

class IClientUnknownEnt
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void* GetIClientEntity() = 0; // +0x28
    virtual void* GetBaseEntity() = 0;    // +0x30
};

struct CEntInfoAnim
{
    IClientUnknownEnt* m_pEntity;
    int m_SerialNumber;
    int m_Pad;
    void* m_pPrev;
    void* m_pNext;
};

struct GenericVTableObj
{
    void* vftable;
};

class C_BaseEntityAnim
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
    virtual bool IsViewModel() = 0; // +0x140
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0;
    virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0;
    virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0;
    virtual void vf1e8() = 0; virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0;
    virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0;
    virtual void vf228() = 0; virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0;
    virtual void vf248() = 0; virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0;
    virtual void vf268() = 0; virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0;
    virtual void vf288() = 0; virtual void vf290() = 0;
    virtual bool GetAttachment(int nIndex, Vector* pOutOrigin) = 0; // +0x298

    u32 m_RefEHandle;           // +0x08
    u8 pad0c[0x2c];
    int m_nEntIndex;            // +0x38
    u8 pad3c[0x5c];
    u32 m_nFlags;               // +0x98
    u8 pad9c[0x0c];
    s16 m_nModelIndex;          // +0xa8
    u8 pad_aa[0xa16];
    u8 m_TouchingEnts[0x30];    // +0xac0
    u8 pad_af0[0x200];
    u32 m_hWaypointTrackEnt;    // +0xcf0
    int m_nWaypointTrackType;   // +0xcf4
    int m_nWaypointTrackParam;  // +0xcf8
    int m_nWaypointTrackModel;  // +0xcfc
    u8 pad_d00[0x980];
    bool m_bAdjustViewModelFOV; // +0x1680
};

class IMaterialSystemAnim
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
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150() = 0;
    virtual void RemoveModeChangeCallBack(void* pfn) = 0; // +0x158
    virtual void vf160() = 0;
    virtual void RemoveRestoreFunc(void* pfn) = 0; // +0x168
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0; virtual void vf1f8() = 0; virtual void vf200() = 0; virtual void vf208() = 0;
    virtual void vf210() = 0; virtual void vf218() = 0; virtual void vf220() = 0; virtual void vf228() = 0;
    virtual void vf230() = 0; virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0;
    virtual void vf250() = 0; virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0;
    virtual void vf270() = 0; virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0;
    virtual void vf290() = 0; virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0;
    virtual void vf2b0() = 0; virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0;
    virtual void vf2d0() = 0; virtual void vf2d8() = 0; virtual void vf2e0() = 0; virtual void vf2e8() = 0;
    virtual void vf2f0() = 0; virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0;
    virtual void AddCacheResourceCallback(void* pfn) = 0; // +0x310
};

class IResourcePrecacheMgr
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void RegisterPrecacheHandler(void* pHandler, int a, int b) = 0; // +0x40
    virtual void UnregisterPrecacheHandler(void* pHandler) = 0;             // +0x48
};

struct C_FlaggedEntitiesEnum
{
    void* vftable;
    C_BaseEntityAnim** m_pList; // +0x08
    int m_nListMax;             // +0x10
    int m_nFlagMask;            // +0x14
    int m_nCount;               // +0x18
    const char* m_pszDebugName; // +0x20
};

class IClientEntityListQuery
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0;
    virtual IClientUnknownEnt* GetClientUnknownFromHandleAlt(u32* pHandle) = 0; // +0x28
};

struct PropDataEntry_t
{
    const char* m_pszModelA;
    const char* m_pszModelB;
    u64 m_Pad10;
    int m_nIndexA;
    int m_nIndexB;
};

class IModelInfoPropData
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual int FindOrLoadModel(const char* pszName, bool bPreload) = 0; // +0x18
};

struct C_PropData
{
    u8 pad00[0x18];
    bool m_bInitialized; // +0x18
    u8 pad19[0x17];
    u8 m_Dict[0x20];     // +0x30
};

extern "C" {
extern int g_nSomEventType;
extern Vector g_vecZeroAnim;
extern IMaterialSystemAnim* g_pMaterialSystemAnim;
extern IResourcePrecacheMgr* g_pResourcePrecacheMgr;
extern u8 g_PrecacheHandlerObj;
extern u8 g_ClientEntityListQueryObj[];
extern PropDataEntry_t g_PropDataTable[15];
extern u8 g_ModelInfoPropDataObj[];
extern int g_nPropDataResetId;
extern void* g_pVoiceStatusSingleton;

extern void* g_IPredictionSystemVftable;
extern void* g_IInputVftable;
extern void* g_IPartitionEnumVftable;
extern void* g_IPredictionVftable;
extern void* g_IPanelMetaClassMgrVftable;
extern void* g_IForEachEntVftable;
extern void* g_IGameMovementVftable;
extern void* g_IEntityDataInstVftable;
extern void* g_CVoiceStatusVftable;
extern const char g_szEmitSoundEmptyFmt[];
extern const char g_szFlaggedEnumOverflowFmt[];

void KeyBindingVec_EnsureCapacity(void* pVec, int num);
void CSOM_AddEventToQueue(const char* pszSound);
void CSOM_DispatchQueuedEvents(int nCount);
const char* C_BaseEntity_GetClassName(C_BaseEntityAnim* self);
void CascadeLight_OnRestore();
int TriggerTouching_Find(void* pList, u32* pHandle);
void Precache_InitTable();
void Precache_OnCacheResource();
void PropDataDict_Clear(void* pDict);
void C_PropData_ParseFile(C_PropData* self);
}

// @decomp va=0x1405c1070 symbol=CKeyBindingListenerMgr_AddListenerForCode status=cleaned name=CKeyBindingListenerMgr::AddListenerForCode subsys=client_entities
extern "C" DECOMP_NOINLINE void CKeyBindingListenerMgr_AddListenerForCode(CKeyBindingListenerMgr* self, void* pListener, int nCode)
{
    KeyBindingListenerVec_t* pVec = &self->m_Buckets[nCode];
    int nCount = pVec->m_nSize;
    int idx = -1;
    for (int i = 0; i < nCount; ++i)
    {
        if (pVec->m_pElements[i] == pListener)
        {
            idx = i;
            break;
        }
    }
    if (idx == -1)
    {
        KeyBindingVec_EnsureCapacity(pVec, 1);
        pVec->m_pElements[nCount] = pListener;
    }
}

// @decomp va=0x1405c2b20 symbol=EmitSoundForLocalPlayerWithoutFalloff status=cleaned name=EmitSoundForLocalPlayerWithoutFalloff subsys=client_entities
extern "C" DECOMP_NOINLINE void EmitSoundForLocalPlayerWithoutFalloff(void* pUnused, const char* pszSound)
{
    (void)pUnused;
    if (!pszSound[0])
    {
        DevWarning_8ddb70(g_szEmitSoundEmptyFmt, "EmitSoundForLocalPlayerWithoutFalloff");
        return;
    }
    g_nSomEventType = 2;
    CSOM_AddEventToQueue(pszSound);
    CSOM_DispatchQueuedEvents(1);
}

// @decomp va=0x1405c5ed0 symbol=ClientEntityList_GetClientEntity status=cleaned name=ClientEntityList_GetClientEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void* ClientEntityList_GetClientEntity(u8* self, int entnum)
{
    CEntInfoAnim* pBase = reinterpret_cast<CEntInfoAnim*>(self - 0x280050);
    IClientUnknownEnt* pUnknown;
    if (entnum <= -2)
    {
        pUnknown = pBase[0x3ffe - entnum].m_pEntity;
    }
    else
    {
        if (entnum < 0)
            return nullptr;
        pUnknown = pBase[entnum].m_pEntity;
    }
    if (pUnknown)
    {
        return pUnknown->GetIClientEntity();
    }
    return nullptr;
}

// @decomp va=0x1405f84a0 symbol=C_BaseAnimating_ScriptGetAttachmentOrigin_ViewModelNoFOVAdjust status=cleaned name=C_BaseAnimating::ScriptGetAttachmentOrigin_ViewModelNoFOVAdjust subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* C_BaseAnimating_ScriptGetAttachmentOrigin_ViewModelNoFOVAdjust(C_BaseEntityAnim* self, Vector* pOut, int nAttachment)
{
    *pOut = g_vecZeroAnim;
    if (!self->IsViewModel())
    {
        int nIdx = self->m_nEntIndex;
        DevWarning_8ddb70("Entity %s(%d) is not a viewmodel entity", C_BaseEntity_GetClassName(self), nIdx);
        return pOut;
    }
    bool bOldAdjust = self->m_bAdjustViewModelFOV;
    self->m_bAdjustViewModelFOV = false;
    if (!self->GetAttachment(nAttachment, pOut))
    {
        DevWarning_8ddb70("Invalid attachment index %d", nAttachment);
    }
    self->m_bAdjustViewModelFOV = bOldAdjust;
    return pOut;
}

// @decomp va=0x140633a80 symbol=CCascadeLightManager_LevelShutdownPreEntity status=cleaned name=CCascadeLightManager::LevelShutdownPreEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void CCascadeLightManager_LevelShutdownPreEntity(void* self)
{
    (void)self;
    g_pMaterialSystemAnim->RemoveRestoreFunc(reinterpret_cast<void*>(&CascadeLight_OnRestore));
    g_pMaterialSystemAnim->RemoveModeChangeCallBack(reinterpret_cast<void*>(&CascadeLight_OnRestore));
}

// @decomp va=0x1406bdb10 symbol=IPredictionSystem_Client_ScalarDeletingDtor status=cleaned name=IPredictionSystem_Client::`scalar deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* IPredictionSystem_Client_ScalarDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IPredictionSystemVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x28);
    }
    return self;
}

// @decomp va=0x1406bddd0 symbol=IInput_VectorDeletingDtor status=cleaned name=IInput::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* IInput_VectorDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IInputVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x08);
    }
    return self;
}

// @decomp va=0x1406d9980 symbol=C_TriggerMultipleClientSide_Script_IsTouching status=cleaned name=C_TriggerMultipleClientSide::Script_IsTouching subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_TriggerMultipleClientSide_Script_IsTouching(C_BaseEntityAnim* self, C_BaseEntityAnim* pOther)
{
    if (!pOther)
    {
        DevWarning_8ddb70("C_TriggerMultipleClientSide::Script_IsTouching: invalid entity");
        return false;
    }
    u32 hOther = pOther->m_RefEHandle;
    return TriggerTouching_Find(self->m_TouchingEnts, &hOther) != -1;
}

// @decomp va=0x1406e8040 symbol=CRagdollEnumerator_VectorDeletingDtor status=cleaned name=CRagdollEnumerator::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* CRagdollEnumerator_VectorDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IPartitionEnumVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x1b60);
    }
    return self;
}

// @decomp va=0x1407165e0 symbol=IPrediction_VectorDeletingDtor status=cleaned name=IPrediction::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* IPrediction_VectorDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IPredictionVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x08);
    }
    return self;
}

// @decomp va=0x14072b640 symbol=IPanelMetaClassMgr_VectorDeletingDtor status=cleaned name=IPanelMetaClassMgr::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* IPanelMetaClassMgr_VectorDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IPanelMetaClassMgrVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x08);
    }
    return self;
}

// @decomp va=0x1407ba110 symbol=IForEachEnt_Client_ScalarDeletingDtor status=cleaned name=IForEachEnt_Client::`scalar deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* IForEachEnt_Client_ScalarDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IForEachEntVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x08);
    }
    return self;
}

// @decomp va=0x1408048f0 symbol=IGameMovement_Client_ScalarDeletingDtor status=cleaned name=IGameMovement_Client::`scalar deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* IGameMovement_Client_ScalarDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IGameMovementVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x08);
    }
    return self;
}

// @decomp va=0x1408049b0 symbol=C_PushAwayEnumerator_ScalarDeletingDtor status=cleaned name=C_PushAwayEnumerator::`scalar deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PushAwayEnumerator_ScalarDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IPartitionEnumVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x18);
    }
    return self;
}

// @decomp va=0x1408052e0 symbol=TitanAdder_Client_ScalarDeletingDtor status=cleaned name=TitanAdder_Client::`scalar deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* TitanAdder_Client_ScalarDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IForEachEntVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x48);
    }
    return self;
}

// @decomp va=0x14084be10 symbol=IEntityDataInstantiator_Client_VectorDeletingDtor status=cleaned name=IEntityDataInstantiator_Client::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* IEntityDataInstantiator_Client_VectorDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IEntityDataInstVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x08);
    }
    return self;
}

// @decomp va=0x14084f230 symbol=C_SimplePushableEntityEnum_VectorDeletingDtor status=cleaned name=C_SimplePushableEntityEnum::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_SimplePushableEntityEnum_VectorDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IPartitionEnumVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x810);
    }
    return self;
}

// @decomp va=0x14085d8d0 symbol=FindUseCandidates_PartitionEnumerator_Client_VectorDeletingDtor status=cleaned name=FindUseCandidates_PartitionEnumerator_Client::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* FindUseCandidates_PartitionEnumerator_Client_VectorDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IPartitionEnumVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x658);
    }
    return self;
}

// @decomp va=0x14087a9b0 symbol=C_PlayerWaypoint_WaypointFocusTracking_TrackPos status=cleaned name=C_PlayerWaypoint::WaypointFocusTracking_TrackPos subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PlayerWaypoint_WaypointFocusTracking_TrackPos(C_BaseEntityAnim* self, C_BaseEntityAnim* pEnt, int nTrackType, int nParam)
{
    if (!pEnt)
    {
        DevWarning_8ddb70("Null entity.");
        return;
    }
    if (static_cast<u32>(nTrackType - 1) >= 6u)
    {
        DevWarning_8ddb70("Invalid track type (needs to be vector type).");
        return;
    }
    self->m_hWaypointTrackEnt = pEnt->m_RefEHandle;
    self->m_nWaypointTrackType = nTrackType;
    self->m_nWaypointTrackParam = nParam;
    self->m_nWaypointTrackModel = (nTrackType == 2) ? pEnt->m_nModelIndex : 0;
}

// @decomp va=0x140880370 symbol=C_PrecacheRegister_LevelInitPreEntity status=cleaned name=C_PrecacheRegister::LevelInitPreEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PrecacheRegister_LevelInitPreEntity(void* self)
{
    (void)self;
    g_pResourcePrecacheMgr->RegisterPrecacheHandler(&g_PrecacheHandlerObj, 0, 0);
    Precache_InitTable();
    g_pMaterialSystemAnim->AddCacheResourceCallback(reinterpret_cast<void*>(&Precache_OnCacheResource));
}

// @decomp va=0x1408803b0 symbol=C_PrecacheRegister_LevelShutdownPostEntity status=cleaned name=C_PrecacheRegister::LevelShutdownPostEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PrecacheRegister_LevelShutdownPostEntity(void* self)
{
    (void)self;
    g_pResourcePrecacheMgr->UnregisterPrecacheHandler(&g_PrecacheHandlerObj);
}

// @decomp va=0x140880df0 symbol=C_PropData_LevelInitPreEntity status=cleaned name=C_PropData::LevelInitPreEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PropData_LevelInitPreEntity(C_PropData* self)
{
    if (!self->m_bInitialized)
    {
        self->m_bInitialized = true;
        for (int i = 0; i < 15; ++i)
        {
            g_PropDataTable[i].m_nIndexA = reinterpret_cast<IModelInfoPropData*>(g_ModelInfoPropDataObj)->FindOrLoadModel(g_PropDataTable[i].m_pszModelA, true);
            g_PropDataTable[i].m_nIndexB = reinterpret_cast<IModelInfoPropData*>(g_ModelInfoPropDataObj)->FindOrLoadModel(g_PropDataTable[i].m_pszModelB, true);
        }
    }
    g_nPropDataResetId = -1;
    PropDataDict_Clear(self->m_Dict);
    C_PropData_ParseFile(self);
}

// @decomp va=0x1408af370 symbol=C_FlaggedEntitiesEnum_VectorDeletingDtor status=cleaned name=C_FlaggedEntitiesEnum::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_FlaggedEntitiesEnum_VectorDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IPartitionEnumVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x28);
    }
    return self;
}

// @decomp va=0x1408af3a0 symbol=C_FlaggedEntitiesEnum_EnumEntity status=cleaned name=C_FlaggedEntitiesEnum::EnumEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int C_FlaggedEntitiesEnum_EnumEntity(C_FlaggedEntitiesEnum* self, C_BaseEntityAnim* pHandleEntity)
{
    u32 hEnt = pHandleEntity->m_RefEHandle;
    IClientUnknownEnt* pUnknown = reinterpret_cast<IClientEntityListQuery*>(g_ClientEntityListQueryObj)->GetClientUnknownFromHandleAlt(&hEnt);
    if (pUnknown)
    {
        C_BaseEntityAnim* pEnt = reinterpret_cast<C_BaseEntityAnim*>(pUnknown->GetBaseEntity());
        if (pEnt)
        {
            if (self->m_nFlagMask && !(pEnt->m_nFlags & self->m_nFlagMask))
                return 0;
            if (self->m_nCount >= self->m_nListMax)
            {
                DevWarning_8ddb70(g_szFlaggedEnumOverflowFmt, self->m_pszDebugName, self->m_nListMax);
                return 1;
            }
            self->m_pList[self->m_nCount] = pEnt;
            self->m_nCount++;
        }
    }
    return 0;
}

// @decomp va=0x1408b86d0 symbol=VisibleEntsInCone_PartitionEnumerator_Client_ScalarDeletingDtor status=cleaned name=VisibleEntsInCone_PartitionEnumerator_Client::`scalar deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* VisibleEntsInCone_PartitionEnumerator_Client_ScalarDeletingDtor(GenericVTableObj* self, u32 flags)
{
    self->vftable = &g_IPartitionEnumVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0xa18);
    }
    return self;
}

// @decomp va=0x14090c2e0 symbol=CVoiceStatus_VectorDeletingDtor status=cleaned name=CVoiceStatus::`vector deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* CVoiceStatus_VectorDeletingDtor(GenericVTableObj* self, u32 flags)
{
    g_pVoiceStatusSingleton = nullptr;
    self->vftable = &g_CVoiceStatusVftable;
    if (flags & 1)
    {
        operator_delete_sized(self, 0x20);
    }
    return self;
}
