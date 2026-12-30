// Client Particle Effects, Collision Bounds & Physics Helpers
// Source Engine particles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include "mathlib/vector.h"

struct C_Player;
struct C_BaseCombatCharacter;
struct C_BaseAnimating;
struct C_BaseGrenade;
struct C_BaseAnimatingOverlay;

struct C_CollisionProperty
{
    u8 _pad00[0x10];
    Vector m_vecMins;            // +0x10
    Vector m_vecMaxs;            // +0x1c
    u16 m_usSolidFlags;          // +0x28
    u8 _pad2a[0x03];
    u8 m_nSurroundType;          // +0x2d
};

struct SCollisionBox
{
    Vector4D m_Planes[3];        // +0x00 (xyz=normal, w=halfExtent)
    Vector m_vecCenter;          // +0x30
};

struct SQDbgServer
{
    u8 _pad00[0xa30];
    u64 m_hSocket;               // +0xa30
};

struct CTriggerBounds
{
    Vector m_vecMins;            // +0x00
    f32 _pad0c;                  // +0x0c
    Vector m_vecMaxs;            // +0x10
};

struct dxJointLimitMotor
{
    u8 _pad00[0x08];
    f32 m_flLoStop;              // +0x08
    f32 m_flHiStop;              // +0x0c
    u8 _pad10[0x14];
    s32 m_nLimit;                // +0x24
    f32 m_flLimitErr;            // +0x28
};

struct SQString
{
    u8 _pad00[0x40];
    char m_szVal[1];             // +0x40
};

struct SQObject
{
    u32 m_nType;                 // +0x00
    u32 m_nPad;                  // +0x04
    union
    {
        void* pPtr;
        SQString* pString;
        struct SQRefCounted* pRefCounted;
    } m_Val;                     // +0x08
};

struct SQRefCounted
{
    virtual void Destroy(u32 nFlags) = 0; // +0x00
    virtual void Release() = 0;           // +0x08
    s32 m_nRefCount;                      // +0x08
    u32 _pad0c;                           // +0x0c
    void* m_pWeakRef;                     // +0x10
    s32 m_nAllocType;                     // +0x18
};

struct SQFunctionProto
{
    u8 _pad00[0x60];
    SQString* m_pName;           // +0x60
};

struct SQSharedState
{
    u8 _pad00[0x4020];
    struct SQObjectVec* m_pMetaMethods; // +0x4020
    u8 _pad4028[0x408];
    s32 m_nAllocType;            // +0x4430
};

struct SQObjectVec
{
    u8 _pad00[0x08];
    SQObject* m_pVals;           // +0x08
};

struct SQVM
{
    u8 _pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
};

struct SQStructDef
{
    u8 _pad00[0x38];
    SQSharedState* m_pSharedState; // +0x38
    u8 _pad40[0x08];
    SQString* m_pName;           // +0x48
    u8 _pad50[0x10];
    s32 m_nFieldCount;           // +0x60
    u32 _pad64;                  // +0x64
    SQObject m_DefaultObj;       // +0x68
};

struct SQClosure
{
    u8 _pad00[0x58];
    SQFunctionProto* m_pFunction; // +0x58
    u8 m_OuterValues[0x18];      // +0x60
};

struct SQNativeClosure
{
    u8 _pad00[0x80];
    SQObject m_Name;             // +0x80
};

struct SQArray
{
    u8 _pad00[0x40];
    u8 m_Values[0x18];           // +0x40
};

struct SQDelegable
{
    u8 _pad00[0x40];
    void* m_pDelegate;           // +0x40
};

struct SQTable
{
    u8 _pad00[0x40];
    SQRefCounted* m_pDelegate;   // +0x40
};

struct IMemAlloc
{
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28 (index 5)
};

extern "C" s64 g_nSQTotalMem;
extern "C" s64 g_nSQMemByAllocType[16];
extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

