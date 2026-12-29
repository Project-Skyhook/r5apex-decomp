// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"

// ============================================================================
// Client animating, combat character, and animation layer structures
// ============================================================================

struct CGlobalVarsAnim
{
    u8 m_Pad0[0x10];
    f32 m_flCurTime;                 // +0x10
    u8 m_Pad1[0x14];
    f32 m_flRealTime;                // +0x28
};

struct CAnimWeaponInfoPtr
{
    u8 m_Pad0[0x264];
    s32 m_nWeaponCategory;           // +0x264
};

struct CAnimWeaponTableEntry
{
    u64 m_nReserved0;
    u64 m_nReserved1;
    CAnimWeaponInfoPtr* m_pInfo;     // +0x10
};

struct CAnimLayerOwner;

struct CAnimLayerSlot
{
    u64 m_nReserved;                 // +0x00
    CAnimLayerOwner* m_pOwner;       // +0x08
    s32 m_nLayerIndex;               // +0x10
    u32 m_nPad14;                    // +0x14
};

struct CAnimLayerOwner
{
    u8 m_Pad0[0x1308];
    CAnimLayerSlot m_Layers[16];     // +0x1308
    u8 m_Pad1[0x80];
    s32 m_nLayerStates[16];          // +0x1508
};

struct IModelRenderableSub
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
    virtual void* GetModel() = 0;    // +0x58 (slot 11)
};

struct IModelInfoStub
{
    virtual void Slot00() = 0;
    virtual void* GetModel(s32 nIndex) = 0;            // +0x08 (slot 1)
    virtual s32 GetModelIndex(const char* pName) = 0;  // +0x10 (slot 2)
    virtual const char* GetModelName(void* pModel) = 0;// +0x18 (slot 3)
};

struct IAnimEntityVTableStub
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
    virtual void Slot76() = 0;
    virtual void Slot77() = 0;
    virtual void Slot78() = 0;
    virtual void Slot79() = 0;
    virtual void Slot7A() = 0;
    virtual void Slot7B() = 0;
    virtual void Slot7C() = 0;
    virtual void Slot7D() = 0;
    virtual void Slot7E() = 0;
    virtual void Slot7F() = 0;
    virtual void Slot80() = 0;
    virtual void Slot81() = 0;
    virtual void Slot82() = 0;
    virtual void Slot83() = 0;
    virtual void Slot84() = 0;
    virtual void Slot85() = 0;
    virtual void Slot86() = 0;
    virtual void Slot87() = 0;
    virtual void Slot88() = 0;
    virtual void Slot89() = 0;
    virtual void Slot8A() = 0;
    virtual void Slot8B() = 0;
    virtual void Slot8C() = 0;
    virtual void Slot8D() = 0;
    virtual void Slot8E() = 0;
    virtual void Slot8F() = 0;
    virtual void Slot90() = 0;
    virtual void Slot91() = 0;
    virtual void Slot92() = 0;
    virtual void Slot93() = 0;
    virtual void Slot94() = 0;
    virtual void Slot95() = 0;
    virtual void Slot96() = 0;
    virtual void Slot97() = 0;
    virtual void Slot98() = 0;
    virtual void Slot99() = 0;
    virtual void Slot9A() = 0;
    virtual void Slot9B() = 0;
    virtual void Slot9C() = 0;
    virtual void Slot9D() = 0;
    virtual void Slot9E() = 0;
    virtual void Slot9F() = 0;
    virtual void SlotA0() = 0;
    virtual void SlotA1() = 0;
    virtual void SlotA2() = 0;
    virtual void SlotA3() = 0;
    virtual void SlotA4() = 0;
    virtual void SlotA5() = 0;
    virtual void SlotA6() = 0;
    virtual void SlotA7() = 0;
    virtual void SlotA8() = 0;
    virtual void SlotA9() = 0;
    virtual void SlotAA() = 0;
    virtual void SlotAB() = 0;
    virtual void SlotAC() = 0;
    virtual void SlotAD() = 0;
    virtual void SlotAE() = 0;
    virtual void SlotAF() = 0;
    virtual void SlotB0() = 0;
    virtual void SlotB1() = 0;
    virtual void SlotB2() = 0;
    virtual void SlotB3() = 0;
    virtual void SlotB4() = 0;
    virtual void SlotB5() = 0;
    virtual void SlotB6() = 0;
    virtual void SlotB7() = 0;
    virtual void SlotB8() = 0;
    virtual void SlotB9() = 0;
    virtual void SlotBA() = 0;
    virtual void SlotBB() = 0;
    virtual void SlotBC() = 0;
    virtual void SlotBD() = 0;
    virtual void SlotBE() = 0;
    virtual void SlotBF() = 0;
    virtual void SlotC0() = 0;
    virtual void* GetAnimEventHandler() = 0; // +0x608 (slot 193)
    virtual void SlotC2() = 0;
    virtual void SlotC3() = 0;
    virtual void SlotC4() = 0;
    virtual void SlotC5() = 0;
    virtual void SlotC6() = 0;
    virtual void SlotC7() = 0;
    virtual void SlotC8() = 0;
    virtual void GetWorldCenter(Vector* pOut) = 0; // +0x648 (slot 201)
};

