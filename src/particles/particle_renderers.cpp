// Particle Renderers, Operator Definitions, Physics & Entity Helpers
// Source Engine particles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include "vscript/script_diagnostics.h"
#include "mathlib/vector.h"

#define VSLOT1(n) virtual void _v##n() = 0;
#define VSLOT5(n) VSLOT1(n##_0) VSLOT1(n##_1) VSLOT1(n##_2) VSLOT1(n##_3) VSLOT1(n##_4)
#define VSLOT10(n) VSLOT5(n##a) VSLOT5(n##b)
#define VSLOT50(n) VSLOT10(n##0) VSLOT10(n##1) VSLOT10(n##2) VSLOT10(n##3) VSLOT10(n##4)
#define VSLOT100(n) VSLOT50(n##a) VSLOT50(n##b)

struct SOpCopy52 { u8 m_data[0x34]; };
struct SOpTarget70_52 { u8 _pad00[0x70]; SOpCopy52 m_data; };

struct SOpCopy16 { u8 m_data[0x10]; };
struct SOpFields16U7B1
{
    SOpCopy16 m_head;
    u32 f0, f1, f2, f3, f4, f5, f6;
    u8 b7;
};
struct SOpTarget70_16U7B1
{
    u8 _pad00[0x70];
    SOpCopy16 m_head;
    u32 f0, f1, f2, f3, f4, f5, f6;
    u8 b7;
};

struct SOpFieldsB2U8
{
    u8 b0, b1;
    u16 _pad2;
    u32 f0, f1, f2, f3, f4, f5, f6, f7;
};
struct SOpTarget78_B2U8
{
    u8 _pad00[0x78];
    u8 b0, b1;
    u16 _pad2;
    u32 f0, f1, f2, f3, f4, f5, f6, f7;
};

struct CSQWeakRefNode
{
    u8 _pad00[0x28];
    u32 m_nType;                 // +0x28
    u32 m_nPad;                  // +0x2c
    void* m_pVal;                // +0x30
};

struct CSQRefCountedObj
{
    void* m_vtable;              // +0x00
    u8 _pad08[0x08];
    CSQWeakRefNode* m_pWeakRef;  // +0x10
};

class IEngineMoveHelper
{
public:
    VSLOT10(a) VSLOT5(b)
    virtual void ReleaseHandle(void* pHandle) = 0; // +0x78
};

class ISaveRestoreIO
{
public:
    VSLOT10(a)
    virtual void WriteShort(const s16* pVal, s32 nCount) = 0;      // +0x50
    virtual void _v11() = 0;
    virtual void _v12() = 0;
    virtual s16 ReadShort() = 0;                                   // +0x68
};

class ISaveRestoreIOFull
{
public:
    virtual void _v00() = 0;
    virtual void _v01() = 0;
    virtual void ReadFields(void* pDst, void* pDesc) = 0;          // +0x10
    virtual void _v03() = 0;
    virtual void WriteFields(void* pSrc, void* pDesc) = 0;         // +0x20
    virtual void _v05() = 0;
    virtual void _v06() = 0;
    virtual void _v07() = 0;
    virtual void _v08() = 0;
    virtual void _v09() = 0;
    virtual void WriteShort(const s16* pVal, s32 nCount) = 0;      // +0x50
};

struct CGameMovementOwner
{
    void* m_vtable;              // +0x00
    u8 _pad08[0x470];
    void* m_pHandle;             // +0x478
};

struct CPhysSaveRestoreHandler
{
    u8 _pad00[0x108];
    u8 m_SaveData[0x10];         // +0x108
};

class IEntityNetworkNotify
{
public:
    virtual void OnFieldChanged(void* pField); // +0x00
};

class CPlayerEnt
{
public:
    VSLOT10(a0) VSLOT10(a1) VSLOT5(a2) VSLOT1(a3) VSLOT1(a4) VSLOT1(a5)
    virtual bool GetKeyValue(const char* pszKey, char* pBuf, s32 nMaxLen) = 0; // slot 28 = +0xe0
    VSLOT10(b0) VSLOT10(b1) VSLOT5(b2)
    virtual s32 LookupAttachment(const char* pszName) = 0;                     // slot 54 = +0x1b0
    VSLOT10(c0) VSLOT5(c1)
    virtual bool IsAliveCheck() = 0;                                           // slot 70 = +0x230
    VSLOT1(d0) VSLOT1(d1) VSLOT1(d2)
    virtual void* GetWeaponPtr() = 0;                                          // slot 74 = +0x250
    VSLOT10(e0) VSLOT5(e1) VSLOT1(e2) VSLOT1(e3) VSLOT1(e4)
    virtual bool IsPlayer() = 0;                                               // slot 93 = +0x2e8
    VSLOT10(f0) VSLOT10(f1) VSLOT10(f2) VSLOT10(f3) VSLOT5(f4) VSLOT1(f5) VSLOT1(f6) VSLOT1(f7)
    virtual s32 GetCompareMode() = 0;                                          // slot 142 = +0x470
    VSLOT100(g0) VSLOT50(g1) VSLOT1(g2)
    virtual void OnFinishB46D30() = 0;                                         // slot 294 = +0x930
    VSLOT50(h0) VSLOT10(h1) VSLOT10(h2)
    virtual void OnSlotCleared(u8* pSlot) = 0;                                 // slot 365 = +0xb68

