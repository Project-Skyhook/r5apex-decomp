#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include "mathlib/vector.h"

// ============================================================================
// Collision property, spatial partition, and particle temp-ent structures
// ============================================================================

struct Bounds4D
{
    Vector m_vecMins;
    f32 m_flMinsW;
    Vector m_vecMaxs;
    f32 m_flMaxsW;
};

struct C_BaseEntityCollisionOuter
{
    u8 m_Pad0[0xA8];
    s16 m_nModelIndex;
    u8 m_Pad1[0x42E];
    s32 m_nSolidType;
    u8 m_Pad2[0x29C];
    void* m_pPhysicsObject;
    u8 m_Pad3[0x308];
    f32 m_flSurroundingRadius;
    f32 m_flBoundsScaleA;
    f32 m_flBoundsScaleB;
};

struct C_CollisionProperty
{
    void** m_pVTable;
    C_BaseEntityCollisionOuter* m_pOuter;
    Vector m_vecMins;
    Vector m_vecMaxs;
    u16 m_usSolidFlags;
    u8 m_Pad0[3];
    u8 m_nTriggerBloat;
};

struct DoorTraceEnumerator_Client
{
    void* m_pVTable;
};

struct C_TEScriptParticleSystemBase
{
    void* m_pPrimaryVTable;
    u64 m_nReserved;
    void* m_pSecondaryVTable;
};

extern "C"
{
    extern void* g_DoorTraceEnumeratorVTable[];
    extern void* g_ScriptParticlePrimaryVTable[];
    extern void* g_ScriptParticleSecondaryVTable[];

    extern void C_CollisionProperty_WorldSpaceSurroundingBoundsVec(C_CollisionProperty* pThis, Vector* pMins, Vector* pMaxs);
    extern void C_CollisionProperty_WorldSpaceBounds_Box(C_CollisionProperty* pThis, Bounds4D* pBounds);
    extern void C_CollisionProperty_WorldSpaceBounds_Pair(C_CollisionProperty* pThis, Vector* pMins, Vector* pMaxs);
}

// ============================================================================
// C_CollisionProperty methods
// ============================================================================

// @decomp va=0x1407f13d0 symbol=C_CollisionProperty_WorldSpaceSurroundingBounds status=cleaned name=C_CollisionProperty::WorldSpaceSurroundingBounds subsys=animation
extern "C" DECOMP_NOINLINE void C_CollisionProperty_WorldSpaceSurroundingBounds(C_CollisionProperty* pThis, Bounds4D* pBounds)
{
    C_CollisionProperty_WorldSpaceSurroundingBoundsVec(pThis, &pBounds->m_vecMins, &pBounds->m_vecMaxs);
    pBounds->m_flMinsW = 1.0f;
    pBounds->m_flMaxsW = 1.0f;
}

// @decomp va=0x1407f01c0 symbol=C_CollisionProperty_WorldSpaceTriggerBounds_Box status=cleaned name=C_CollisionProperty::WorldSpaceTriggerBounds subsys=animation
extern "C" DECOMP_NOINLINE void C_CollisionProperty_WorldSpaceTriggerBounds_Box(C_CollisionProperty* pThis, Bounds4D* pBounds)
{
    C_CollisionProperty_WorldSpaceBounds_Box(pThis, pBounds);
    if (pThis->m_usSolidFlags & 0x80u)
    {
        f32 flBloat = static_cast<f32>(pThis->m_nTriggerBloat);
        pBounds->m_vecMins.x -= flBloat;
        pBounds->m_vecMins.y -= flBloat;
        pBounds->m_vecMaxs.x += flBloat;
        pBounds->m_vecMaxs.y += flBloat;
        pBounds->m_vecMaxs.z += flBloat * 0.5f;
    }
}

// @decomp va=0x1407f0130 symbol=C_CollisionProperty_WorldSpaceTriggerBounds_Pair status=cleaned name=C_CollisionProperty::WorldSpaceTriggerBounds subsys=animation
extern "C" DECOMP_NOINLINE void C_CollisionProperty_WorldSpaceTriggerBounds_Pair(C_CollisionProperty* pThis, Vector* pVecWorldMins, Vector* pVecWorldMaxs)
{
    C_CollisionProperty_WorldSpaceBounds_Pair(pThis, pVecWorldMins, pVecWorldMaxs);
    if (pThis->m_usSolidFlags & 0x80u)
    {
        f32 flBloat = static_cast<f32>(pThis->m_nTriggerBloat);
        pVecWorldMins->x -= flBloat;
        pVecWorldMins->y -= flBloat;
        pVecWorldMaxs->x += flBloat;
        pVecWorldMaxs->y += flBloat;
        pVecWorldMaxs->z += flBloat * 0.5f;
    }
}

