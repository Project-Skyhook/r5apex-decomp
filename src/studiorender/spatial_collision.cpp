#include <intrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"

// ============================================================================
// Spatial partition, collision property, studio model, and anim layer structs
// ============================================================================

struct C_CollisionPropFull
{
    void** m_pVTable;                            // +0x00
    void* m_pOuter;                              // +0x08
    Vector m_vecMins;                            // +0x10
    Vector m_vecMaxs;                            // +0x1C
    u32 m_nSolidFlags;                           // +0x28
    u8 m_Pad2C[0x12];
    u16 m_hPartition;                            // +0x3E
};

struct C_EntityWithKeyValue
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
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
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual bool GetKeyValue(const char* pKey, char* pOut, s32 nMaxLen) = 0; // +0xF0 (slot 30)
};

struct C_GlobalVarsSpatial
{
    u8 m_Pad0[0x10];
    f32 m_flCurTime;                             // +0x10
};

struct C_EntityClientSide
{
    u8 m_Pad0[0x140];
    Vector m_vecAbsOrigin;                       // +0x140
    u8 m_Pad14C[0x16C];
    f32 m_flPrevA0;                              // +0x2B8
    f32 m_flPrevB0;                              // +0x2BC
    f32 m_flPrevA1;                              // +0x2C0
    f32 m_flPrevB1;                              // +0x2C4
    f32 m_flPrevA2;                              // +0x2C8
    f32 m_flPrevB2;                              // +0x2CC
    f32 m_flBlendA0;                             // +0x2D0
    f32 m_flBlendB0;                             // +0x2D4
    f32 m_flBlendA1;                             // +0x2D8
    f32 m_flBlendB1;                             // +0x2DC
    f32 m_flBlendA2;                             // +0x2E0
    f32 m_flBlendB2;                             // +0x2E4
    f32 m_flBlendDecay;                          // +0x2E8
    u8 m_Pad2EC[0x34];
    f32 m_flBlendAux;                            // +0x320
    u8 m_Pad324[0x5C];
    u8 m_bBlendDirty;                            // +0x380
    u8 m_Pad381[0x0B];
    u8 m_bOverrideFlag;                          // +0x38C
    u8 m_Pad38D[0x193];
    u8 m_bClientSide;                            // +0x520
    u8 m_Pad521[0x2DB];
    u8 m_bPredicted;                             // +0x7FC
    u8 m_Pad7FD[0xF27];
    s32 m_nWeaponHolsterState;                   // +0x1724
    f32 m_flWeaponEnableTime;                    // +0x1728
    u8 m_bSlowHolster;                           // +0x172C
};

struct C_StudioModelDesc
{
    u8 m_Pad0[0xE4];
    s32 m_nNumBones;                             // +0xE4
};

struct C_StudioHdrHolder
{
    void* m_pReserved;
    C_StudioModelDesc* m_pModelDesc;             // +0x08
};

struct IRenderableGetModel
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void* GetModel() = 0;                // +0x58 (slot 11)
};

struct C_BaseAnimatingStudio
{
    u8 m_Pad0[0x10];
    IRenderableGetModel* m_pRenderable;          // +0x10
    u8 m_Pad18[0xF14];
    s32 m_nSequence;                             // +0xF2C
    u8 m_PadF30[0x1B0];
    C_StudioHdrHolder* m_pStudioHdr;             // +0x10E0
};

struct C_AnimLayerFloatOwner;

struct C_AnimLayerFloatSlot
{
    u64 m_nReserved;
    C_AnimLayerFloatOwner* m_pOwner;             // +0x08
    s32 m_nLayerIndex;                           // +0x10
    u32 m_nPad14;
};

struct C_AnimLayerFloatOwner
{
    u8 m_Pad0[0xA8];
    s16 m_nCurSeq;                               // +0xA8
    u8 m_PadAA[0xE3E];
    u8 m_bSuppressInvalidate;                    // +0xEE8
    u8 m_PadEE9[0x41F];
    C_AnimLayerFloatSlot m_Layers[8];            // +0x1308
    u8 m_Pad13C8[0xD4];
    s32 m_nLayerSeq[9];                          // +0x149C
    s32 m_nLayerOrder[9];                        // +0x14C0
    u8 m_Pad14E4[0x48];
    f32 m_flParamA[9];                           // +0x152C
    f32 m_flParamB[9];                           // +0x1550
    f32 m_flParamC[9];                           // +0x1574
    f32 m_flParamD[9];                           // +0x1598
};

