#include "tier0/platform.h"
#include "mathlib/vector.h"

// ============================================================================
// Client entity, animating, and combat character structures
// ============================================================================

struct CGlobalVarsBase
{
    u8 m_Pad0[0x10];
    f32 m_flCurTime;             // +0x10
    u8 m_Pad1[0x14];
    f32 m_flRealTime;            // +0x28
};

struct CEntityListEntry
{
    void* m_pEntity;             // +0x00
    u32 m_nSerialNumber;         // +0x08
    u8 m_Pad0[0x14];
};

struct IPhysicsObjectStub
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
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void SetVelocity(const Vector* pVel, const Vector* pAngVel) = 0; // +0x140 (slot 40)
};

struct C_BaseEntityAnim;

struct IBaseEntityAnimVTable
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
    virtual const Vector* GetOriginRef() = 0; // +0x48 (slot 9)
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
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void* GetBaseAnimating() = 0; // +0x110 (slot 34)
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual void Slot2B() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot2D() = 0;
    virtual void Slot2E() = 0;
    virtual void Slot2F() = 0;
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
    virtual void Slot3A() = 0;
    virtual void Slot3B() = 0;
    virtual void Slot3C() = 0;
    virtual void Slot3D() = 0;
    virtual void Slot3E() = 0;
    virtual void Slot3F() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot4A() = 0;
    virtual void Slot4B() = 0;
    virtual void Slot4C() = 0;
    virtual void Slot4D() = 0;
    virtual void Slot4E() = 0;
    virtual void Slot4F() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual void Slot58() = 0;
    virtual void Slot59() = 0;
    virtual void Slot5A() = 0;
    virtual void Slot5B() = 0;
    virtual void Slot5C() = 0;
    virtual void Slot5D() = 0;
    virtual void Slot5E() = 0;
    virtual void Slot5F() = 0;
    virtual void Slot60() = 0;
    virtual void Slot61() = 0;
    virtual void Slot62() = 0;
    virtual void Slot63() = 0;
    virtual void Slot64() = 0;
    virtual void Slot65() = 0;
    virtual void Slot66() = 0;
    virtual void Slot67() = 0;
    virtual void Slot68() = 0;
    virtual void Slot69() = 0;
    virtual void Slot6A() = 0;
    virtual void Slot6B() = 0;
    virtual void Slot6C() = 0;
    virtual void Slot6D() = 0;
    virtual void Slot6E() = 0;
    virtual void Slot6F() = 0;
    virtual void Slot70() = 0;
    virtual void Slot71() = 0;
    virtual void Slot72() = 0;
    virtual void Slot73() = 0;
    virtual void Slot74() = 0;
    virtual void Slot75() = 0;
    virtual C_BaseEntityAnim* GetFollowTarget() = 0; // +0x3B0 (slot 118)
    virtual void Slot77() = 0;
    virtual bool AllowClientVelocity() = 0; // +0x3C0 (slot 120)
};

struct C_BaseEntityAnim : public IBaseEntityAnimVTable
{
    u32 m_nHandleRaw;            // +0x08
    u8 m_Pad0[0x4C];
    u32 m_nEntityFlags;          // +0x58
    u32 m_Pad0b;
    s64 m_nCachedHandle;         // +0x60
    u8 m_Pad1[0x5C];
    f32 m_flCycle;               // +0xC4
    u8 m_Pad1b[0x50];
    u32 m_hParentEntity;         // +0x118
    u8 m_Pad1c[0x48];
    Vector m_vecOriginAlt;       // +0x164
    u32 m_nTeamField0;           // +0x170
    u32 m_nTeamField1;           // +0x174
    u8 m_Pad2[0x100];
    u32 m_nSlotFlags[8];         // +0x278
    u8 m_Pad2b[0x54];
    u32 m_nVisibilityTimestamp;  // +0x2EC
    u8 m_Pad3[0x24];
    u32 m_nVisibilityMask;       // +0x314
    u8 m_Pad4[0x7C];
    u32 m_nAnimStateBits;        // +0x394
    u8 m_Pad4b[0x44];
    u32 m_hOwnerEntity;          // +0x3DC
    u8 m_Pad4c[0xC];
    u32 m_nRenderBits;           // +0x3EC
    u8 m_Pad5[0x50];
    u8 m_nRenderMode;            // +0x440
    u8 m_Pad5b[0x11];
    u8 m_nMoveType;              // +0x452
    u8 m_nMoveCollide;           // +0x453
    u8 m_Pad7[0x4];
    u8 m_CollisionProp[0x10];    // +0x458
    Vector m_vecAbsOrigin;       // +0x468
    Vector m_vecAbsAngles;       // +0x474
    u32 m_nCollisionSolidFlags;  // +0x480 (= m_CollisionProp + 0x28)
    u8 m_Pad8[0x54];
    s32 m_nSolidType;            // +0x4D8
    u8 m_Pad9[0x44];
    bool m_bClientSide;          // +0x520
    u8 m_Pad10[0x20F];
    u8 m_bDormant;               // +0x730
    u8 m_Pad10b[0x10];
    u8 m_bHasProxy;              // +0x741
    u16 m_nProxyIndex;           // +0x742
    u8 m_Pad11[0xC];
    u32 m_nOverlayFlags;         // +0x750
    u8 m_Pad11b[0x24];
    IPhysicsObjectStub* m_pPhysicsObject; // +0x778
    u8 m_Pad12[0x6C];
    s32 m_nSlotMode;             // +0x7EC
    s32 m_nSlotValue0;           // +0x7F0
    s32 m_nSlotValue1;           // +0x7F4
    u8 m_Pad13[0x4];
    bool m_bIsPredictedEntity;   // +0x7FC
    u8 m_Pad14[0x22B];
    u32 m_nAnimFlags;            // +0xA28
    u8 m_Pad14b[0x2];
    bool m_bAnimSequenceActive;  // +0xA2E
    u8 m_Pad15[0x61];
    f32 m_flAnimScale;           // +0xA90
    u8 m_Pad16[0x484];
    u32 m_nAnimSyncTime;         // +0xF18
    u32 m_nAnimSyncCycle;        // +0xF1C
    f32 m_flPlaybackRate;        // +0xF20
    u8 m_Pad16b[0x450];
    f32 m_flEffectTimer;         // +0x1374
    u8 m_Pad16c[0x10];
    u32 m_hEffectTarget;         // +0x1388
    u8 m_Pad17[0x304];
    s32 m_nSharedEnergy;         // +0x1690
    s32 m_nSharedEnergyMax;      // +0x1694
    s32 m_nSharedEnergyCost;     // +0x1698
    u8 m_Pad17b[0x8];
    f32 m_flSharedEnergyRate;    // +0x16A4
    u8 m_Pad18[0x78];
    f32 m_flSpecialValue;        // +0x1720
    s32 m_nWeaponDisableState;   // +0x1724
    f32 m_flWeaponDisableTime;   // +0x1728
    bool m_bSlowHolster;         // +0x172C
    u8 m_Pad19[0x37];
    s32 m_nCombatState;          // +0x1764
    u8 m_Pad20[0x28];
    f32 m_flStanceStartTime;     // +0x1790
    f32 m_flStanceEndTime;       // +0x1794
    u8 m_Pad21[0xCF8];
    bool m_bHasSpecialValue;     // +0x2490
    u8 m_Pad22[0x36F];
    bool m_bBoneMergeLock0;      // +0x2800
    u8 m_Pad22b[0xF];
    bool m_bBoneMergeLock1;      // +0x2810
    u8 m_Pad22c[0x27];
    const char* m_pWeaponName;   // +0x2838
    u8 m_Pad22d[0x60];
    void* m_pBoneCache;          // +0x28A0
    u8 m_Pad23[0x2358];
    bool m_bHasViewModelOffset;  // +0x4C00
    u8 m_Pad24[0x3];
    Vector m_vecViewModelOffset; // +0x4C04