extern "C" void C_Player_EyePositionInternal(C_Player* self, Vector* pOut, bool bUseViewOffset);
extern "C" s32 V_snprintf(char* pDest, s64 nDestLen, const char* pszFmt, ...);
extern "C" bool C_BaseCombatCharacter_CanUseSharedEnergy(C_BaseCombatCharacter* self, s32 nAmount);
extern "C" bool C_BaseCombatCharacter_Weapon_IsUsingOffhand(C_BaseCombatCharacter* self, s32 nSlot);
extern "C" bool C_BaseCombatCharacter_Weapon_IsSlotDisabled(C_BaseCombatCharacter* self, s32 nSlot);
extern "C" s32 C_BaseAnimating_FindBodygroupByName(C_BaseAnimating* self, const char* pszName);
extern "C" void C_BaseGrenade_DetonateInternal(C_BaseGrenade* self, const Vector* pNormal, s32 nFlags);
extern "C" void C_BaseAnimating_Spawn(C_BaseAnimatingOverlay* self);
extern "C" void C_BaseAnimatingOverlay_ResetLayer(C_BaseAnimatingOverlay* self, s32 nLayer);
extern "C" void C_BaseAnimatingOverlay_ResetGesture(C_BaseAnimatingOverlay* self, s32 nGesture);
extern "C" void C_CollisionProperty_WorldToCollisionSpace(C_CollisionProperty* self, const Vector* pWorldPt, Vector* pOutLocal);
extern "C" void C_CollisionProperty_CollisionToWorldSpace(C_CollisionProperty* self, const Vector* pLocalPt, Vector* pOutWorld);
extern "C" void CCollisionProperty_WorldSpaceBounds_140B73520(C_CollisionProperty* self, Vector* pMins, Vector* pMaxs);
extern "C" void C_CollisionProperty_WorldSpaceSurroundingBoundsBox(C_CollisionProperty* self, CTriggerBounds* pBounds);
extern "C" f32 dxJointLimitMotor_NormalizeAngle(f32 flAngle);
extern "C" void SQObjectVec_Resize(void* pVec, u32 nNewSize, const SQObject* pFill);
extern "C" bool SQTable_Get(void* pTable, const SQObject* pKey, SQObject* pOut);
extern "C" void SQTable_ClearNodes(SQTable* self);

extern "C" s32 (__stdcall *__imp_send)(u64 s, const char* buf, s32 len, s32 flags);
extern "C" s32 (__stdcall *__imp_WSAGetLastError)();

// @decomp va=0x140be1dd0 symbol=C_Player_EyePosition_140BE1DD0 status=cleaned name=C_Player::EyePosition subsys=particles
extern "C" DECOMP_NOINLINE Vector* C_Player_EyePosition_140BE1DD0(C_Player* self, Vector* pOut)
{
    C_Player_EyePositionInternal(self, pOut, true);
    return pOut;
}

// @decomp va=0x140b59030 symbol=C_BaseCombatCharacter_Script_CanUseSharedEnergy_140B59030 status=cleaned name=C_BaseCombatCharacter::Script_CanUseSharedEnergy subsys=particles
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_Script_CanUseSharedEnergy_140B59030(
    C_BaseCombatCharacter* self, s32 nEnergy)
{
    if (nEnergy < 0)
    {
        DevWarning_8ddb70("Energy must be positive to use energy. Tried to use %i energy\n", nEnergy);
        return false;
    }
    return C_BaseCombatCharacter_CanUseSharedEnergy(self, nEnergy);
}

// @decomp va=0x140b53210 symbol=C_BaseCombatCharacter_Script_Weapon_IsUsingOffhand_140B53210 status=cleaned name=C_BaseCombatCharacter::Script_Weapon_IsUsingOffhand subsys=particles
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_Script_Weapon_IsUsingOffhand_140B53210(
    C_BaseCombatCharacter* self, u32 nSlot)
{
    if (nSlot >= 3U)
    {
        DevWarning_8ddb70("IsUsingOffhandWeapon: Invalid weapon slot specified: %d", nSlot);
        return false;
    }
    return C_BaseCombatCharacter_Weapon_IsUsingOffhand(self, (s32)nSlot);
}

// @decomp va=0x140b550c0 symbol=C_BaseCombatCharacter_Script_Weapon_IsSlotDisabled status=cleaned name=C_BaseCombatCharacter::Script_Weapon_IsUsingOffhand subsys=particles
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_Script_Weapon_IsSlotDisabled(
    C_BaseCombatCharacter* self, u32 nSlot)
{
    if (nSlot >= 3U)
    {
        DevWarning_8ddb70("IsWeaponSlotDisabled: invalid active slot specified: %d", nSlot);
        return false;
    }
    return C_BaseCombatCharacter_Weapon_IsSlotDisabled(self, (s32)nSlot);
}