struct IUniformRandomStream
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual f32 RandomFloat(f32 flMin, f32 flMax) = 0; // +0x10 (slot 2)
};

struct IEntityRenderHandleOps
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void* GetRenderOrigin() = 0;         // +0x40 (slot 8)
    virtual void* GetRenderAngles() = 0;         // +0x48 (slot 9)
    virtual void S0A() = 0; virtual void S0B() = 0; virtual void S0C() = 0; virtual void S0D() = 0;
    virtual void S0E() = 0; virtual void S0F() = 0; virtual void S10() = 0; virtual void S11() = 0;
    virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
    virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
    virtual void S1A() = 0; virtual void S1B() = 0; virtual void S1C() = 0; virtual void S1D() = 0;
    virtual void S1E() = 0; virtual void S1F() = 0; virtual void S20() = 0; virtual void S21() = 0;
    virtual void S22() = 0; virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0;
    virtual void S26() = 0; virtual void S27() = 0; virtual void S28() = 0; virtual void S29() = 0;
    virtual void S2A() = 0; virtual void S2B() = 0; virtual void S2C() = 0; virtual void S2D() = 0;
    virtual void S2E() = 0; virtual void S2F() = 0; virtual void S30() = 0; virtual void S31() = 0;
    virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0; virtual void S35() = 0;
    virtual void S36() = 0; virtual void S37() = 0; virtual void S38() = 0; virtual void S39() = 0;
    virtual void S3A() = 0; virtual void S3B() = 0; virtual void S3C() = 0; virtual void S3D() = 0;
    virtual void S3E() = 0; virtual void S3F() = 0;
    virtual void UpdateBounds() = 0;             // +0x200 (slot 64)
    u8 m_Pad08[0x770];
    void* m_pRenderHandle;                       // +0x778
};

#pragma pack(push, 4)
struct C_AnimStringTriple
{
    u32 m_nId;                                   // +0x00
    char m_szA[0x100];                           // +0x04
    char m_szB[0x100];                           // +0x104
    char m_szC[0x100];                           // +0x204
    u64 m_nTrailing;                             // +0x304
};
#pragma pack(pop)

extern "C"
{
    extern C_GlobalVarsSpatial* g_pSpatialGlobals;
    extern bool g_bSpatialInPrediction;
    extern Vector g_vecDefaultZero;
    extern u32 g_nSpatialDirtyIndices[0x4100];
    extern u16 g_nSpatialDirtyFlags[0x4100];
    extern u16 g_nSpatialDirtyCount;
    extern u64 g_nSpatialDirtyHead;
    extern u32 g_nSpatialDirtyTail;
    extern const char g_szClearOverrideErrA[];
    extern const char g_szClearOverrideErrB[];
    extern char g_szEntityTargetBuf[0x100];
    extern void* g_CollisionPropVTable[];
    extern u8 g_SpatialPartitionMgr[];
    extern IUniformRandomStream* g_pUniformRandomStream;

    extern void Spatial_MemFreeSized(void* pPtr, u64 nSize);
    extern void Spatial_RaiseError(const char* pFmt, ...);
    extern void C_CollisionProperty_CollisionToWorldSpace(C_CollisionPropFull* pThis, const Vector* pLocalPt, Vector* pOutWorld);
    extern void SpatialPartition_DestroyHandle(void* pMgr, u16 hPart);
    extern const char* C_BaseEntity_GetDebugName(C_EntityWithKeyValue* pThis);
    extern f32 Anim_EvalBlendCurve(f32 a, f32 b, f32 c);
    extern void Anim_ResetBlendTriple(f32 flVal, f32* pA, f32* pB, f32* pC);
    extern void Anim_LockStudioHdr(C_BaseAnimatingStudio* pThis);
    extern void Anim_InvalidateCache(void* pEnt, u32 nFlags);
    extern void Spatial_UpdateAbsOrigin(C_EntityClientSide* pThis);
    extern void Spatial_OnWeaponHolsterChanged(C_EntityClientSide* pThis, bool bImmediate);
    extern s32 Studio_LookupActivity(C_StudioHdrHolder* pHdr, const char* pszName);
    extern const char* BaseAnimating_GetSeqNameByIndex(C_BaseAnimatingStudio* pThis, s32 nSeq);
    extern void* RenderHandle_CreateOrUpdate(void* pEnt, void* pOrigin, void* pAngles);
    extern s32 Studio_LookupAttachment(C_StudioHdrHolder* pHdr, const char* pszName);
    extern void Anim_MemSetZero(void* pDst, s32 nVal, u64 nSize);
}