    DECOMP_NOINLINE Vector GetOriginAlt() const;
    DECOMP_NOINLINE Vector GetAbsOriginCopy() const;
    DECOMP_NOINLINE Vector GetAbsAnglesCopy() const;
    DECOMP_NOINLINE Vector GetOriginFromVFunc();
};

struct C_BulletsTraceFilter
{
    u8 m_Pad0[0xD0];
    bool m_bHitEntities;
};

struct C_TEScriptParticleSystem
{
    u8 m_Pad0[0x18];
    s32 m_nEffectIndex;
    Vector m_vecOrigin;
    Vector m_vecAngles;
    Vector m_vecControlPoint;
};

struct ScaledParamSource
{
    u8 m_Pad0[0x20];
    f32 m_flValue;
};

extern "C"
{
    extern CGlobalVarsBase* g_pGlobalVars;
    extern CEntityListEntry g_ClientEntityList[];
    extern const char g_szSharedEnergyAddError[];
    extern const char g_szSharedEnergyRateError[];
    extern const char g_szInvalidFlagSlotError[];
    extern const char g_szNullEntityVelocityError[];
    extern const char g_szInvalidVelocityVectorError[];
    extern const char g_szBoneMergeLockError0[];
    extern const char g_szBoneMergeLockError1[];

    extern void Script_RaiseError(const char* pFmt, ...);
    extern bool C_BaseCombatCharacter_CanUseSharedEnergy(C_BaseEntityAnim* pThis, s32 nAmount);
    extern void* C_BaseCombatCharacter_GetActiveWeaponInSlot(C_BaseEntityAnim* pThis, s32 nSlot);
    extern bool C_BaseCombatCharacter_Weapon_IsUsingOffhand(C_BaseEntityAnim* pThis, s32 nSlot);
    extern void* C_BaseCombatCharacter_GetSelectedWeaponInSlot(C_BaseEntityAnim* pThis, s32 nSlot);
    extern bool C_BaseCombatCharacter_IsWeaponSlotDisabled(C_BaseEntityAnim* pThis, s32 nSlot);
    extern void C_BaseCombatCharacter_ClearOffhand(C_BaseEntityAnim* pThis, s32 nSlot);
    extern C_BaseEntityAnim* C_BaseCombatCharacter_GetActiveWeapon(C_BaseEntityAnim* pThis);
    extern s32 C_BaseAnimating_FindBodygroupByName(C_BaseEntityAnim* pThis, const char* pName);
    extern const char* C_BaseEntity_GetDebugName(C_BaseEntityAnim* pThis);
    extern void C_BaseAnimating_SetLayerMode(C_BaseEntityAnim* pThis, s32 nLayer, s32 nMode);
    extern void C_BaseEntity_UpdateBoneCache(C_BaseEntityAnim* pThis, void* pArg, void* pBoneCache);
    extern bool C_BaseCombatCharacter_CheckWeaponFlag(C_BaseEntityAnim* pThis);
    extern u8 C_BaseViewModel_ShouldDrawBase(C_BaseEntityAnim* pThis);
    extern void C_BaseCombatCharacter_GetEyePosInternal(C_BaseEntityAnim* pThis, Vector* pOut);
    extern void C_BaseEntity_ExtractTransformOrigin(u8* pTransform, Vector* pOut);
    extern void C_BaseGrenade_BaseUpdate(C_BaseEntityAnim* pThis);
    extern void C_BaseGrenade_PostUpdate(C_BaseEntityAnim* pThis);
    extern void DispatchScriptParticleSystem(s32 nEffectIndex, Vector* pOrigin, Vector* pAngles, Vector* pControlPoint);
    extern void C_BaseEntity_RefreshCachedHandle(C_BaseEntityAnim* pThis);
    extern void C_BaseEntity_NotifyProxyRenderMode(C_BaseEntityAnim* pThis, u16 nProxyIndex, u8 nMode);
    extern void C_CollisionProperty_WorldSpaceSurroundingBoundsVec(u8* pCollisionProp, Vector* pMins, Vector* pMaxs);
    extern void C_BaseAnimating_StopSequenceInternal(C_BaseEntityAnim* pThis);
    extern void C_BaseEntity_MarkDirtyFlag(C_BaseEntityAnim* pThis, s32 nFlag);
    extern void C_BaseEntity_RebuildBoneMerge(C_BaseEntityAnim* pThis);
    extern bool Vector_IsValid(const Vector* pVec);
    extern void C_BaseEntity_SetAbsVelocityInternal(C_BaseEntityAnim* pThis, const Vector* pVec);
    extern void C_BaseAnimating_OnVelocityChanged(void* pBaseAnimating);
}