    u8 _pad08[0x50];
    u16 m_nEdictIdx;             // +0x58
    u8 _pad5a[0x84];
    s16 m_nModelIndex;           // +0xde
    u8 _padE0[0x248];
    u8 m_CollisionProp[0x28];    // +0x328
    u32 m_nSolidFlags;           // +0x350
    u8 _pad354[0x64];
    class IPhysMassObj* m_pPhysObj; // +0x3b8
    u8 _pad3c0[0x28];
    Vector m_vecVel3E8;          // +0x3e8
    u8 _pad3f4[0x16c];
    Vector m_vecPos560;          // +0x560
    u8 _pad56c[0x854];
    u8 m_bFlagDC0;               // +0xdc0
    u8 _padDC1[0x77];
    IEntityNetworkNotify* m_pNetNotifyE38; // +0xe38 (note: embedded vtable obj)
    u8 _padE40[0x70];
    u8 m_bStateEB0;              // +0xeb0
    u8 _padEB1[0x127];
    void* m_pStudioHdr;          // +0xfd8
    u8 _padFE0[0x70e];
    u8 m_bySlots16EE[16];        // +0x16ee
    u8 _pad16FE[0x86];
    s32 m_nMuzzleAttach1;        // +0x1784
    s32 m_nMuzzleAttach2;        // +0x1788
    u8 _pad178C[0x4304];
    IEntityNetworkNotify* m_pNetNotify5A90; // +0x5a90
    u8 _pad5A98[0x74];
    u32 m_nOffhandMask5B0C;      // +0x5b0c
    u8 _pad5B10[0x30];
    s32 m_iSettingsIndex;        // +0x5b40
    u8 _pad5B44[0x3c4];
    void* m_pField5F08;          // +0x5f08
    void** m_ppField5F10;        // +0x5f10
    u8 _pad5F18[0x475];
    u8 m_bState638D;             // +0x638d
    u8 _pad638E;
    u8 m_bDirty638F;             // +0x638f
    u8 _pad6390[0x118];
    u32 m_nFlags64A8;            // +0x64a8
    u8 _pad64AC[0x1b1];
    u8 m_bState665D;             // +0x665d
    u8 _pad665E[0x2b6];
    s32 m_nState6914;            // +0x6914
    u8 _pad6918[0x210];
    s32 m_nAmmoPool[8];          // +0x6b28
    u8 _pad6b48[0xd8];
    u64 m_nFlagMask6C20;         // +0x6c20
    u8 _pad6c28[0xec];
    u8 m_bFlag6D14;              // +0x6d14
    u8 _pad6d15[0x0f];
    u8 m_bFlag6D24;              // +0x6d24
    u8 _pad6d25[0x1bb];
    s32 m_nState6EE0;            // +0x6ee0
};

struct CEntityFieldNotifyEB0
{
    u8 _pad00[0xe38];
    IEntityNetworkNotify m_Notify; // +0xe38
    u8 _padE40[0x70];
    u8 m_bValEB0;                  // +0xeb0
};

struct CEntityFieldNotify6EE0
{
    u8 _pad00[0x6ec0];
    IEntityNetworkNotify m_Notify; // +0x6ec0
    u8 _pad6EC8[0x18];
    s32 m_nVal6EE0;                // +0x6ee0
};

struct CEntityFieldNotify5B0C
{
    u8 _pad00[0x5a90];
    IEntityNetworkNotify m_Notify; // +0x5a90
    u8 _pad5A98[0x74];
    u32 m_nVal5B0C;                // +0x5b0c
};

class IPhysMassObj
{
public:
    VSLOT10(a0) VSLOT10(a1) VSLOT5(a2) VSLOT1(a3)
    virtual f32 GetMass() = 0; // slot 26 = +0xd0
};