// ============================================================================
// C_CollisionProperty & spatial partition operations
// ============================================================================

// @decomp va=0x1407ef7e0 symbol=C_CollisionProperty_vfunc_36 status=cleaned name=C_CollisionProperty::vfunc_36 subsys=animation
extern "C" DECOMP_NOINLINE C_CollisionPropFull* C_CollisionProperty_vfunc_36(C_CollisionPropFull* pThis, u32 nFlags)
{
    pThis->m_pVTable = g_CollisionPropVTable;
    u16 hPart = pThis->m_hPartition;
    if (hPart != 0)
    {
        SpatialPartition_DestroyHandle(g_SpatialPartitionMgr, hPart);
        pThis->m_hPartition = 0;
    }
    if (nFlags & 1u)
    {
        Spatial_MemFreeSized(pThis, 0x80u);
    }
    return pThis;
}

// @decomp va=0x1407f0260 symbol=C_CollisionProperty_RandomPointInBounds status=cleaned name=C_CollisionProperty::RandomPointInBounds subsys=animation
extern "C" DECOMP_NOINLINE void C_CollisionProperty_RandomPointInBounds(C_CollisionPropFull* pThis, const Vector* pNormMins, const Vector* pNormMaxs, Vector* pOutWorld)
{
    f32 rx = g_pUniformRandomStream->RandomFloat(pNormMins->x, pNormMaxs->x);
    f32 ry = g_pUniformRandomStream->RandomFloat(pNormMins->y, pNormMaxs->y);
    f32 rz = g_pUniformRandomStream->RandomFloat(pNormMins->z, pNormMaxs->z);

    Vector vecLocal;
    vecLocal.x = pThis->m_vecMins.x + (pThis->m_vecMaxs.x - pThis->m_vecMins.x) * rx;
    vecLocal.y = pThis->m_vecMins.y + (pThis->m_vecMaxs.y - pThis->m_vecMins.y) * ry;
    vecLocal.z = pThis->m_vecMins.z + (pThis->m_vecMaxs.z - pThis->m_vecMins.z) * rz;

    C_CollisionProperty_CollisionToWorldSpace(pThis, &vecLocal, pOutWorld);
}

// @decomp va=0x1407ee480 symbol=C_DirtySpatialPartitionEntityList_LevelShutdownPostEntity status=cleaned name=C_DirtySpatialPartitionEntityList::LevelShutdownPostEntity subsys=animation
extern "C" DECOMP_NOINLINE void C_DirtySpatialPartitionEntityList_LevelShutdownPostEntity()
{
    volatile u16* pFlg = g_nSpatialDirtyFlags;
    g_nSpatialDirtyHead = 0;
    volatile u32* pIdx = g_nSpatialDirtyIndices;
    g_nSpatialDirtyTail = 0;
    for (u64 i = 0; i < 0x4100u; ++i)
    {
        *pIdx++ = 0xFFFFFFFFu;
        *pFlg++ = 0;
    }
    g_nSpatialDirtyCount = 0;
}

// ============================================================================
// Entity queries, blend curves, studio headers, and animation layer setters
// ============================================================================