// ============================================================================
// Script-exposed animation & weapon state wrappers
// ============================================================================

// @decomp va=0x1407d4710 symbol=C_BaseCombatCharacter_Script_CanUseSharedEnergy status=cleaned name=C_BaseCombatCharacter::Script_CanUseSharedEnergy subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_Script_CanUseSharedEnergy(C_BaseEntityAnim* pThis, s32 nAmount)
{
    if (nAmount < 0)
    {
        Script_RaiseError("Energy must be positive to use energy. Tried to use %i energy\n");
        return false;
    }
    return C_BaseCombatCharacter_CanUseSharedEnergy(pThis, nAmount);
}

// @decomp va=0x1407cf480 symbol=C_BaseCombatCharacter_Script_GetActiveWeaponInSlot status=cleaned name=C_BaseCombatCharacter::Script_GetActiveWeaponInSlot subsys=animation
extern "C" DECOMP_NOINLINE void* C_BaseCombatCharacter_Script_GetActiveWeaponInSlot(C_BaseEntityAnim* pThis, s32 nSlot)
{
    if (static_cast<u32>(nSlot) >= 3u)
    {
        Script_RaiseError("Invalid active slot specified %d", nSlot);
        return NULL;
    }
    return C_BaseCombatCharacter_GetActiveWeaponInSlot(pThis, nSlot);
}

// @decomp va=0x1407cf640 symbol=C_BaseCombatCharacter_Script_Weapon_IsUsingOffhand status=cleaned name=C_BaseCombatCharacter::Script_Weapon_IsUsingOffhand subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_Script_Weapon_IsUsingOffhand(C_BaseEntityAnim* pThis, s32 nSlot)
{
    if (static_cast<u32>(nSlot) >= 3u)
    {
        Script_RaiseError("IsUsingOffhandWeapon: Invalid weapon slot specified: %d", nSlot);
        return false;
    }
    return C_BaseCombatCharacter_Weapon_IsUsingOffhand(pThis, nSlot);
}

// @decomp va=0x1407cf790 symbol=C_BaseCombatCharacter_Script_GetSelectedWeapon status=cleaned name=C_BaseCombatCharacter::Script_GetSelectedWeapon subsys=animation
extern "C" DECOMP_NOINLINE void* C_BaseCombatCharacter_Script_GetSelectedWeapon(C_BaseEntityAnim* pThis, s32 nSlot)
{
    if (static_cast<u32>(nSlot) >= 3u)
    {
        Script_RaiseError("GetSelectedWeapon: invalid active slot specified %d.", nSlot);
        return NULL;
    }
    return C_BaseCombatCharacter_GetSelectedWeaponInSlot(pThis, nSlot);
}

// @decomp va=0x1407d1350 symbol=C_BaseCombatCharacter_Script_IsWeaponSlotDisabled status=cleaned name=C_BaseCombatCharacter::Script_IsWeaponSlotDisabled subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_Script_IsWeaponSlotDisabled(C_BaseEntityAnim* pThis, s32 nSlot)
{
    if (static_cast<u32>(nSlot) >= 3u)
    {
        Script_RaiseError("IsWeaponSlotDisabled: invalid active slot specified: %d", nSlot);
        return false;
    }
    return C_BaseCombatCharacter_IsWeaponSlotDisabled(pThis, nSlot);
}

// @decomp va=0x1407d0570 symbol=C_BaseCombatCharacter_Script_ClearOffhand status=cleaned name=C_BaseCombatCharacter::Script_ClearOffhand subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseCombatCharacter_Script_ClearOffhand(C_BaseEntityAnim* pThis, s32 nSlot)
{
    if (static_cast<u32>(nSlot) >= 3u)
    {
        Script_RaiseError("ClearOffhand(): Invalid weapon slot specified: %d", nSlot);
        return;
    }
    C_BaseCombatCharacter_ClearOffhand(pThis, nSlot);
}

// @decomp va=0x1407cac30 symbol=C_BaseAnimating_ScriptFindBodygroup status=cleaned name=C_BaseAnimating::ScriptFindBodygroup subsys=animation
extern "C" DECOMP_NOINLINE s32 C_BaseAnimating_ScriptFindBodygroup(C_BaseEntityAnim* pThis, const char* pName)
{
    if (!pName || !pName[0])
    {
        Script_RaiseError("Null string for body group name");
        return -1;
    }
    return C_BaseAnimating_FindBodygroupByName(pThis, pName);
}