class IModelInfoPart
{
public:
    virtual void _v00() = 0;
    virtual void* GetModel(s32 nModelIndex) = 0; // +0x08
};

struct CStudioHdrWrap
{
    void* _f00;
    void* m_pStudio;             // +0x08
};

struct CAnimatingModelEnt
{
    u8 _pad00[0xde];
    s16 m_nModelIndex;           // +0xde
    u8 _padE0[0xef8];
    CStudioHdrWrap* m_pStudioHdr; // +0xfd8
};

struct CAI_SettingsEntryPart
{
    u8 _pad00[0xae0];
    f32 m_flValAE0;              // +0xae0
    u32 _padAE4;
    f32 m_flValAE8;              // +0xae8
    u8 _padAEC[0x5f0];
    s32 m_nField10DC;            // +0x10dc
    u8 _pad10E0[0x802];
    u8 m_bFlag18E2;              // +0x18e2
    u8 _pad18E3[0x52d];
};
static_assert(sizeof(CAI_SettingsEntryPart) == 0x1e10, "CAI_SettingsEntryPart size mismatch");

class IEngineServerPart
{
public:
    VSLOT100(a) VSLOT10(b0) VSLOT10(b1) VSLOT10(b2) VSLOT10(b3) VSLOT5(c) VSLOT1(d0)
    virtual void NotifyPlayerEvent(u16 nEdictIdx) = 0;                   // slot 146 = +0x490
    virtual void NotifyPlayerEventPtr(void* pArg, u16 nEdictIdx) = 0;    // slot 147 = +0x498
};

struct CParticleCmdEntry
{
    void (*m_pfn)(u32, u32, u32, u8); // +0x00
    u32 m_nArg0;                      // +0x08
    u32 m_nArg1;                      // +0x0c
    u32 m_nArg2;                      // +0x10
    u8 m_byArg3;                      // +0x14
};

struct CParticleCmdQueue
{
    u8 _pad00[0x08];
    u8* m_pBuffer;               // +0x08
    u32 _pad10;
    u32 m_nReadOffset;           // +0x14
};

struct CTraceFilterGameMoveObj
{
    u8 _pad00[0xd0];
    void* m_pMoveOwner;          // +0xd0
};

struct CPhysWorldState
{
    u8 _pad00[0x10];
    void* m_pActiveWorld;        // +0x10
};

struct CPhysBodyLink
{
    void* m_pWorld;              // +0x00
    u8 _pad08[0x38];
    s32 m_nActiveCount;          // +0x40
    u32 _pad44;
    s32 m_nRefLock;              // +0x48
};

struct CPhysObjWrap
{
    u8 _pad00[0x08];
    CPhysBodyLink* m_pBody;      // +0x08
};

struct CPhysTunnelEnt
{
    u8 _pad00[0x3a4];
    s32 m_nType3A4;              // +0x3a4
    u8 _pad3a8[0x10];
    CPhysObjWrap* m_pPhysObj;    // +0x3b8
};

struct CTraceFilterPhysTunnelObj
{
    u8 _pad00[0x10];
    void* m_pPassEnt;            // +0x10
    void* m_pGroupInfo;          // +0x18
    u32 m_nCollisionGroup;       // +0x20
};

struct CPhysWakeBody
{
    CPhysBodyLink* m_pWorld;     // +0x00
    u8 _pad08[0x38];
    u32 m_nFlags;                // +0x40
    u8 _pad44[0xa8];
    f32 m_flWakeTimer;           // +0xec
};

struct CParticleHashKey
{
    u8 _pad00[0x08];
    u32 m_nKey0;                 // +0x08
    u32 m_nKey1;                 // +0x0c
    u32 m_nKey2;                 // +0x10
};

struct CParticleHashNode
{
    u8 _pad00[0x08];
    CParticleHashKey* m_pKey;    // +0x08
    u8 _pad10[0x60];
    CParticleHashNode* m_pNext;  // +0x70
};

struct CParticleHashTable
{
    CParticleHashNode** m_ppBuckets; // +0x00
    u8 _pad08[0x74];
    s32 m_nBucketMask;               // +0x7c
};