struct C_BaseAnimatingEnt
{
    void** m_pVTable;                // +0x00
    u64 m_nPad08;
    IModelRenderableSub* m_pRenderable; // +0x10
    u8 m_Pad18[0x260];
    u32 m_nStatusSlots[8];           // +0x278
    u8 m_Pad298[0x38];
    f32 m_flBlendA0;                 // +0x2D0
    f32 m_flBlendB0;                 // +0x2D4
    f32 m_flBlendA1;                 // +0x2D8
    f32 m_flBlendB1;                 // +0x2DC
    f32 m_flBlendA2;                 // +0x2E0
    f32 m_flBlendB2;                 // +0x2E4
    u8 m_Pad2E8[0x98];
    u8 m_bBlendDirty;                // +0x380
    u8 m_Pad381[0x83];
    s32 m_nSkinIndex;                // +0x404
    u8 m_Pad408[0x3F4];
    u8 m_bClientPredicted;           // +0x7FC
    u8 m_Pad7FD[0x66B];
    void* m_pBoneMergeCache;         // +0xE68
    u8 m_PadE70[0x820];
    s32 m_nShieldHealth;             // +0x1690
    u8 m_Pad1694[0x14];
    f32 m_flShieldRegenTime;         // +0x16A8
    u8 m_Pad16AC[0x78];
    s32 m_nWeaponHolsterState;       // +0x1724
    u8 m_Pad1728[0x3C];
    s32 m_nContextActionState;       // +0x1764
    u8 m_Pad1768[0x1084];
    s32 m_nWeaponModeState;          // +0x27EC
    u8 m_Pad27F0[0x1E8];
    u16 m_nWeaponTableIndex;         // +0x29D8
};

extern "C"
{
    extern CGlobalVarsAnim* g_pAnimGlobals;
    extern bool g_bInClientPrediction;
    extern const char* g_pszContextActionNames[];
    extern IModelInfoStub* g_pAnimModelInfo;
    extern CAnimWeaponTableEntry* g_pAnimWeaponTable;

    extern void AnimScript_RaiseError(const char* pFmt, ...);
    extern void Anim_InitBlendTriple(f32 flVal, f32* pA, f32* pB, f32* pC);
    extern void CombatChar_OnWeaponHolsterStateChanged(C_BaseAnimatingEnt* pThis, bool bImmediate);
    extern void Anim_SetModelIndexInternal(C_BaseAnimatingEnt* pThis, s32 nIndex);
    extern void BoneMergeCache_Dtor(void* pCache);
    extern void Anim_MemFreeSized(void* pPtr, u64 nSize);
    extern void Anim_DispatchEvent(void* pHandler, void* a1, void* a2, void* a3, u32 a4);
    extern void Anim_InvalidateBoneCache(void* pEnt, u32 nFlags);
}

// ============================================================================
// Context action state machine transitions
// ============================================================================

// @decomp va=0x1407d26c0 symbol=CombatChar_BeginContextAction8 status=cleaned name=sub_1407d26c0 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_BeginContextAction8(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 0)
    {
        AnimScript_RaiseError("ContextAction_SetInVehicle: Already in the middle of a context action: %s\n", g_pszContextActionNames[nState]);
        return;
    }
    pThis->m_nContextActionState = 8;
}

// @decomp va=0x1407d2730 symbol=CombatChar_BeginContextAction10 status=cleaned name=sub_1407d2730 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_BeginContextAction10(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 0)
    {
        AnimScript_RaiseError("ContextAction_SetFastball: Already in the middle of a context action: %s\n", g_pszContextActionNames[nState]);
        return;
    }
    pThis->m_nContextActionState = 10;
}

// @decomp va=0x1407d27a0 symbol=CombatChar_BeginContextAction11 status=cleaned name=sub_1407d27a0 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_BeginContextAction11(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 0)
    {
        AnimScript_RaiseError("ContextAction_SetReviving: Already in the middle of a context action: %s\n", g_pszContextActionNames[nState]);
        return;
    }
    pThis->m_nContextActionState = 11;
}