// @decomp va=0x1407c17a0 symbol=C_BaseAnimating_ScriptSetDoFaceAnimations status=cleaned name=C_BaseAnimating::ScriptSetDoFaceAnimations subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseAnimating_ScriptSetDoFaceAnimations(C_BaseEntityAnim* pThis, bool bEnable)
{
    if (!pThis->m_bClientSide)
    {
        Script_RaiseError("SetDoFaceAnimations: called on non client side entity %s", C_BaseEntity_GetDebugName(pThis));
        return;
    }
    if (bEnable)
    {
        pThis->m_nAnimFlags |= 0x100u;
    }
    else
    {
        pThis->m_nAnimFlags &= ~0x100u;
    }
}

// @decomp va=0x1407d9b20 symbol=C_BaseEntity_ScriptSetAbsVelocity status=cleaned name=C_BaseEntity::ScriptSetAbsVelocity subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseEntity_ScriptSetAbsVelocity(C_BaseEntityAnim* pThis, const Vector* pVelocity)
{
    if (!pThis)
    {
        Script_RaiseError(g_szNullEntityVelocityError);
    }
    else if (pThis->m_bClientSide)
    {
        goto check_velocity;
    }

    if (!pThis->AllowClientVelocity())
    {
        Script_RaiseError("Client-script cannot call SetVelocity() on a server-created entity");
        return;
    }

check_velocity:
    if (!Vector_IsValid(pVelocity))
    {
        Script_RaiseError(g_szInvalidVelocityVectorError);
        return;
    }

    IPhysicsObjectStub* pPhys = pThis->m_pPhysicsObject;
    if (pPhys && pThis->m_nMoveType == 7)
    {
        pPhys->SetVelocity(pVelocity, NULL);
    }

    C_BaseEntity_SetAbsVelocityInternal(pThis, pVelocity);

    void* pBaseAnimating = pThis->GetBaseAnimating();
    if (pBaseAnimating)
    {
        C_BaseAnimating_OnVelocityChanged(pBaseAnimating);
    }
}

// ============================================================================
// Combat character & animating state accessors
// ============================================================================

// @decomp va=0x1407da5d0 symbol=C_BaseEntity_ResetMoveTypePair status=cleaned name=C_BaseEntity::ResetMoveTypePair subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseEntity_ResetMoveTypePair(C_BaseEntityAnim* pThis)
{
    pThis->m_nMoveType = 0;
    pThis->m_nMoveCollide = 0;
}

// @decomp va=0x1407c4c90 symbol=C_BaseAnimating_SetLayerMode1 status=cleaned name=C_BaseAnimating::SetLayerMode1 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseAnimating_SetLayerMode1(C_BaseEntityAnim* pThis, s32 nLayer)
{
    C_BaseAnimating_SetLayerMode(pThis, nLayer, 1);
}

// @decomp va=0x1407c4ca0 symbol=C_BaseAnimating_SetLayerMode2 status=cleaned name=C_BaseAnimating::SetLayerMode2 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseAnimating_SetLayerMode2(C_BaseEntityAnim* pThis, s32 nLayer)
{
    C_BaseAnimating_SetLayerMode(pThis, nLayer, 2);
}

// @decomp va=0x1407ce550 symbol=C_BaseAnimating_SetAnimFlagBit11 status=cleaned name=C_BaseAnimating::SetAnimFlagBit11 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseAnimating_SetAnimFlagBit11(C_BaseEntityAnim* pThis)
{
    pThis->m_nAnimFlags |= 0x800u;
}

// @decomp va=0x1407d1970 symbol=C_BaseCombatCharacter_IsInCombatState status=cleaned name=C_BaseCombatCharacter::IsInCombatState subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsInCombatState(const C_BaseEntityAnim* pThis)
{
    return pThis->m_nCombatState != 0;
}

// @decomp va=0x1407d1980 symbol=C_BaseCombatCharacter_IsCombatState1 status=cleaned name=C_BaseCombatCharacter::IsCombatState1 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState1(const C_BaseEntityAnim* pThis)
{
    return pThis->m_nCombatState == 1;
}

// @decomp va=0x1407d19b0 symbol=C_BaseCombatCharacter_IsCombatState2Or3 status=cleaned name=C_BaseCombatCharacter::IsCombatState2Or3 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState2Or3(const C_BaseEntityAnim* pThis)
{
    return static_cast<u32>(pThis->m_nCombatState - 2) <= 1u;
}

// @decomp va=0x1407d19c0 symbol=C_BaseCombatCharacter_IsCombatState2 status=cleaned name=C_BaseCombatCharacter::IsCombatState2 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState2(const C_BaseEntityAnim* pThis)
{
    return pThis->m_nCombatState == 2;
}

// @decomp va=0x1407d19d0 symbol=C_BaseCombatCharacter_IsCombatState3 status=cleaned name=C_BaseCombatCharacter::IsCombatState3 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState3(const C_BaseEntityAnim* pThis)
{
    return pThis->m_nCombatState == 3;
}

// @decomp va=0x1407d19e0 symbol=C_BaseCombatCharacter_IsCombatState5 status=cleaned name=C_BaseCombatCharacter::IsCombatState5 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState5(const C_BaseEntityAnim* pThis)
{
    return pThis->m_nCombatState == 5;
}

// @decomp va=0x1407d19f0 symbol=C_BaseCombatCharacter_IsCombatState6Or7 status=cleaned name=C_BaseCombatCharacter::IsCombatState6Or7 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState6Or7(const C_BaseEntityAnim* pThis)
{
    return static_cast<u32>(pThis->m_nCombatState - 6) <= 1u;
}