extern "C" {
extern void* g_pTEParticleVTable;
extern void* g_pIGameMovementVTable;
extern void* g_pCGameMovementVTable;
extern void* g_pIEntityDataInstVTable;
extern void* g_pTraceFilterVTable;
extern void* g_pPhysSaveMgrVTable;
extern void* g_pPartitionEnumVTable;
extern void* g_pSQRefCountedVTable;
extern IEngineMoveHelper* g_pEngineMoveHelper;
extern s16 g_PhysSaveVersion;
extern u8 g_PhysSaveDataDesc[16];
extern IEngineServerPart* g_pEngineServer;
extern CAI_SettingsEntryPart* g_pAISettingsTable;
extern IModelInfoPart* g_pModelInfo;
extern CPhysWorldState* g_pPhysWorldState;
extern u32 g_nGameStringPoolGen;
extern char g_szTargetBuf[256];
extern const char g_szEmptyStr[];
extern const char g_szPlayerStateErr[];
extern const char g_szEntNullErr[];
extern const char g_szEntNotPlayerErr[];

bool CPlayer_BaseCheck378(CPlayerEnt* pPlayer);
bool CPlayer_BaseCheck379(CPlayerEnt* pPlayer);
bool CPlayer_BaseCheck380(CPlayerEnt* pPlayer);
void CPlayer_OnCheckSuccess(CPlayerEnt* pPlayer, bool bFlag);
void CPlayer_OnCheck380Success(CPlayerEnt* pPlayer);
u64 CPlayer_LookupFlagBit(const char* pszName);
void CBaseEntity_PreFinishB46D30(CPlayerEnt* pEnt);
void CBaseEntity_MidFinishB46D30(CPlayerEnt* pEnt);
bool CBaseGrenade_ShouldEmitEvent(void* pGrenade);
void CBaseGrenade_EmitEvent(void* pGrenade, s32 nEvent, s32 nParam);
void CBaseGrenade_PostEvent294(void* pGrenade);
void CCollisionProperty_SetSolid(void* pCol, s32 nSolid);
void CCollisionProperty_SetSolidFlags(void* pCol, u32 nFlags);
void CStringPool_FreeAll(void* pPool);
void CGameStringPool_OnReset(void* pSelf);
void CGameStringPool_PostReset(void* pSelf);
void* CPlayer_Query5F08_A(void* pObj, void* pArg);
void* CPlayer_Query5F08_B(void* pObj, void* pArg);
void CWeapon_OnImpactHelper(void* pWeapon, void* a2, void* a3, void* a5, u32 a6);
u8 CPlayer_EvalState665D(CPlayerEnt* pPlayer);
bool CTraceFilter_ShouldHitMoveOwner(void* pMoveOwner, void* pEnt);
bool CTraceFilter_BaseShouldHit(CTraceFilterGameMoveObj* self, void* pEnt, u32 nMask);
void CBaseEntity_SetExtrapolatedPos(CPlayerEnt* pEnt, const Vector* pPos);
void CPlayer_ClearOffhandSlotInternal(void* pPlayer, u32 nSlot);
const char* CBaseEntity_GetDebugName(CPlayerEnt* pEnt);
void CBaseAnimating_LockStudioHdr(CAnimatingModelEnt* pEnt);
bool CTraceFilter_CheckPhysicsTunnel(CPhysTunnelEnt* pEnt, void* pPassEnt, void* pGroupInfo, u32 nContentsMask, u32 nColGroup);
void CPhysWakeBody_WakeInternal(CPhysWakeBody* pBody);
}

// @decomp va=0x140ae9d30 symbol=CParticleOpDef_Copy52 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy52(void* self, SOpTarget70_52* pDst, const SOpCopy52* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ae9230 symbol=CParticleOpDef_Copy16U7B1 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy16U7B1(void* self, SOpTarget70_16U7B1* pDst, const SOpFields16U7B1* pSrc)
{
    pDst->m_head = pSrc->m_head;
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
    pDst->f4 = pSrc->f4;
    pDst->f5 = pSrc->f5;
    pDst->f6 = pSrc->f6;
    pDst->b7 = pSrc->b7;
}

// @decomp va=0x140ac47d0 symbol=CParticleOpDef_CopyB2U8 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyB2U8(void* self, SOpTarget78_B2U8* pDst, const SOpFieldsB2U8* pSrc)
{
    pDst->b0 = pSrc->b0;
    pDst->b1 = pSrc->b1;
    pDst->f0 = pSrc->f0;
    pDst->f1 = pSrc->f1;
    pDst->f2 = pSrc->f2;
    pDst->f3 = pSrc->f3;
    pDst->f4 = pSrc->f4;
    pDst->f5 = pSrc->f5;
    pDst->f6 = pSrc->f6;
    pDst->f7 = pSrc->f7;
}

// @decomp va=0x140b80460 symbol=CTEScriptParticleSystem_Delete status=cleaned name=CTEScriptParticleSystem::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void* CTEScriptParticleSystem_Delete(void** self, u32 nFlags)
{
    *self = &g_pTEParticleVTable;
    if (nFlags & 1)
        operator_delete_sized(self, 0x40);
    return self;
}