// @decomp va=0x1407d6540 symbol=BaseEntity_GetTargetNameScript status=cleaned name=sub_1407d6540 subsys=animation
extern "C" DECOMP_NOINLINE const char* BaseEntity_GetTargetNameScript(C_EntityWithKeyValue* pThis)
{
    if (pThis->GetKeyValue("target", g_szEntityTargetBuf, 0x100))
    {
        return g_szEntityTargetBuf;
    }
    const char* pszName = C_BaseEntity_GetDebugName(pThis);
    Spatial_RaiseError("Entity %s has no target", pszName);
    return "";
}

// @decomp va=0x1407d9ad0 symbol=BaseEntity_ClearClientOverride status=cleaned name=sub_1407d9ad0 subsys=animation
extern "C" DECOMP_NOINLINE void BaseEntity_ClearClientOverride(C_EntityClientSide* pThis)
{
    if (!pThis)
    {
        Spatial_RaiseError("IsClientOnly called on a null entity.\n");
        Spatial_RaiseError(g_szClearOverrideErrA);
        return;
    }
    if (!pThis->m_bClientSide)
    {
        Spatial_RaiseError(g_szClearOverrideErrB);
        return;
    }
    pThis->m_bOverrideFlag = 0;
}

// @decomp va=0x1407d4ea0 symbol=BaseEntity_EvalBlendA status=cleaned name=sub_1407d4ea0 subsys=animation
extern "C" DECOMP_NOINLINE f32 BaseEntity_EvalBlendA(C_EntityClientSide* pThis)
{
    if (g_pSpatialGlobals->m_flCurTime > pThis->m_flPrevA2)
    {
        return Anim_EvalBlendCurve(pThis->m_flBlendA0, pThis->m_flBlendA1, pThis->m_flBlendA2);
    }
    return Anim_EvalBlendCurve(pThis->m_flPrevA0, pThis->m_flPrevA1, pThis->m_flPrevA2);
}

// @decomp va=0x1407d4ef0 symbol=BaseEntity_EvalBlendB status=cleaned name=sub_1407d4ef0 subsys=animation
extern "C" DECOMP_NOINLINE f32 BaseEntity_EvalBlendB(C_EntityClientSide* pThis)
{
    if (g_pSpatialGlobals->m_flCurTime > pThis->m_flPrevB2)
    {
        return Anim_EvalBlendCurve(pThis->m_flBlendB0, pThis->m_flBlendB1, pThis->m_flBlendB2);
    }
    return Anim_EvalBlendCurve(pThis->m_flPrevB0, pThis->m_flPrevB1, pThis->m_flPrevB2);
}

// @decomp va=0x1407d55a0 symbol=BaseEntity_ResetBlendGroupA status=cleaned name=sub_1407d55a0 subsys=animation
extern "C" DECOMP_NOINLINE void BaseEntity_ResetBlendGroupA(C_EntityClientSide* pThis, f32 flVal)
{
    Anim_ResetBlendTriple(flVal, &pThis->m_flBlendA0, &pThis->m_flBlendA1, &pThis->m_flBlendA2);
    pThis->m_bBlendDirty = 0;
    if (pThis->m_flBlendDecay > 0.0f)
    {
        pThis->m_flBlendDecay = 0.0f;
        pThis->m_flBlendAux = 0.0f;
    }
}

// @decomp va=0x1407d5600 symbol=BaseEntity_ResetBlendGroupB status=cleaned name=sub_1407d5600 subsys=animation
extern "C" DECOMP_NOINLINE void BaseEntity_ResetBlendGroupB(C_EntityClientSide* pThis, f32 flVal)
{
    Anim_ResetBlendTriple(flVal, &pThis->m_flBlendB0, &pThis->m_flBlendB1, &pThis->m_flBlendB2);
    pThis->m_bBlendDirty = 0;
    if (pThis->m_flBlendDecay > 0.0f)
    {
        pThis->m_flBlendDecay = 0.0f;
        pThis->m_flBlendAux = 0.0f;
    }
}