// @decomp va=0x1407d1990 symbol=C_BaseCombatCharacter_IsCombatState4Or7 status=cleaned name=C_BaseCombatCharacter::IsCombatState4Or7 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState4Or7(const C_BaseEntityAnim* pThis)
{
    s32 nState = pThis->m_nCombatState;
    return nState == 4 || nState == 7;
}

// @decomp va=0x1407d1a00 symbol=C_BaseCombatCharacter_IsCombatState8 status=cleaned name=C_BaseCombatCharacter::IsCombatState8 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState8(const C_BaseEntityAnim* pThis)
{
    return pThis->m_nCombatState == 8;
}

// @decomp va=0x1407d1a10 symbol=C_BaseCombatCharacter_IsCombatState9 status=cleaned name=C_BaseCombatCharacter::IsCombatState9 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState9(const C_BaseEntityAnim* pThis)
{
    return pThis->m_nCombatState == 9;
}

// @decomp va=0x1407d1a20 symbol=C_BaseCombatCharacter_IsCombatState10 status=cleaned name=C_BaseCombatCharacter::IsCombatState10 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState10(const C_BaseEntityAnim* pThis)
{
    return pThis->m_nCombatState == 10;
}

// @decomp va=0x1407d1a30 symbol=C_BaseCombatCharacter_IsCombatState11 status=cleaned name=C_BaseCombatCharacter::IsCombatState11 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState11(const C_BaseEntityAnim* pThis)
{
    return pThis->m_nCombatState == 11;
}

// @decomp va=0x1407d1a40 symbol=C_BaseCombatCharacter_IsCombatState12 status=cleaned name=C_BaseCombatCharacter::IsCombatState12 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatState12(const C_BaseEntityAnim* pThis)
{
    return pThis->m_nCombatState == 12;
}

// @decomp va=0x1407d2880 symbol=C_BaseCombatCharacter_IsCombatStateIdle status=cleaned name=C_BaseCombatCharacter::IsCombatStateIdle subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsCombatStateIdle(const C_BaseEntityAnim* pThis)
{
    return pThis->m_nCombatState == 0;
}

// @decomp va=0x1407d4f40 symbol=C_BaseEntity_HasRenderBit1 status=cleaned name=C_BaseEntity::HasRenderBit1 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseEntity_HasRenderBit1(const C_BaseEntityAnim* pThis)
{
    return ((pThis->m_nRenderBits >> 1) & 1u) != 0;
}

// @decomp va=0x1407dac40 symbol=C_BaseEntity_HasEntityFlagMask status=cleaned name=C_BaseEntity::HasEntityFlagMask subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseEntity_HasEntityFlagMask(const C_BaseEntityAnim* pThis)
{
    return (pThis->m_nEntityFlags & 0x2001u) != 0;
}

// @decomp va=0x1407d4c30 symbol=C_BaseEntity_HasAnimStateBit11 status=cleaned name=C_BaseEntity::HasAnimStateBit11 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseEntity_HasAnimStateBit11(const C_BaseEntityAnim* pThis)
{
    return ((pThis->m_nAnimStateBits >> 11) & 1u) != 0;
}

// @decomp va=0x1407d4c00 symbol=C_BaseEntity_SetAnimStateBit11 status=cleaned name=C_BaseEntity::SetAnimStateBit11 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseEntity_SetAnimStateBit11(C_BaseEntityAnim* pThis, bool bEnable)
{
    if (bEnable)
    {
        pThis->m_nAnimStateBits |= (1u << 11);
    }
    else
    {
        pThis->m_nAnimStateBits &= ~(1u << 11);
    }
}

// @decomp va=0x1407df600 symbol=C_BaseEntity_ForwardBoneCache status=cleaned name=C_BaseEntity::ForwardBoneCache subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseEntity_ForwardBoneCache(C_BaseEntityAnim* pThis, void* pArg)
{
    C_BaseEntity_UpdateBoneCache(pThis, pArg, pThis->m_pBoneCache);
}

// @decomp va=0x1407d4e00 symbol=C_BaseEntity_IsRenderBit11Clear status=cleaned name=C_BaseEntity::IsRenderBit11Clear subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseEntity_IsRenderBit11Clear(const C_BaseEntityAnim* pThis)
{
    return ((pThis->m_nRenderBits >> 11) & 1u) == 0;
}

// @decomp va=0x1407d28a0 symbol=C_BulletsTraceFilter_GetTraceType status=cleaned name=C_BulletsTraceFilter::vfunc_2 subsys=animation
extern "C" DECOMP_NOINLINE u32 C_BulletsTraceFilter_GetTraceType(const C_BulletsTraceFilter* pThis)
{
    return pThis->m_bHitEntities ? 2u : 0u;
}

// @decomp va=0x1407d1410 symbol=C_BaseCombatCharacter_GetWeaponFlagAsInt status=cleaned name=C_BaseCombatCharacter::GetWeaponFlagAsInt subsys=animation
extern "C" DECOMP_NOINLINE s32 C_BaseCombatCharacter_GetWeaponFlagAsInt(C_BaseEntityAnim* pThis)
{
    return static_cast<s32>(C_BaseCombatCharacter_CheckWeaponFlag(pThis));
}

// @decomp va=0x1407d4880 symbol=C_BaseCombatCharacter_SetSharedEnergyCost status=cleaned name=C_BaseCombatCharacter::SetSharedEnergyCost subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseCombatCharacter_SetSharedEnergyCost(C_BaseEntityAnim* pThis, s32 nCost)
{
    pThis->m_nSharedEnergyCost = (nCost > -1) ? nCost : -1;
}