// @decomp va=0x140b80870 symbol=CTEScriptParticleSystemOnEntity_Delete status=cleaned name=CTEScriptParticleSystemOnEntity::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void* CTEScriptParticleSystemOnEntity_Delete(void** self, u32 nFlags)
{
    *self = &g_pTEParticleVTable;
    if (nFlags & 1)
        operator_delete_sized(self, 0x30);
    return self;
}

// @decomp va=0x140b80df0 symbol=CTEScriptParticleSystemOnEntityWithPos_Delete status=cleaned name=CTEScriptParticleSystemOnEntityWithPos::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void* CTEScriptParticleSystemOnEntityWithPos_Delete(void** self, u32 nFlags)
{
    *self = &g_pTEParticleVTable;
    if (nFlags & 1)
        operator_delete_sized(self, 0x48);
    return self;
}

// @decomp va=0x140b88db0 symbol=IGameMovement_Delete status=cleaned name=IGameMovement::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* IGameMovement_Delete(void** self, u32 nFlags)
{
    *self = &g_pIGameMovementVTable;
    if (nFlags & 1)
        operator_delete_sized(self, 0x08);
    return self;
}

// @decomp va=0x140bcbf40 symbol=IEntityDataInstantiator_Delete status=cleaned name=IEntityDataInstantiator::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* IEntityDataInstantiator_Delete(void** self, u32 nFlags)
{
    *self = &g_pIEntityDataInstVTable;
    if (nFlags & 1)
        operator_delete_sized(self, 0x08);
    return self;
}

// @decomp va=0x140bcf640 symbol=JustThisEntityTraceFilter_Delete status=cleaned name=JustThisEntityTraceFilter::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* JustThisEntityTraceFilter_Delete(void** self, u32 nFlags)
{
    *self = &g_pTraceFilterVTable;
    if (nFlags & 1)
        operator_delete_sized(self, 0x18);
    return self;
}

// @decomp va=0x140bd4300 symbol=IPhysSaveRestoreManager_Delete status=cleaned name=IPhysSaveRestoreManager::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* IPhysSaveRestoreManager_Delete(void** self, u32 nFlags)
{
    *self = &g_pPhysSaveMgrVTable;
    if (nFlags & 1)
        operator_delete_sized(self, 0x08);
    return self;
}

// @decomp va=0x140be7360 symbol=FindOrdanceNearBy_Delete status=cleaned name=FindOrdanceNearBy_PartitionEnumerator::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* FindOrdanceNearBy_Delete(void** self, u32 nFlags)
{
    *self = &g_pPartitionEnumVTable;
    if (nFlags & 1)
        operator_delete_sized(self, 0x238);
    return self;
}

// @decomp va=0x140b1d150 symbol=SQRefCounted_Delete status=cleaned name=SQRefCounted::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* SQRefCounted_Delete(CSQRefCountedObj* self, u32 nFlags)
{
    self->m_vtable = &g_pSQRefCountedVTable;
    if (self->m_pWeakRef)
    {
        self->m_pWeakRef->m_nType = 0x1000001u;
        self->m_pWeakRef->m_nPad = 0;
        self->m_pWeakRef->m_pVal = nullptr;
    }
    if (nFlags & 1)
        operator_delete_sized(self, 0x28);
    return self;
}

// @decomp va=0x140b2b810 symbol=SQWeakRef_Delete status=cleaned name=SQWeakRef::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* SQWeakRef_Delete(CSQRefCountedObj* self, u32 nFlags)
{
    self->m_vtable = &g_pSQRefCountedVTable;
    if (self->m_pWeakRef)
    {
        self->m_pWeakRef->m_nType = 0x1000001u;
        self->m_pWeakRef->m_nPad = 0;
        self->m_pWeakRef->m_pVal = nullptr;
    }
    if (nFlags & 1)
        operator_delete_sized(self, 0x38);
    return self;
}

// @decomp va=0x140b2ee30 symbol=SQString_Delete status=cleaned name=SQString::ScalarDeletingDtor subsys=particles
extern "C" DECOMP_NOINLINE void* SQString_Delete(CSQRefCountedObj* self, u32 nFlags)
{
    self->m_vtable = &g_pSQRefCountedVTable;
    if (self->m_pWeakRef)
    {
        self->m_pWeakRef->m_nType = 0x1000001u;
        self->m_pWeakRef->m_nPad = 0;
        self->m_pWeakRef->m_pVal = nullptr;
    }
    if (nFlags & 1)
        operator_delete_sized(self, 0x48);
    return self;
}