// @decomp va=0x140b4f4f0 symbol=C_BaseAnimating_ScriptFindBodygroup_140B4F4F0 status=cleaned name=C_BaseAnimating::ScriptFindBodygroup subsys=particles
extern "C" DECOMP_NOINLINE s32 C_BaseAnimating_ScriptFindBodygroup_140B4F4F0(
    C_BaseAnimating* self, const char* pszName)
{
    if (pszName && pszName[0] != '\0')
    {
        return C_BaseAnimating_FindBodygroupByName(self, pszName);
    }
    DevWarning_8ddb70("Null string for body group name");
    return -1;
}

// @decomp va=0x140b43ea0 symbol=C_BaseAnimatingOverlay_Spawn status=cleaned name=C_BaseAnimatingOverlay::Spawn subsys=particles
extern "C" DECOMP_NOINLINE void C_BaseAnimatingOverlay_Spawn(C_BaseAnimatingOverlay* self)
{
    C_BaseAnimating_Spawn(self);
    for (s32 i = 0; i < 9; ++i)
    {
        C_BaseAnimatingOverlay_ResetLayer(self, i);
    }
    for (s32 j = 0; j < 4; ++j)
    {
        C_BaseAnimatingOverlay_ResetGesture(self, j);
    }
}

// @decomp va=0x140f733e0 symbol=dxJointLimitMotor_testRotationalLimit status=cleaned name=dxJointLimitMotor::testRotationalLimit subsys=particles
extern "C" DECOMP_NOINLINE s32 dxJointLimitMotor_testRotationalLimit(
    dxJointLimitMotor* self, f32 flAngle)
{
    if (self->m_flLoStop >= flAngle)
    {
        self->m_nLimit = 1;
        self->m_flLimitErr = dxJointLimitMotor_NormalizeAngle(flAngle - self->m_flLoStop);
        return 1;
    }
    if (flAngle >= self->m_flHiStop)
    {
        self->m_nLimit = 2;
        self->m_flLimitErr = dxJointLimitMotor_NormalizeAngle(flAngle - self->m_flHiStop);
        return 1;
    }
    self->m_nLimit = 0;
    return 0;
}

// @decomp va=0x140b73990 symbol=C_CollisionProperty_IsPointInBounds status=cleaned name=C_CollisionProperty::IsPointInBounds subsys=particles
extern "C" DECOMP_NOINLINE bool C_CollisionProperty_IsPointInBounds(
    C_CollisionProperty* self, const Vector* pWorldPt)
{
    Vector vecLocal;
    C_CollisionProperty_WorldToCollisionSpace(self, pWorldPt, &vecLocal);
    return (vecLocal.x >= self->m_vecMins.x && self->m_vecMaxs.x >= vecLocal.x)
        && (vecLocal.y >= self->m_vecMins.y && self->m_vecMaxs.y >= vecLocal.y)
        && (vecLocal.z >= self->m_vecMins.z && self->m_vecMaxs.z >= vecLocal.z);
}

// @decomp va=0x140b737a0 symbol=C_CollisionProperty_WorldSpaceTriggerBoundsBox status=cleaned name=C_CollisionProperty::WorldSpaceTriggerBounds subsys=particles
extern "C" DECOMP_NOINLINE void C_CollisionProperty_WorldSpaceTriggerBoundsBox(
    C_CollisionProperty* self, CTriggerBounds* pBounds)
{
    C_CollisionProperty_WorldSpaceSurroundingBoundsBox(self, pBounds);
    if (self->m_usSolidFlags & 0x80)
    {
        f32 flPad = (f32)self->m_nSurroundType;
        pBounds->m_vecMins.x -= flPad;
        pBounds->m_vecMins.y -= flPad;
        pBounds->m_vecMaxs.x += flPad;
        pBounds->m_vecMaxs.y += flPad;
        pBounds->m_vecMaxs.z += flPad * 0.5f;
    }
}