// @decomp va=0x1407d4740 symbol=C_BaseCombatCharacter_AddSharedEnergy status=cleaned name=C_BaseCombatCharacter::AddSharedEnergy subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseCombatCharacter_AddSharedEnergy(C_BaseEntityAnim* pThis, s32 nDelta)
{
    if (nDelta < 0)
    {
        Script_RaiseError(g_szSharedEnergyAddError);
        return;
    }
    s32 nNext = pThis->m_nSharedEnergy + nDelta;
    s32 nMax = pThis->m_nSharedEnergyMax;
    pThis->m_nSharedEnergy = (nMax >= nNext) ? nNext : nMax;
}

// @decomp va=0x1407d4810 symbol=C_BaseCombatCharacter_SetSharedEnergyRate status=cleaned name=C_BaseCombatCharacter::SetSharedEnergyRate subsys=animation
#pragma float_control(precise, on, push)
extern "C" DECOMP_NOINLINE void C_BaseCombatCharacter_SetSharedEnergyRate(C_BaseEntityAnim* pThis, f32 flRate)
{
    if (flRate < 0.0f)
    {
        Script_RaiseError(g_szSharedEnergyRateError, static_cast<f64>(flRate));
        return;
    }
    pThis->m_flSharedEnergyRate = flRate;
}
#pragma float_control(pop)

// @decomp va=0x1407e82a0 symbol=C_BaseViewModel_vfunc_83 status=cleaned name=C_BaseViewModel::vfunc_83 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseViewModel_vfunc_83(C_BaseEntityAnim* pThis)
{
    return C_BaseViewModel_ShouldDrawBase(pThis) != 0;
}

// @decomp va=0x1407d9630 symbol=C_BaseEntity_IsActiveAndNotDormant status=cleaned name=C_BaseEntity::IsActiveAndNotDormant subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseEntity_IsActiveAndNotDormant(const C_BaseEntityAnim* pThis)
{
    if (pThis->m_nEntityFlags & 1u)
    {
        return false;
    }
    return pThis->m_bDormant == 0;
}

// @decomp va=0x1407e18e0 symbol=C_BaseEntity_EnsureSolidType19 status=cleaned name=C_BaseEntity::EnsureSolidType19 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseEntity_EnsureSolidType19(C_BaseEntityAnim* pThis)
{
    if (pThis->m_nSolidType != 19)
    {
        pThis->m_nSolidType = 19;
    }
}

// @decomp va=0x1407fd5d0 symbol=C_TEScriptParticleSystem_PostDataUpdate status=cleaned name=C_TEScriptParticleSystem::vfunc_9 subsys=animation
extern "C" DECOMP_NOINLINE void C_TEScriptParticleSystem_PostDataUpdate(C_TEScriptParticleSystem* pThis)
{
    DispatchScriptParticleSystem(
        pThis->m_nEffectIndex,
        &pThis->m_vecOrigin,
        &pThis->m_vecAngles,
        &pThis->m_vecControlPoint);
}

// @decomp va=0x1407d5780 symbol=C_BaseEntity_IsVisibleToTeam status=cleaned name=C_BaseEntity::IsVisibleToTeam subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseEntity_IsVisibleToTeam(const C_BaseEntityAnim* pThis, s32 nBit)
{
    u32 nMask = pThis->m_nVisibilityMask;
    return !nMask || ((nMask & (1u << nBit)) != 0);
}

// @decomp va=0x1407d8810 symbol=C_BaseEntity_GetSlotValue0 status=cleaned name=C_BaseEntity::GetSlotValue0 subsys=animation
extern "C" DECOMP_NOINLINE s32 C_BaseEntity_GetSlotValue0(const C_BaseEntityAnim* pThis)
{
    if (pThis->m_nSlotMode != 0)
    {
        return -1;
    }
    return pThis->m_nSlotValue0;
}

// @decomp va=0x1407d8830 symbol=C_BaseEntity_GetSlotValue1 status=cleaned name=C_BaseEntity::GetSlotValue1 subsys=animation
extern "C" DECOMP_NOINLINE s32 C_BaseEntity_GetSlotValue1(const C_BaseEntityAnim* pThis)
{
    if (pThis->m_nSlotMode != 1)
    {
        return -1;
    }
    return pThis->m_nSlotValue1;
}

// @decomp va=0x1407dd0c0 symbol=C_BaseEntity_GetSpecialValue status=cleaned name=C_BaseEntity::GetSpecialValue subsys=animation
extern "C" DECOMP_NOINLINE f32 C_BaseEntity_GetSpecialValue(const C_BaseEntityAnim* pThis)
{
    if (pThis->m_bHasSpecialValue)
    {
        return pThis->m_flSpecialValue;
    }
    return 0.0f;
}

// @decomp va=0x1407d47c0 symbol=C_BaseCombatCharacter_SetSharedEnergyMax status=cleaned name=C_BaseCombatCharacter::SetSharedEnergyMax subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseCombatCharacter_SetSharedEnergyMax(C_BaseEntityAnim* pThis, s32 nMax)
{
    if (nMax < 0)
    {
        Script_RaiseError("Total Energy must be positive. Gave %i energy\n");
        return;
    }
    pThis->m_nSharedEnergyMax = nMax;
}

// @decomp va=0x1407d4ac0 symbol=C_BaseCombatCharacter_GetEyePos status=cleaned name=C_BaseCombatCharacter::GetEyePos subsys=animation
extern "C" DECOMP_NOINLINE Vector* C_BaseCombatCharacter_GetEyePos(C_BaseEntityAnim* pThis, Vector* pOut)
{
    C_BaseCombatCharacter_GetEyePosInternal(pThis, pOut);
    return pOut;
}