// @decomp va=0x1407d2810 symbol=CombatChar_BeginContextAction12 status=cleaned name=sub_1407d2810 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_BeginContextAction12(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 0)
    {
        AnimScript_RaiseError("ContextAction_SetBeingRevived: Already in the middle of a context action: %s\n", g_pszContextActionNames[nState]);
        return;
    }
    pThis->m_nContextActionState = 12;
}

// @decomp va=0x1407d2680 symbol=CombatChar_EndContextAction1 status=cleaned name=sub_1407d2680 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_EndContextAction1(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 1)
    {
        AnimScript_RaiseError("ContextAction_ClearBusy: Not currently in a busy context action: %s\n", g_pszContextActionNames[nState]);
        return;
    }
    pThis->m_nContextActionState = 0;
}

// @decomp va=0x1407d26f0 symbol=CombatChar_EndContextAction8 status=cleaned name=sub_1407d26f0 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_EndContextAction8(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 8)
    {
        AnimScript_RaiseError("ContextAction_ClearInVehicle: Not currently in a vehicle context action: %s\n", g_pszContextActionNames[nState]);
        return;
    }
    pThis->m_nContextActionState = 0;
}

// @decomp va=0x1407d2760 symbol=CombatChar_EndContextAction10 status=cleaned name=sub_1407d2760 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_EndContextAction10(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 10)
    {
        AnimScript_RaiseError("ContextAction_ClearFastball: Not currently in a fastball context action: %s\n", g_pszContextActionNames[nState]);
        return;
    }
    pThis->m_nContextActionState = 0;
}

// @decomp va=0x1407d27d0 symbol=CombatChar_EndContextAction11 status=cleaned name=sub_1407d27d0 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_EndContextAction11(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 11)
    {
        AnimScript_RaiseError("ContextAction_ClearReviving: Not currently in a reviving context action: %s\n", g_pszContextActionNames[nState]);
        return;
    }
    pThis->m_nContextActionState = 0;
}

// @decomp va=0x1407d2840 symbol=CombatChar_EndContextAction12 status=cleaned name=sub_1407d2840 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_EndContextAction12(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 12)
    {
        AnimScript_RaiseError("ContextAction_ClearBeingRevived: Not currently in a being-reviving context action: %s\n", g_pszContextActionNames[nState]);
        return;
    }
    pThis->m_nContextActionState = 0;
}

// @decomp va=0x1407d24b0 symbol=CombatChar_BeginMeleeExecAttack status=cleaned name=shared_vfunc_7d24b0 subsys=animation
extern "C" DECOMP_NOINLINE bool CombatChar_BeginMeleeExecAttack(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 0)
    {
        AnimScript_RaiseError("Already performing a context action: %s\n", g_pszContextActionNames[nState]);
        return false;
    }
    pThis->m_nContextActionState = 2;
    return true;
}

// @decomp va=0x1407d2500 symbol=CombatChar_BeginMeleeExecTarget status=cleaned name=shared_vfunc_7d2500 subsys=animation
extern "C" DECOMP_NOINLINE bool CombatChar_BeginMeleeExecTarget(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 0)
    {
        AnimScript_RaiseError("Already performing a context action: %s\n", g_pszContextActionNames[nState]);
        return false;
    }
    pThis->m_nContextActionState = 3;
    return true;
}

// @decomp va=0x1407d2550 symbol=CombatChar_EndMeleeExecAttack status=cleaned name=shared_vfunc_7d2550 subsys=animation
extern "C" DECOMP_NOINLINE bool CombatChar_EndMeleeExecAttack(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 2)
    {
        AnimScript_RaiseError("Not currently in melee execution attacking mode: %s", g_pszContextActionNames[nState]);
        return false;
    }
    pThis->m_nContextActionState = 0;
    return true;
}

// @decomp va=0x1407d25a0 symbol=CombatChar_EndMeleeExecTarget status=cleaned name=shared_vfunc_7d25a0 subsys=animation
extern "C" DECOMP_NOINLINE bool CombatChar_EndMeleeExecTarget(C_BaseAnimatingEnt* pThis)
{
    s32 nState = pThis->m_nContextActionState;
    if (nState != 3)
    {
        AnimScript_RaiseError("Not currently in melee execution target mode: %s", g_pszContextActionNames[nState]);
        return false;
    }
    pThis->m_nContextActionState = 0;
    return true;
}

// ============================================================================
// Combat character & animating script queries/setters
// ============================================================================