// @decomp va=0x140b8a2c0 symbol=CGameMovement_Delete status=cleaned name=CGameMovement::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* CGameMovement_Delete(CGameMovementOwner* self, u32 nFlags)
{
    self->m_vtable = &g_pCGameMovementVTable;
    if (g_pEngineMoveHelper)
        g_pEngineMoveHelper->ReleaseHandle(self->m_pHandle);
    self->m_vtable = &g_pIGameMovementVTable;
    if (nFlags & 1)
        operator_delete_sized(self, 0x630);
    return self;
}

// @decomp va=0x140bd4760 symbol=CPhysSaveRestoreBlockHandler_Save status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void CPhysSaveRestoreBlockHandler_Save(CPhysSaveRestoreHandler* self, ISaveRestoreIOFull* pSave)
{
    pSave->WriteShort(&g_PhysSaveVersion, 1);
    pSave->WriteFields(self->m_SaveData, g_PhysSaveDataDesc);
}

// @decomp va=0x140bb6580 symbol=CPlayer_ValidateArgIsPlayer status=cleaned name=CPlayer::ValidateArgIsPlayer subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_ValidateArgIsPlayer(CPlayerEnt* pEnt)
{
    if (!pEnt || !pEnt->IsPlayer())
        DevWarning_8ddb70("First argument is not a player");
}

// @decomp va=0x140bb65b0 symbol=CPlayer_NotifyPlayerEvent status=cleaned name=CPlayer::NotifyPlayerEvent subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_NotifyPlayerEvent(CPlayerEnt* pEnt)
{
    if (!pEnt || !pEnt->IsPlayer())
    {
        DevWarning_8ddb70("First argument is not a player");
        return;
    }
    g_pEngineServer->NotifyPlayerEvent(pEnt->m_nEdictIdx);
}

// @decomp va=0x140bb6600 symbol=CPlayer_NotifyPlayerEventPtr status=cleaned name=CPlayer::NotifyPlayerEventPtr subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_NotifyPlayerEventPtr(void* pArg, CPlayerEnt* pEnt)
{
    if (!pEnt || !pEnt->IsPlayer())
    {
        DevWarning_8ddb70("First argument is not a player");
        return;
    }
    g_pEngineServer->NotifyPlayerEventPtr(pArg, pEnt->m_nEdictIdx);
}

// @decomp va=0x140be85b0 symbol=CPlayer_AmmoPoolGetCount status=cleaned name=CPlayer::AmmoPool_GetCount subsys=particles
extern "C" DECOMP_NOINLINE s32 CPlayer_AmmoPoolGetCount(const CPlayerEnt* self, s32 nPoolType)
{
    if ((u32)nPoolType >= 8u)
    {
        DevWarning_8ddb70("AmmoPool_GetCount: Invalid ammo pool type %d", nPoolType);
        return 0;
    }
    return self->m_nAmmoPool[nPoolType];
}

// @decomp va=0x140bf29f0 symbol=CPlayer_CheckState378 status=cleaned name=CPlayer::vfunc_378 subsys=particles
extern "C" DECOMP_NOINLINE bool CPlayer_CheckState378(CPlayerEnt* self)
{
    if (!CPlayer_BaseCheck378(self))
        return false;
    CPlayer_OnCheckSuccess(self, true);
    return true;
}

// @decomp va=0x140bf2a20 symbol=CPlayer_CheckState379 status=cleaned name=CPlayer::vfunc_379 subsys=particles
extern "C" DECOMP_NOINLINE bool CPlayer_CheckState379(CPlayerEnt* self)
{
    if (!CPlayer_BaseCheck379(self))
        return false;
    CPlayer_OnCheckSuccess(self, true);
    return true;
}

// @decomp va=0x140bf2a50 symbol=CPlayer_CheckState380 status=cleaned name=CPlayer::vfunc_380 subsys=particles
extern "C" DECOMP_NOINLINE bool CPlayer_CheckState380(CPlayerEnt* self)
{
    if (!CPlayer_BaseCheck380(self))
        return false;
    CPlayer_OnCheck380Success(self);
    return true;
}

// @decomp va=0x140bfea10 symbol=CPlayer_HasFlagByName_140BFEA10 status=cleaned name=CPlayer::HasFlagByName subsys=particles
extern "C" DECOMP_NOINLINE bool CPlayer_HasFlagByName_140BFEA10(const CPlayerEnt* self, const char* pszFlagName)
{
    u64 nBit = CPlayer_LookupFlagBit(pszFlagName);
    if (!nBit)
        return false;
    return (self->m_nFlagMask6C20 & nBit) != 0;
}