// @decomp va=0x1407f8880 symbol=C_BaseEntity_HasEffectTimer status=cleaned name=C_BaseEntity::HasEffectTimer subsys=animation
#pragma float_control(precise, on, push)
extern "C" DECOMP_NOINLINE bool C_BaseEntity_HasEffectTimer(const C_BaseEntityAnim* pThis)
{
    return pThis->m_flEffectTimer != 0.0f;
}
#pragma float_control(pop)

// @decomp va=0x1407d4b10 symbol=?GetOriginAlt@C_BaseEntityAnim@@QEBA?AUVector@@XZ status=cleaned name=C_BaseEntity::GetOriginAlt subsys=animation
DECOMP_NOINLINE Vector C_BaseEntityAnim::GetOriginAlt() const
{
    return m_vecOriginAlt;
}

// @decomp va=0x1407d9ed0 symbol=?GetAbsOriginCopy@C_BaseEntityAnim@@QEBA?AUVector@@XZ status=cleaned name=C_BaseEntity::GetAbsOriginCopy subsys=animation
DECOMP_NOINLINE Vector C_BaseEntityAnim::GetAbsOriginCopy() const
{
    return m_vecAbsOrigin;
}

// @decomp va=0x1407d9ef0 symbol=?GetAbsAnglesCopy@C_BaseEntityAnim@@QEBA?AUVector@@XZ status=cleaned name=C_BaseEntity::GetAbsAnglesCopy subsys=animation
DECOMP_NOINLINE Vector C_BaseEntityAnim::GetAbsAnglesCopy() const
{
    return m_vecAbsAngles;
}

// @decomp va=0x1407d4ae0 symbol=?GetOriginFromVFunc@C_BaseEntityAnim@@QEAA?AUVector@@XZ status=cleaned name=C_BaseEntity::GetOriginFromVFunc subsys=animation
DECOMP_NOINLINE Vector C_BaseEntityAnim::GetOriginFromVFunc()
{
    return *GetOriginRef();
}

// @decomp va=0x1407e1da0 symbol=C_BaseGrenade_vfunc_75 status=cleaned name=C_BaseGrenade::vfunc_75 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseGrenade_vfunc_75(C_BaseEntityAnim* pThis)
{
    C_BaseGrenade_BaseUpdate(pThis);
    C_BaseGrenade_PostUpdate(pThis);
}

// @decomp va=0x1407e8de0 symbol=C_BaseEntity_SetScaledAnimParam status=cleaned name=C_BaseEntity::SetScaledAnimParam subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseEntity_SetScaledAnimParam(const ScaledParamSource* pSrc, C_BaseEntityAnim* pDst)
{
    pDst->m_flAnimScale = static_cast<f32>(static_cast<f64>(pSrc->m_flValue) * 0.1);
}

// @decomp va=0x1407d4b80 symbol=C_BaseEntity_GetTransformOrigin status=cleaned name=C_BaseEntity::GetTransformOrigin subsys=animation
extern "C" DECOMP_NOINLINE Vector* C_BaseEntity_GetTransformOrigin(C_BaseEntityAnim* pThis, Vector* pOut)
{
    C_BaseEntity_ExtractTransformOrigin(pThis->m_CollisionProp, pOut);
    return pOut;
}

// @decomp va=0x1407db680 symbol=C_BaseEntity_SetOverlayFlag0 status=cleaned name=C_BaseEntity::SetOverlayFlag0 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseEntity_SetOverlayFlag0(C_BaseEntityAnim* pThis, bool bEnable)
{
    if (bEnable)
    {
        pThis->m_nOverlayFlags |= 1u;
    }
    else
    {
        pThis->m_nOverlayFlags &= ~1u;
    }
}

// @decomp va=0x1407db6a0 symbol=C_BaseEntity_SetOverlayFlag1 status=cleaned name=C_BaseEntity::SetOverlayFlag1 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseEntity_SetOverlayFlag1(C_BaseEntityAnim* pThis, bool bEnable)
{
    if (bEnable)
    {
        pThis->m_nOverlayFlags |= 2u;
    }
    else
    {
        pThis->m_nOverlayFlags &= ~2u;
    }
}

// @decomp va=0x1407db6c0 symbol=C_BaseEntity_SetOverlayFlag2 status=cleaned name=C_BaseEntity::SetOverlayFlag2 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseEntity_SetOverlayFlag2(C_BaseEntityAnim* pThis, bool bEnable)
{
    if (bEnable)
    {
        pThis->m_nOverlayFlags |= 4u;
    }
    else
    {
        pThis->m_nOverlayFlags &= ~4u;
    }
}

// @decomp va=0x1407d9d00 symbol=C_BaseEntity_SetRenderMode status=cleaned name=C_BaseEntity::SetRenderMode subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseEntity_SetRenderMode(C_BaseEntityAnim* pThis, u8 nMode)
{
    pThis->m_nRenderMode = nMode;
    if (pThis->m_bHasProxy)
    {
        C_BaseEntity_NotifyProxyRenderMode(pThis, pThis->m_nProxyIndex, nMode);
    }
}

// @decomp va=0x1407d1eb0 symbol=C_BaseCombatCharacter_StartStanceTimer status=cleaned name=C_BaseCombatCharacter::StartStanceTimer subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseCombatCharacter_StartStanceTimer(C_BaseEntityAnim* pThis, f32 flStartOffset, f32 flDuration)
{
    f32 flStart = flStartOffset + g_pGlobalVars->m_flRealTime;
    pThis->m_flStanceStartTime = flStart;
    pThis->m_flStanceEndTime = flStart + flDuration;
}