// @decomp va=0x1407d9cc0 symbol=BaseAnimating_GetModelNameOut status=cleaned name=sub_1407d9cc0 subsys=animation
extern "C" DECOMP_NOINLINE const char** BaseAnimating_GetModelNameOut(C_BaseAnimatingEnt* pThis, const char** ppOut)
{
    IModelRenderableSub* pRend = reinterpret_cast<IModelRenderableSub*>(&pThis->m_pRenderable);
    void* pModel = pRend->GetModel();
    *ppOut = g_pAnimModelInfo->GetModelName(pModel);
    return ppOut;
}

// @decomp va=0x1407d48a0 symbol=CombatChar_IsWeaponMode2 status=cleaned name=sub_1407d48a0 subsys=animation
extern "C" DECOMP_NOINLINE bool CombatChar_IsWeaponMode2(C_BaseAnimatingEnt* pThis)
{
    s32 nMode = pThis->m_nWeaponModeState;
    if (nMode != 0)
        return nMode == 2;
    return g_pAnimWeaponTable[pThis->m_nWeaponTableIndex].m_pInfo->m_nWeaponCategory == 1;
}

// @decomp va=0x1407d5660 symbol=BaseAnimating_SetBlendGroupA status=cleaned name=sub_1407d5660 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_SetBlendGroupA(C_BaseAnimatingEnt* pThis, f32 flVal)
{
    Anim_InitBlendTriple(flVal, &pThis->m_flBlendA0, &pThis->m_flBlendA1, &pThis->m_flBlendA2);
    pThis->m_bBlendDirty = 1;
}

// @decomp va=0x1407d56a0 symbol=BaseAnimating_SetBlendGroupB status=cleaned name=sub_1407d56a0 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_SetBlendGroupB(C_BaseAnimatingEnt* pThis, f32 flVal)
{
    Anim_InitBlendTriple(flVal, &pThis->m_flBlendB0, &pThis->m_flBlendB1, &pThis->m_flBlendB2);
    pThis->m_bBlendDirty = 1;
}