// @decomp va=0x1407ef840 symbol=C_CollisionProperty_GetSolidType status=cleaned name=C_CollisionProperty::vfunc_21 subsys=animation
extern "C" DECOMP_NOINLINE s32 C_CollisionProperty_GetSolidType(const C_CollisionProperty* pThis)
{
    return pThis->m_pOuter->m_nSolidType;
}

// @decomp va=0x1407ef8d0 symbol=C_CollisionProperty_GetPhysicsObject status=cleaned name=C_CollisionProperty::vfunc_28 subsys=animation
extern "C" DECOMP_NOINLINE void* C_CollisionProperty_GetPhysicsObject(const C_CollisionProperty* pThis)
{
    return pThis->m_pOuter->m_pPhysicsObject;
}

// @decomp va=0x1407f0240 symbol=C_CollisionProperty_GetModelIndex status=cleaned name=C_CollisionProperty::vfunc_13 subsys=animation
extern "C" DECOMP_NOINLINE s32 C_CollisionProperty_GetModelIndex(const C_CollisionProperty* pThis)
{
    return pThis->m_pOuter->m_nModelIndex;
}

// @decomp va=0x1407efa10 symbol=C_CollisionProperty_GetSurroundingRadius status=cleaned name=C_CollisionProperty::vfunc_31 subsys=animation
extern "C" DECOMP_NOINLINE f32 C_CollisionProperty_GetSurroundingRadius(const C_CollisionProperty* pThis)
{
    return pThis->m_pOuter->m_flSurroundingRadius;
}

// @decomp va=0x1407ef9f0 symbol=C_CollisionProperty_GetCombinedBoundsScale status=cleaned name=C_CollisionProperty::vfunc_30 subsys=animation
extern "C" DECOMP_NOINLINE f32 C_CollisionProperty_GetCombinedBoundsScale(const C_CollisionProperty* pThis)
{
    C_BaseEntityCollisionOuter* pOuter = pThis->m_pOuter;
    return pOuter->m_flBoundsScaleB + pOuter->m_flBoundsScaleA;
}

// ============================================================================
// Trace enumerator & particle temp-entity destructors
// ============================================================================

// @decomp va=0x1407f5c80 symbol=DoorTraceEnumerator_Client_ScalarDeletingDtor status=cleaned name=DoorTraceEnumerator_Client::scalar_deleting_dtor subsys=animation
extern "C" DECOMP_NOINLINE DoorTraceEnumerator_Client* DoorTraceEnumerator_Client_ScalarDeletingDtor(DoorTraceEnumerator_Client* pThis, u32 nFlags)
{
    pThis->m_pVTable = g_DoorTraceEnumeratorVTable;
    if (nFlags & 1u)
    {
        operator_delete_sized(pThis, 0x58);
    }
    return pThis;
}

// @decomp va=0x1407fd290 symbol=C_TEScriptParticleSystem_ScalarDeletingDtor status=cleaned name=C_TEScriptParticleSystem::vfunc_1 subsys=animation
extern "C" DECOMP_NOINLINE C_TEScriptParticleSystemBase* C_TEScriptParticleSystem_ScalarDeletingDtor(C_TEScriptParticleSystemBase* pThis, u32 nFlags)
{
    pThis->m_pSecondaryVTable = g_ScriptParticleSecondaryVTable;
    pThis->m_pPrimaryVTable = g_ScriptParticlePrimaryVTable;
    if (nFlags & 1u)
    {
        operator_delete_sized(pThis, 0x50);
    }
    return pThis;
}

// @decomp va=0x1407fd5f0 symbol=C_TEScriptParticleSystemOnEntity_ScalarDeletingDtor status=cleaned name=C_TEScriptParticleSystemOnEntity::vfunc_1 subsys=animation
extern "C" DECOMP_NOINLINE C_TEScriptParticleSystemBase* C_TEScriptParticleSystemOnEntity_ScalarDeletingDtor(C_TEScriptParticleSystemBase* pThis, u32 nFlags)
{
    pThis->m_pSecondaryVTable = g_ScriptParticleSecondaryVTable;
    pThis->m_pPrimaryVTable = g_ScriptParticlePrimaryVTable;
    if (nFlags & 1u)
    {
        operator_delete_sized(pThis, 0x40);
    }
    return pThis;
}

// @decomp va=0x1407fda60 symbol=C_TEScriptParticleSystemOnEntityWithPos_ScalarDeletingDtor status=cleaned name=C_TEScriptParticleSystemOnEntityWithPos::vfunc_1 subsys=animation
extern "C" DECOMP_NOINLINE C_TEScriptParticleSystemBase* C_TEScriptParticleSystemOnEntityWithPos_ScalarDeletingDtor(C_TEScriptParticleSystemBase* pThis, u32 nFlags)
{
    pThis->m_pSecondaryVTable = g_ScriptParticleSecondaryVTable;
    pThis->m_pPrimaryVTable = g_ScriptParticlePrimaryVTable;
    if (nFlags & 1u)
    {
        operator_delete_sized(pThis, 0x58);
    }
    return pThis;
}