// @decomp va=0x1407d2000 symbol=C_BaseCombatCharacter_GetStanceTimeRemaining status=cleaned name=C_BaseCombatCharacter::GetStanceTimeRemaining subsys=animation
extern "C" DECOMP_NOINLINE f32 C_BaseCombatCharacter_GetStanceTimeRemaining(const C_BaseEntityAnim* pThis)
{
    f32 flEnd = pThis->m_flStanceEndTime;
    f32 flNow = g_pGlobalVars->m_flRealTime;
    if (flNow > flEnd)
    {
        return 0.0f;
    }
    return flEnd - flNow;
}

// @decomp va=0x1407d1f90 symbol=C_BaseCombatCharacter_IsStanceTimerActive status=cleaned name=C_BaseCombatCharacter::IsStanceTimerActive subsys=animation
#pragma float_control(precise, on, push)
extern "C" DECOMP_NOINLINE bool C_BaseCombatCharacter_IsStanceTimerActive(const C_BaseEntityAnim* pThis)
{
    if (pThis->m_bDormant)
    {
        return false;
    }
    return pThis->m_flStanceEndTime >= g_pGlobalVars->m_flRealTime;
}
#pragma float_control(pop)

// @decomp va=0x1407d9e70 symbol=C_BaseEntity_GetWorldSpaceMins status=cleaned name=C_BaseEntity::GetWorldSpaceMins subsys=animation
extern "C" DECOMP_NOINLINE Vector* C_BaseEntity_GetWorldSpaceMins(C_BaseEntityAnim* pThis, Vector* pOutMins)
{
    Vector vecUnusedMaxs;
    C_CollisionProperty_WorldSpaceSurroundingBoundsVec(pThis->m_CollisionProp, pOutMins, &vecUnusedMaxs);
    return pOutMins;
}

// @decomp va=0x1407d9ea0 symbol=C_BaseEntity_GetWorldSpaceMaxs status=cleaned name=C_BaseEntity::GetWorldSpaceMaxs subsys=animation
extern "C" DECOMP_NOINLINE Vector* C_BaseEntity_GetWorldSpaceMaxs(C_BaseEntityAnim* pThis, Vector* pOutMaxs)
{
    Vector vecUnusedMins;
    C_CollisionProperty_WorldSpaceSurroundingBoundsVec(pThis->m_CollisionProp, &vecUnusedMins, pOutMaxs);
    return pOutMaxs;
}

// @decomp va=0x1407c3380 symbol=C_BaseAnimating_StopSequence status=cleaned name=C_BaseAnimating::StopSequence subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseAnimating_StopSequence(C_BaseEntityAnim* pThis)
{
    C_BaseAnimating_StopSequenceInternal(pThis);
    pThis->m_bAnimSequenceActive = false;
    C_BaseEntity_MarkDirtyFlag(pThis, 8);
}

// @decomp va=0x1407d4470 symbol=C_BaseCombatCharacter_GetActiveWeaponName status=cleaned name=C_BaseCombatCharacter::GetActiveWeaponName subsys=animation
extern "C" DECOMP_NOINLINE const char* C_BaseCombatCharacter_GetActiveWeaponName(C_BaseEntityAnim* pThis)
{
    C_BaseEntityAnim* pWeapon = C_BaseCombatCharacter_GetActiveWeapon(pThis);
    if (pWeapon)
    {
        const char* pName = pWeapon->m_pWeaponName;
        return (*pName != '\0') ? pName : NULL;
    }
    return NULL;
}

// @decomp va=0x1407dabe0 symbol=C_BaseEntity_GetEffectiveTeamField0 status=cleaned name=C_BaseEntity::GetEffectiveTeamField0 subsys=animation
extern "C" DECOMP_NOINLINE u32 C_BaseEntity_GetEffectiveTeamField0(C_BaseEntityAnim* pThis)
{
    C_BaseEntityAnim* pFollow = pThis->GetFollowTarget();
    if (!pFollow)
    {
        return pThis->m_nTeamField0;
    }
    return pFollow->m_nTeamField0;
}

// @decomp va=0x1407dac10 symbol=C_BaseEntity_GetEffectiveTeamField1 status=cleaned name=C_BaseEntity::GetEffectiveTeamField1 subsys=animation
extern "C" DECOMP_NOINLINE u32 C_BaseEntity_GetEffectiveTeamField1(C_BaseEntityAnim* pThis)
{
    C_BaseEntityAnim* pFollow = pThis->GetFollowTarget();
    if (!pFollow)
    {
        return pThis->m_nTeamField1;
    }
    return pFollow->m_nTeamField1;
}

// @decomp va=0x1407df5b0 symbol=C_BaseEntity_ValidateAndRebuildBoneMerge status=cleaned name=C_BaseEntity::ValidateAndRebuildBoneMerge subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseEntity_ValidateAndRebuildBoneMerge(C_BaseEntityAnim* pThis)
{
    if (pThis->m_bBoneMergeLock1)
    {
        Script_RaiseError(g_szBoneMergeLockError1);
        return;
    }
    if (pThis->m_bBoneMergeLock0)
    {
        Script_RaiseError(g_szBoneMergeLockError0);
        return;
    }
    C_BaseEntity_RebuildBoneMerge(pThis);
}

// @decomp va=0x1407d50d0 symbol=C_BaseEntity_GetSlotFlagSignBit status=cleaned name=C_BaseEntity::GetSlotFlagSignBit subsys=animation
extern "C" DECOMP_NOINLINE bool C_BaseEntity_GetSlotFlagSignBit(const C_BaseEntityAnim* pThis, s32 nSlot)
{
    if (static_cast<u32>(nSlot) <= 7u)
    {
        return (pThis->m_nSlotFlags[nSlot] >> 31) != 0;
    }
    Script_RaiseError(g_szInvalidFlagSlotError, 8, nSlot);
    return false;
}