// @decomp va=0x1407ce2c0 symbol=BaseAnimating_GetStudioBoneCount status=cleaned name=sub_1407ce2c0 subsys=animation
extern "C" DECOMP_NOINLINE s32 BaseAnimating_GetStudioBoneCount(C_BaseAnimatingStudio* pThis)
{
    if (!pThis->m_pStudioHdr)
    {
        IRenderableGetModel* pRend = reinterpret_cast<IRenderableGetModel*>(&pThis->m_pRenderable);
        if (pRend->GetModel())
        {
            Anim_LockStudioHdr(pThis);
        }
    }
    C_StudioHdrHolder* pHdr = pThis->m_pStudioHdr;
    if (!pHdr)
        return 0;
    return pHdr->m_pModelDesc->m_nNumBones;
}

// @decomp va=0x1407c0fd0 symbol=AnimLayer_SetParamD status=cleaned name=sub_1407c0fd0 subsys=animation
extern "C" DECOMP_NOINLINE void AnimLayer_SetParamD(C_AnimLayerFloatOwner* pThis, s32 nSlot, f32 flVal)
{
    if (pThis->m_flParamD[nSlot] != flVal)
    {
        C_AnimLayerFloatSlot* pSlot = &pThis->m_Layers[nSlot];
        pSlot->m_pOwner->m_flParamD[pSlot->m_nLayerIndex] = flVal;
        C_AnimLayerFloatOwner* pOwner = pSlot->m_pOwner;
        if (!pOwner->m_bSuppressInvalidate)
        {
            Anim_InvalidateCache(pOwner, 8u);
        }
    }
}

// @decomp va=0x1407c11a0 symbol=AnimLayer_SetParamA status=cleaned name=sub_1407c11a0 subsys=animation
extern "C" DECOMP_NOINLINE void AnimLayer_SetParamA(C_AnimLayerFloatOwner* pThis, s32 nSlot, f32 flVal)
{
    C_AnimLayerFloatSlot* pSlot = &pThis->m_Layers[nSlot];
    if (pSlot->m_pOwner->m_flParamA[pSlot->m_nLayerIndex] != flVal)
    {
        pSlot->m_pOwner->m_flParamA[pSlot->m_nLayerIndex] = flVal;
        C_AnimLayerFloatOwner* pOwner = pThis->m_Layers[nSlot].m_pOwner;
        if (!pOwner->m_bSuppressInvalidate)
        {
            Anim_InvalidateCache(pOwner, 8u);
        }
    }
}

// @decomp va=0x1407c1200 symbol=AnimLayer_SetParamB status=cleaned name=sub_1407c1200 subsys=animation
extern "C" DECOMP_NOINLINE void AnimLayer_SetParamB(C_AnimLayerFloatOwner* pThis, s32 nSlot, f32 flVal)
{
    C_AnimLayerFloatSlot* pSlot = &pThis->m_Layers[nSlot];
    if (pSlot->m_pOwner->m_flParamB[pSlot->m_nLayerIndex] != flVal)
    {
        pSlot->m_pOwner->m_flParamB[pSlot->m_nLayerIndex] = flVal;
        C_AnimLayerFloatOwner* pOwner = pThis->m_Layers[nSlot].m_pOwner;
        if (!pOwner->m_bSuppressInvalidate)
        {
            Anim_InvalidateCache(pOwner, 8u);
        }
    }
}

// @decomp va=0x1407c1260 symbol=AnimLayer_SetParamC status=cleaned name=sub_1407c1260 subsys=animation
extern "C" DECOMP_NOINLINE void AnimLayer_SetParamC(C_AnimLayerFloatOwner* pThis, s32 nSlot, f32 flVal)
{
    C_AnimLayerFloatSlot* pSlot = &pThis->m_Layers[nSlot];
    if (pSlot->m_pOwner->m_flParamC[pSlot->m_nLayerIndex] != flVal)
    {
        pSlot->m_pOwner->m_flParamC[pSlot->m_nLayerIndex] = flVal;
        C_AnimLayerFloatOwner* pOwner = pThis->m_Layers[nSlot].m_pOwner;
        if (!pOwner->m_bSuppressInvalidate)
        {
            Anim_InvalidateCache(pOwner, 8u);
        }
    }
}