// @decomp va=0x140b73710 symbol=C_CollisionProperty_WorldSpaceTriggerBounds status=cleaned name=C_CollisionProperty::WorldSpaceTriggerBounds subsys=particles
extern "C" DECOMP_NOINLINE void C_CollisionProperty_WorldSpaceTriggerBounds(
    C_CollisionProperty* self, Vector* pMins, Vector* pMaxs)
{
    CCollisionProperty_WorldSpaceBounds_140B73520(self, pMins, pMaxs);
    if (self->m_usSolidFlags & 0x80)
    {
        f32 flPad = (f32)self->m_nSurroundType;
        pMins->x -= flPad;
        pMins->y -= flPad;
        pMaxs->x += flPad;
        pMaxs->y += flPad;
        pMaxs->z += flPad * 0.5f;
    }
}

// @decomp va=0x140b25200 symbol=SQDbgServer_BlockingSend status=cleaned name=SQDbgServer::BlockingSend subsys=particles
extern "C" DECOMP_NOINLINE bool SQDbgServer_BlockingSend(
    SQDbgServer* self, const char* pBuf, u32 nLen)
{
    while (nLen != 0)
    {
        s32 nChunk = (nLen < 0x8000U) ? (s32)nLen : 0x8000;
        s32 nSent = __imp_send(self->m_hSocket, pBuf, nChunk, 0);
        if (nSent < 0)
        {
            if (__imp_WSAGetLastError() == 0x2733)
            {
                continue;
            }
            return false;
        }
        nLen -= (u32)nSent;
        pBuf += (u32)nSent;
    }
    return true;
}

// @decomp va=0x140b2ea70 symbol=SQStructDef_Describe status=cleaned name=SQStructDef::Describe subsys=particles
extern "C" DECOMP_NOINLINE s32 SQStructDef_Describe(
    SQStructDef* self, char* pBuf, s32 nBufSize)
{
    return V_snprintf(pBuf, (s64)nBufSize, "/*structdef*/ %s", self->m_pName->m_szVal);
}

// @decomp va=0x140b2ea00 symbol=SQClosure_Describe status=cleaned name=SQClosure::Describe subsys=particles
extern "C" DECOMP_NOINLINE s32 SQClosure_Describe(
    SQClosure* self, char* pBuf, s32 nBufSize)
{
    return V_snprintf(pBuf, (s64)nBufSize, "%s", self->m_pFunction->m_pName->m_szVal);
}

// @decomp va=0x140b2ea30 symbol=SQNativeClosure_Describe status=cleaned name=SQNativeClosure::Describe subsys=particles
extern "C" DECOMP_NOINLINE s32 SQNativeClosure_Describe(
    SQNativeClosure* self, char* pBuf, s32 nBufSize)
{
    const char* pszName = (self->m_Name.m_nType == 0x8000010U)
        ? self->m_Name.m_Val.pString->m_szVal
        : "null /*unnamed code function*/";
    return V_snprintf(pBuf, (s64)nBufSize, "%s", pszName);
}

// @decomp va=0x140b1d680 symbol=SQArray_Finalize status=cleaned name=SQArray::Finalize subsys=particles
extern "C" DECOMP_NOINLINE void SQArray_Finalize(SQArray* self)
{
    SQObject nullObj;
    nullObj.m_nType = 0x1000001U;
    nullObj.m_nPad = 0;
    nullObj.m_Val.pPtr = nullptr;
    SQObjectVec_Resize(&self->m_Values, 0, &nullObj);
}

// @decomp va=0x140b2bce0 symbol=SQClosure_Finalize status=cleaned name=SQClosure::Finalize subsys=particles
extern "C" DECOMP_NOINLINE void SQClosure_Finalize(SQClosure* self)
{
    SQObject nullObj;
    nullObj.m_nType = 0x1000001U;
    nullObj.m_nPad = 0;
    nullObj.m_Val.pPtr = nullptr;
    SQObjectVec_Resize(&self->m_OuterValues, 0, &nullObj);
}

// @decomp va=0x140b2d730 symbol=SQDelegable_GetMetaMethod status=cleaned name=SQDelegable::GetMetaMethod subsys=particles
extern "C" DECOMP_NOINLINE bool SQDelegable_GetMetaMethod(
    SQDelegable* self, SQVM* pVM, u32 nMetaMethod, SQObject* pOut)
{
    if (self->m_pDelegate)
    {
        return SQTable_Get(
            self->m_pDelegate,
            &pVM->m_pSharedState->m_pMetaMethods->m_pVals[nMetaMethod],
            pOut);
    }
    return false;
}