// @decomp va=0x1407d4f50 symbol=BaseAnimating_GetStatusSlotByte0 status=cleaned name=sub_1407d4f50 subsys=animation
extern "C" DECOMP_NOINLINE u32 BaseAnimating_GetStatusSlotByte0(C_BaseAnimatingEnt* pThis, s32 nSlot)
{
    if (static_cast<u32>(nSlot) <= 7u)
        return static_cast<u8>(pThis->m_nStatusSlots[nSlot]);
    AnimScript_RaiseError("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, nSlot);
    return 0;
}

// @decomp va=0x1407d4f90 symbol=BaseAnimating_GetStatusSlotByte1 status=cleaned name=sub_1407d4f90 subsys=animation
extern "C" DECOMP_NOINLINE u32 BaseAnimating_GetStatusSlotByte1(C_BaseAnimatingEnt* pThis, s32 nSlot)
{
    if (static_cast<u32>(nSlot) <= 7u)
        return static_cast<u8>(pThis->m_nStatusSlots[nSlot] >> 8);
    AnimScript_RaiseError("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, nSlot);
    return 0;
}

// @decomp va=0x1407d5090 symbol=BaseAnimating_GetStatusSlotBit30 status=cleaned name=sub_1407d5090 subsys=animation
extern "C" DECOMP_NOINLINE bool BaseAnimating_GetStatusSlotBit30(C_BaseAnimatingEnt* pThis, s32 nSlot)
{
    if (static_cast<u32>(nSlot) <= 7u)
        return ((pThis->m_nStatusSlots[nSlot] >> 30) & 1u) != 0;
    AnimScript_RaiseError("Highlight: context ID should be >= 0 and < %d. Actual value is %d.\n", 8, nSlot);
    return false;
}

// @decomp va=0x1407dbc30 symbol=BaseAnimating_SetSkinIndex status=cleaned name=sub_1407dbc30 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_SetSkinIndex(C_BaseAnimatingEnt* pThis, s32 nSkin)
{
    if (nSkin < 0)
    {
        AnimScript_RaiseError("pass through flags must be positive not %i. Setting to 0 instead\n");
        static_cast<volatile s32&>(pThis->m_nSkinIndex) = 0;
        return;
    }
    pThis->m_nSkinIndex = nSkin;
}

// @decomp va=0x1407d1870 symbol=CombatChar_WeaponEnableImmediate status=cleaned name=sub_1407d1870 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_WeaponEnableImmediate(C_BaseAnimatingEnt* pThis)
{
    if (pThis->m_bClientPredicted && !g_bInClientPrediction)
    {
        AnimScript_RaiseError("Cannot be called from non-predicted client script");
        return;
    }
    if (pThis->m_nWeaponHolsterState != 0)
    {
        pThis->m_nWeaponHolsterState = 0;
        CombatChar_OnWeaponHolsterStateChanged(pThis, true);
    }
}

// @decomp va=0x1407d18b0 symbol=CombatChar_WeaponDisableImmediate status=cleaned name=sub_1407d18b0 subsys=animation
extern "C" DECOMP_NOINLINE void CombatChar_WeaponDisableImmediate(C_BaseAnimatingEnt* pThis)
{
    if (pThis->m_bClientPredicted && !g_bInClientPrediction)
    {
        AnimScript_RaiseError("Cannot be called from non-predicted client script");
        return;
    }
    if (pThis->m_nWeaponHolsterState != 2)
    {
        pThis->m_nWeaponHolsterState = 2;
        CombatChar_OnWeaponHolsterStateChanged(pThis, true);
    }
}

// @decomp va=0x1407d4770 symbol=BaseAnimating_DrainShieldHealth status=cleaned name=sub_1407d4770 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_DrainShieldHealth(C_BaseAnimatingEnt* pThis, s32 nAmount)
{
    if (nAmount < 0)
    {
        AnimScript_RaiseError("Energy must be positive to take energy. Tried to take %i energy\n");
        return;
    }
    s32 nNext = pThis->m_nShieldHealth - nAmount;
    pThis->m_nShieldHealth = (nNext >= 0) ? nNext : 0;
    pThis->m_flShieldRegenTime = g_pAnimGlobals->m_flRealTime;
}

// @decomp va=0x1407d9a30 symbol=BaseAnimating_CopyWorldCenter status=cleaned name=sub_1407d9a30 subsys=animation
extern "C" DECOMP_NOINLINE Vector* BaseAnimating_CopyWorldCenter(IAnimEntityVTableStub* pThis, Vector* pOut)
{
    Vector vTemp;
    pThis->GetWorldCenter(&vTemp);
    pOut->x = vTemp.x;
    pOut->y = vTemp.y;
    pOut->z = vTemp.z;
    return pOut;
}

// @decomp va=0x1407dbfa0 symbol=BaseAnimating_SetModelByName status=cleaned name=sub_1407dbfa0 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_SetModelByName(C_BaseAnimatingEnt* pThis, const char* pszModelName)
{
    s32 nIndex = 0;
    if (pszModelName && pszModelName[0] != '\0')
    {
        nIndex = g_pAnimModelInfo->GetModelIndex(pszModelName);
        if (nIndex < 0)
            nIndex = 0;
    }
    Anim_SetModelIndexInternal(pThis, nIndex);
}

// @decomp va=0x1407c6610 symbol=BaseAnimating_DestroyBoneMergeCache status=cleaned name=sub_1407c6610 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_DestroyBoneMergeCache(C_BaseAnimatingEnt* pThis)
{
    void* pCache = pThis->m_pBoneMergeCache;
    if (pCache)
    {
        BoneMergeCache_Dtor(pCache);
        Anim_MemFreeSized(pCache, 0x15A0u);
        pThis->m_pBoneMergeCache = nullptr;
    }
}

// @decomp va=0x1407d4340 symbol=BaseAnimating_ForwardAnimEvent status=cleaned name=shared_vfunc_7d4340 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_ForwardAnimEvent(void* /*pThis*/, void* a1, void* a2, IAnimEntityVTableStub* pTarget, void* a3, u32 a4)
{
    void* pHandler = pTarget->GetAnimEventHandler();
    if (pHandler)
    {
        Anim_DispatchEvent(pHandler, a1, a2, a3, a4);
    }
}

// @decomp va=0x1407c10d0 symbol=BaseAnimating_SetAnimLayerState status=cleaned name=sub_1407c10d0 subsys=animation
extern "C" DECOMP_NOINLINE void BaseAnimating_SetAnimLayerState(CAnimLayerOwner* pThis, s32 nSlot, s32 nState)
{
    CAnimLayerSlot* pSlot = &pThis->m_Layers[nSlot];
    s64 nIdx = pSlot->m_nLayerIndex;
    CAnimLayerOwner* pOwner = pSlot->m_pOwner;
    s32 nPrev = pOwner->m_nLayerStates[nIdx];
    if (nPrev != nState)
    {
        pOwner->m_nLayerStates[nIdx] = nState;
        if (nPrev == 9 || nState == 9)
        {
            Anim_InvalidateBoneCache(pSlot->m_pOwner, 0x10u);
        }
    }
}