// @decomp va=0x140b46d30 symbol=CBaseEntity_ResetAndFinish status=cleaned name=CBaseEntity::ResetAndFinish subsys=particles
extern "C" DECOMP_NOINLINE void CBaseEntity_ResetAndFinish(CPlayerEnt* self)
{
    CBaseEntity_PreFinishB46D30(self);
    CBaseEntity_MidFinishB46D30(self);
    self->OnFinishB46D30();
}

// @decomp va=0x140bbeab0 symbol=CGameStringPool_Reset status=cleaned name=CGameStringPool::vfunc_7 subsys=particles
extern "C" DECOMP_NOINLINE void CGameStringPool_Reset(u8* self)
{
    CStringPool_FreeAll(self + 8);
    CGameStringPool_OnReset(self);
    ++g_nGameStringPoolGen;
    CGameStringPool_PostReset(self);
}

// @decomp va=0x140b3d690 symbol=CAI_Settings_CheckAliveAndType9Or10 status=cleaned name=CAI_Actor::CheckAliveAndType9Or10 subsys=particles
extern "C" DECOMP_NOINLINE bool CAI_Settings_CheckAliveAndType9Or10(CPlayerEnt* self)
{
    if (!self->IsAliveCheck())
        return false;
    return (u32)(g_pAISettingsTable[self->m_iSettingsIndex].m_nField10DC - 9) <= 1u;
}

// @decomp va=0x140b3d960 symbol=CAI_Settings_GetCompareThreshold status=cleaned name=CAI_Actor::GetCompareThreshold subsys=particles
extern "C" DECOMP_NOINLINE s32 CAI_Settings_GetCompareThreshold(const CPlayerEnt* self, CPlayerEnt* pOther)
{
    const CAI_SettingsEntryPart* pSettings = &g_pAISettingsTable[self->m_iSettingsIndex];
    if (pOther->GetCompareMode() == 1)
        return (s32)pSettings->m_flValAE8;
    return (s32)pSettings->m_flValAE0;
}

// @decomp va=0x140bf26c0 symbol=CPlayer_Query5F08A status=cleaned name=CPlayer::Query5F08A subsys=particles
extern "C" DECOMP_NOINLINE void** CPlayer_Query5F08A(const CPlayerEnt* self, void** pOut)
{
    *pOut = CPlayer_Query5F08_A(self->m_pField5F08, *self->m_ppField5F10);
    return pOut;
}

// @decomp va=0x140bf26f0 symbol=CPlayer_Query5F08B status=cleaned name=CPlayer::Query5F08B subsys=particles
extern "C" DECOMP_NOINLINE void** CPlayer_Query5F08B(const CPlayerEnt* self, void** pOut)
{
    *pOut = CPlayer_Query5F08_B(self->m_pField5F08, *self->m_ppField5F10);
    return pOut;
}

// @decomp va=0x140b53680 symbol=CBaseCombatCharacter_ClearSlot16EE status=cleaned name=CBaseCombatCharacter::ClearSlot16EE subsys=particles
extern "C" DECOMP_NOINLINE void CBaseCombatCharacter_ClearSlot16EE(CPlayerEnt* self, s32 nSlot)
{
    u8* pSlot = &self->m_bySlots16EE[nSlot];
    if (*pSlot != 0xffu)
    {
        self->OnSlotCleared(pSlot);
        *pSlot = 0xffu;
    }
}

// @decomp va=0x140b466b0 symbol=CBaseEntity_SetNetStateEB0 status=cleaned name=CBaseEntity::SetNetStateEB0 subsys=particles
extern "C" DECOMP_NOINLINE void CBaseEntity_SetNetStateEB0(CEntityFieldNotifyEB0* self, u8 byVal)
{
    u8* pVal = &self->m_bValEB0;
    if (*pVal != byVal)
    {
        reinterpret_cast<IEntityNetworkNotify*>(pVal - 0x78)->OnFieldChanged(pVal);
        *pVal = byVal;
    }
}

// @decomp va=0x140b58940 symbol=CBaseEntity_ForwardWeaponCall status=cleaned name=CBaseEntity::ForwardWeaponCall subsys=particles
extern "C" DECOMP_NOINLINE void CBaseEntity_ForwardWeaponCall(
    void* self, void* a2, void* a3, CPlayerEnt* pEnt, void* a5, u32 a6)
{
    void* pWeapon = pEnt->GetWeaponPtr();
    if (pWeapon)
        CWeapon_OnImpactHelper(pWeapon, a2, a3, a5, a6);
}