// @decomp va=0x1407c0f60 symbol=AnimLayer_SetCycleAndSequence status=cleaned name=sub_1407c0f60 subsys=animation
extern "C" DECOMP_NOINLINE void AnimLayer_SetCycleAndSequence(C_AnimLayerFloatOwner* pThis, s32 nSlot, s32 nOrder)
{
    C_AnimLayerFloatSlot* pSlot = &pThis->m_Layers[nSlot];
    C_AnimLayerFloatOwner* pOwner = pSlot->m_pOwner;
    s32 nIdx = pSlot->m_nLayerIndex;
    s32 nCurSeq = pOwner->m_nCurSeq;
    if (pOwner->m_nLayerSeq[nIdx] != nCurSeq || pOwner->m_nLayerOrder[nIdx] != nOrder)
    {
        pOwner->m_nLayerSeq[nIdx] = nCurSeq;
        pSlot->m_pOwner->m_nLayerOrder[pSlot->m_nLayerIndex] = nOrder;
        C_AnimLayerFloatOwner* pOwner2 = pSlot->m_pOwner;
        if (!pOwner2->m_bSuppressInvalidate)
        {
            Anim_InvalidateCache(pOwner2, 0x28u);
        }
    }
}

// @decomp va=0x1407d9e10 symbol=BaseEntity_HasNonZeroAbsOrigin status=cleaned name=shared_vfunc_7d9e10 subsys=animation
extern "C" DECOMP_NOINLINE bool BaseEntity_HasNonZeroAbsOrigin(C_EntityClientSide* pThis)
{
    Spatial_UpdateAbsOrigin(pThis);
    if (g_vecDefaultZero.x == pThis->m_vecAbsOrigin.x &&
        g_vecDefaultZero.y == pThis->m_vecAbsOrigin.y &&
        g_vecDefaultZero.z == pThis->m_vecAbsOrigin.z)
    {
        return false;
    }
    return true;
}

// @decomp va=0x1407d0d00 symbol=CombatChar_HolsterWeapon_Script status=cleaned name=sub_1407d0d00 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_HolsterWeapon_Script(C_EntityClientSide* pThis)
{
    if (pThis->m_bPredicted && !g_bSpatialInPrediction)
    {
        Spatial_RaiseError("%s cannot be called from non-predicted client script.", "\"HolsterWeapon\"");
        return;
    }
    pThis->m_bSlowHolster = 1;
    if (pThis->m_nWeaponHolsterState != 1)
    {
        pThis->m_nWeaponHolsterState = 1;
        pThis->m_flWeaponEnableTime = -1.0f;
        Spatial_OnWeaponHolsterChanged(pThis, false);
    }
}

// @decomp va=0x1407d0d60 symbol=CombatChar_DeployWeapon_Script status=cleaned name=sub_1407d0d60 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_DeployWeapon_Script(C_EntityClientSide* pThis)
{
    if (pThis->m_bPredicted && !g_bSpatialInPrediction)
    {
        Spatial_RaiseError("%s cannot be called from non-predicted client script.", "\"DeployWeapon\"");
        return;
    }
    pThis->m_bSlowHolster = 0;
    if (pThis->m_nWeaponHolsterState != 0)
    {
        pThis->m_nWeaponHolsterState = 0;
        pThis->m_flWeaponEnableTime = -1.0f;
        Spatial_OnWeaponHolsterChanged(pThis, false);
    }
}

// @decomp va=0x1407c4cb0 symbol=BaseAnimating_LookupActivityByName status=cleaned name=sub_1407c4cb0 subsys=animation
extern "C" DECOMP_NOINLINE s32 BaseAnimating_LookupActivityByName(C_BaseAnimatingStudio* pThis, const char* pszName)
{
    if (!pThis->m_pStudioHdr)
    {
        IRenderableGetModel* pRend = reinterpret_cast<IRenderableGetModel*>(&pThis->m_pRenderable);
        if (pRend->GetModel())
        {
            Anim_LockStudioHdr(pThis);
        }
    }
    C_StudioHdrHolder* pHdr = pThis->m_pStudioHdr;
    if (!pHdr)
    {
        Spatial_RaiseError("LookupSequence on an entity with no model.\n");
    }
    return Studio_LookupActivity(pHdr, pszName);
}

// @decomp va=0x1407c8860 symbol=BaseAnimating_GetSequenceName status=cleaned name=sub_1407c8860 subsys=animation
extern "C" DECOMP_NOINLINE const char* BaseAnimating_GetSequenceName(C_BaseAnimatingStudio* pThis)
{
    if (!pThis->m_pStudioHdr)
    {
        IRenderableGetModel* pRend = reinterpret_cast<IRenderableGetModel*>(&pThis->m_pRenderable);
        if (pRend->GetModel())
        {
            Anim_LockStudioHdr(pThis);
        }
    }
    if (!pThis->m_pStudioHdr)
    {
        Spatial_RaiseError("No Model for given entity\n");
        return "No model!";
    }
    return BaseAnimating_GetSeqNameByIndex(pThis, pThis->m_nSequence);
}

// @decomp va=0x1407d7a20 symbol=BaseEntity_ResolveRenderHandle status=cleaned name=sub_1407d7a20 subsys=animation
extern "C" DECOMP_NOINLINE void* BaseEntity_ResolveRenderHandle(IEntityRenderHandleOps* pThis)
{
    pThis->UpdateBounds();
    void* pAngles = pThis->GetRenderAngles();
    void* pOrigin = pThis->GetRenderOrigin();
    void* pHandle = RenderHandle_CreateOrUpdate(pThis, pOrigin, pAngles);
    if (pHandle)
    {
        pThis->m_pRenderHandle = pHandle;
        return pHandle;
    }
    return pThis->m_pRenderHandle;
}

// @decomp va=0x1407c76b0 symbol=BaseAnimating_HasAttachmentName status=cleaned name=sub_1407c76b0 subsys=animation
extern "C" DECOMP_NOINLINE bool BaseAnimating_HasAttachmentName(C_BaseAnimatingStudio* pThis, const char* pszName)
{
    if (!pThis->m_pStudioHdr)
    {
        IRenderableGetModel* pRend = reinterpret_cast<IRenderableGetModel*>(&pThis->m_pRenderable);
        if (pRend->GetModel())
        {
            Anim_LockStudioHdr(pThis);
        }
    }
    C_StudioHdrHolder* pHdr = pThis->m_pStudioHdr;
    if (!pHdr)
        return false;
    return Studio_LookupAttachment(pHdr, pszName) != -1;
}

// @decomp va=0x1407c7640 symbol=BaseAnimating_HasSequenceName status=cleaned name=sub_1407c7640 subsys=animation
extern "C" DECOMP_NOINLINE bool BaseAnimating_HasSequenceName(C_BaseAnimatingStudio* pThis, const char* pszName)
{
    if (!pThis->m_pStudioHdr)
    {
        IRenderableGetModel* pRend = reinterpret_cast<IRenderableGetModel*>(&pThis->m_pRenderable);
        if (pRend->GetModel())
        {
            Anim_LockStudioHdr(pThis);
        }
    }
    if (!pThis->m_pStudioHdr)
        return false;
    return BaseAnimating_LookupActivityByName(pThis, pszName) != -1;
}

// @decomp va=0x1407ccc10 symbol=AnimStringTriple_Construct status=cleaned name=sub_1407ccc10 subsys=animation
extern "C" DECOMP_NOINLINE C_AnimStringTriple* AnimStringTriple_Construct(C_AnimStringTriple* pThis)
{
    pThis->m_nId = 0;
    _ReadWriteBarrier();
    pThis->m_szA[0] = '\0';
    Anim_MemSetZero(&pThis->m_szA[1], 0, 0xFFu);
    pThis->m_szB[0] = '\0';
    Anim_MemSetZero(&pThis->m_szB[1], 0, 0xFFu);
    pThis->m_szC[0] = '\0';
    Anim_MemSetZero(&pThis->m_szC[1], 0, 0xFFu);
    pThis->m_nTrailing = 0;
    return pThis;
}