// @decomp va=0x140bf49e0 symbol=CPlayer_UpdateState638D status=cleaned name=CPlayer::UpdateState638D subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_UpdateState638D(CPlayerEnt* self)
{
    self->m_bState665D = CPlayer_EvalState665D(self);
    u8 bNew = (self->m_bFlag6D14 || self->m_bFlag6D24) ? 1u : 0u;
    if (self->m_bState638D != bNew)
    {
        self->m_bState638D = bNew;
        self->m_bDirty638F = 1;
    }
}

// @decomp va=0x140b8a260 symbol=CTraceFilterGameMovement_ShouldHit status=cleaned name=CTraceFilterGameMovement::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE bool CTraceFilterGameMovement_ShouldHit(CTraceFilterGameMoveObj* self, void* pEnt, u32 nMask)
{
    if (pEnt && !CTraceFilter_ShouldHitMoveOwner(self->m_pMoveOwner, pEnt))
        return false;
    return CTraceFilter_BaseShouldHit(self, pEnt, nMask);
}

// @decomp va=0x140bcdb30 symbol=CBaseEntity_ExtrapolatePos status=cleaned name=CBaseEntity::ExtrapolatePos subsys=particles
extern "C" DECOMP_NOINLINE void CBaseEntity_ExtrapolatePos(CPlayerEnt* self, f32 flDt)
{
    Vector vecPos;
    vecPos.x = self->m_vecVel3E8.x * flDt + self->m_vecPos560.x;
    vecPos.y = self->m_vecVel3E8.y * flDt + self->m_vecPos560.y;
    vecPos.z = self->m_vecVel3E8.z * flDt + self->m_vecPos560.z;
    CBaseEntity_SetExtrapolatedPos(self, &vecPos);
}

// @decomp va=0x140bfd2e0 symbol=CPlayer_CheckState2AndDC0 status=cleaned name=CPlayer::CheckState2AndDC0 subsys=particles
extern "C" DECOMP_NOINLINE bool CPlayer_CheckState2AndDC0(CPlayerEnt* pEnt)
{
    if (!pEnt)
    {
        DevWarning_8ddb70(g_szEntNullErr);
        return false;
    }
    if (!pEnt->IsPlayer())
    {
        DevWarning_8ddb70(g_szEntNotPlayerErr);
        return false;
    }
    if (pEnt->m_nState6914 != 2)
        return false;
    return pEnt->m_bFlagDC0 != 0;
}

// @decomp va=0x140bf5430 symbol=CPlayer_ScriptWeaponClearOffhand status=cleaned name=CPlayer::vfunc_335 subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_ScriptWeaponClearOffhand(CEntityFieldNotify5B0C* self, u32 nSlot)
{
    if (nSlot >= 3u)
    {
        DevWarning_8ddb70("%s: Invalid weapon slot specified: %d", "CPlayer::Script_Weapon_ClearOffhand", nSlot);
        return;
    }
    CPlayer_ClearOffhandSlotInternal(self, nSlot);
    self->m_Notify.OnFieldChanged(&self->m_nVal5B0C);
    self->m_nVal5B0C |= 0x3fu;
}

// @decomp va=0x140b5c340 symbol=CBaseEntity_GetTargetName status=cleaned name=CBaseEntity::GetTargetName subsys=particles
extern "C" DECOMP_NOINLINE const char* CBaseEntity_GetTargetName(CPlayerEnt* self)
{
    if (self->GetKeyValue("target", g_szTargetBuf, 0x100))
        return g_szTargetBuf;
    const char* pszName = CBaseEntity_GetDebugName(self);
    DevWarning_8ddb70("Entity %s has no target", pszName);
    return g_szEmptyStr;
}

// @decomp va=0x140bf4700 symbol=CPlayer_SetState6EE0 status=cleaned name=CPlayer::SetState6EE0 subsys=particles
extern "C" DECOMP_NOINLINE void CPlayer_SetState6EE0(CEntityFieldNotify6EE0* self, u32 nState)
{
    if (nState <= 8u)
    {
        s32* pVal = &self->m_nVal6EE0;
        if (*pVal != (s32)nState)
        {
            reinterpret_cast<IEntityNetworkNotify*>(reinterpret_cast<u8*>(pVal) - 0x20)->OnFieldChanged(pVal);
            *pVal = (s32)nState;
        }
        return;
    }
    DevWarning_8ddb70(g_szPlayerStateErr, nState, 9);
}
