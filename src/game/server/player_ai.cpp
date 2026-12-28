// Server-side player, scriptmover, NPC, and save/restore utility functions.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct ISaveRestoreScript
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void v0c() = 0; virtual void v0d() = 0; virtual void v0e() = 0; virtual void v0f() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v1a() = 0; virtual void v1b() = 0;
    virtual void v1c() = 0; virtual void v1d() = 0; virtual void v1e() = 0; virtual void v1f() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void RestoreScript(void* pVal) = 0; // +0x140
    virtual void v29() = 0; virtual void v2a() = 0; virtual void v2b() = 0; virtual void v2c() = 0;
    virtual void v2d() = 0; virtual void v2e() = 0; virtual void v2f() = 0; virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void SaveScript(void* pVal) = 0;    // +0x190
};

struct CScriptMover
{
    u8 pad_00[0x13c0];
    s32 m_nMoveMode;                // +0x13c0
    u8 pad_13c4[0x0c];
    f32 m_flParamD0;                // +0x13d0
    f32 m_flParamD4;                // +0x13d4
    u8 pad_13d8[0x0c];
    f32 m_flParamE4;                // +0x13e4
    u32 pad_13e8;
    f32 m_flParamEC;                // +0x13ec
    f32 m_flParamF0;                // +0x13f0
    f32 m_flParamF4;                // +0x13f4
    u8 m_bFlagF8;                   // +0x13f8
    u8 pad_13f9[0x0f];
    f32 m_flParam1408;              // +0x1408
    f32 m_flParam140C;              // +0x140c
    u8 pad_1410[0x1bc];
    u8 m_bPhysicsMovement;          // +0x15cc
};

struct CNPC_Flyer
{
    u8 pad_00[0x5b40];
    s32 m_nSettingsIndex;           // +0x5b40
};

struct NPCSettingsBlock
{
    u8 pad_00[0x150];
    u8 m_SubBlock[0x1534];          // +0x150
    f32 m_flFlySpeed;               // +0x1684
    u8 pad_1688[0x788];
}; // size 0x1e10

struct HullBoundsEntry
{
    u8 pad_00[0x10];
    f32 minX;                       // +0x10
    f32 minY;                       // +0x14
    f32 minZ;                       // +0x18
    f32 maxX;                       // +0x1c
    f32 maxY;                       // +0x20
    f32 maxZ;                       // +0x24
    u8 pad_28[0x18];
}; // size 0x40

struct CAI_HullEntity
{
    u8 pad_00[0x15f4];
    s32 m_eHull;                    // +0x15f4
};

struct IAI_ComponentDelegate
{
    virtual bool CheckA() = 0;      // +0x00
    virtual bool CheckB() = 0;      // +0x08
    virtual bool CheckC() = 0;      // +0x10
    virtual bool CheckD() = 0;      // +0x18
};

struct CAI_ComponentWrapper
{
    void* vtable;
    IAI_ComponentDelegate* m_pDelegate; // +0x08
};

struct IAI_OverrideBehavior
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0;
    virtual s32 MethodSlot5() = 0;  // +0x28
    virtual void v06() = 0; virtual void v07() = 0; virtual void v08() = 0; virtual void v09() = 0;
    virtual void v0a() = 0; virtual void v0b() = 0; virtual void v0c() = 0; virtual void v0d() = 0;
    virtual void v0e() = 0; virtual void v0f() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual s32 MethodSlot21() = 0; // +0xa8
};

struct CAI_ActorWithBehavior
{
    u8 pad_00[0x5a08];
    IAI_OverrideBehavior* m_pBehavior; // +0x5a08
};

struct CBaseEntityHandleHolder
{
    u8 pad_00[0x6788];
    u32 m_hTargetA;                 // +0x6788
    u8 pad_678c[0x5f4];
    u32 m_hTargetB;                 // +0x6d80
};

struct IHandleEntityRef
{
    void* vtable;
    u32 m_RefEHandle;               // +0x08
};

extern "C" NPCSettingsBlock* g_pNPCSettingsArray;
extern "C" HullBoundsEntry g_HullBoundsTable[];

extern "C" QAngle* CPlayer_EyeAngles(void* player, QAngle* outAngles);
extern "C" void AngleVectors_Forward(const QAngle* angles, Vector* outForward);
extern "C" void Script_RaiseError(const char* fmt, ...);
extern "C" void CPlayer_TakeWeaponByIndexInternal(void* player, s32 slotType, s32 index, bool bNow);
extern "C" s32 CAI_Actor_BaseMethod5(CAI_ActorWithBehavior* self);
extern "C" s32 CAI_Actor_BaseMethod21(CAI_ActorWithBehavior* self);

// @decomp va=0x140d88e90 symbol=C_Player_GetAimDirection status=cleaned name=C_Player::GetAimDirection subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* C_Player_GetAimDirection(void* self, Vector* outDir)
{
    QAngle angles;
    CPlayer_EyeAngles(self, &angles);
    AngleVectors_Forward(&angles, outDir);
    return outDir;
}

// @decomp va=0x140dc5f90 symbol=CPlayer_TakeNormalWeaponByIndex status=cleaned name=CPlayer::vfunc_339 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_TakeNormalWeaponByIndex(void* self, u32 index)
{
    if (index <= 8u)
    {
        CPlayer_TakeWeaponByIndexInternal(self, 0, (s32)index, false);
        return;
    }
    Script_RaiseError("TakeNormalWeaponByIndexNow: Invalid normal weapon index [%d].  Range is [0, %d]", index, 8);
}

// @decomp va=0x140dc5fc0 symbol=CPlayer_TakeNormalWeaponByIndexNow status=cleaned name=CPlayer::vfunc_338 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_TakeNormalWeaponByIndexNow(void* self, u32 index)
{
    if (index <= 8u)
    {
        CPlayer_TakeWeaponByIndexInternal(self, 0, (s32)index, true);
        return;
    }
    Script_RaiseError("TakeNormalWeaponByIndexNow: Invalid normal weapon index [%d].  Range is [0, %d]", index, 8);
}

// @decomp va=0x140d0ca00 symbol=HSCRIPTSaveRestoreOps_Save status=cleaned name=HSCRIPTSaveRestoreOps::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void HSCRIPTSaveRestoreOps_Save(void* self, void** ppVal, ISaveRestoreScript* pSave)
{
    (void)self;
    pSave->SaveScript(*ppVal);
}

// @decomp va=0x140d0ca10 symbol=HSCRIPTSaveRestoreOps_Restore status=cleaned name=HSCRIPTSaveRestoreOps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void HSCRIPTSaveRestoreOps_Restore(void* self, void** ppVal, ISaveRestoreScript* pRestore)
{
    (void)self;
    pRestore->RestoreScript(*ppVal);
}

// @decomp va=0x140c1f980 symbol=CScriptMover_SetPhysParamD4 status=cleaned name=CScriptMover::SetPhysParamD4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CScriptMover_SetPhysParamD4(CScriptMover* self, f32 val)
{
    if (!self->m_bPhysicsMovement)
    {
        Script_RaiseError("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    self->m_flParamD4 = val;
}

// @decomp va=0x140c1fc50 symbol=CScriptMover_SetPhysParamF4 status=cleaned name=CScriptMover::SetPhysParamF4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CScriptMover_SetPhysParamF4(CScriptMover* self, f32 val)
{
    if (!self->m_bPhysicsMovement)
    {
        Script_RaiseError("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    self->m_flParamF4 = val;
}

// @decomp va=0x140c1fcb0 symbol=CScriptMover_SetPhysParamE4 status=cleaned name=CScriptMover::SetPhysParamE4 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CScriptMover_SetPhysParamE4(CScriptMover* self, f32 val)
{
    if (!self->m_bPhysicsMovement)
    {
        Script_RaiseError("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    self->m_flParamE4 = val;
}

// @decomp va=0x140c1fe30 symbol=CScriptMover_SetPhysParamEC status=cleaned name=CScriptMover::SetPhysParamEC subsys=server_and_world
extern "C" DECOMP_NOINLINE void CScriptMover_SetPhysParamEC(CScriptMover* self, f32 val)
{
    if (!self->m_bPhysicsMovement)
    {
        Script_RaiseError("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    self->m_flParamEC = val;
}

// @decomp va=0x140c1ff90 symbol=CScriptMover_SetPhysParam1408 status=cleaned name=CScriptMover::SetPhysParam1408 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CScriptMover_SetPhysParam1408(CScriptMover* self, f32 val)
{
    if (!self->m_bPhysicsMovement)
    {
        Script_RaiseError("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    self->m_flParam1408 = val;
}

// @decomp va=0x140c1fff0 symbol=CScriptMover_SetPhysParam140C status=cleaned name=CScriptMover::SetPhysParam140C subsys=server_and_world
extern "C" DECOMP_NOINLINE void CScriptMover_SetPhysParam140C(CScriptMover* self, f32 val)
{
    if (!self->m_bPhysicsMovement)
    {
        Script_RaiseError("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    self->m_flParam140C = val;
}

// @decomp va=0x140d6e950 symbol=CNPC_Flyer_GetFlySpeed status=cleaned name=CNPC_Flyer::vfunc_478 subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CNPC_Flyer_GetFlySpeed(CNPC_Flyer* self)
{
    return g_pNPCSettingsArray[self->m_nSettingsIndex].m_flFlySpeed;
}

// @decomp va=0x140d2a7c0 symbol=CAI_BaseNPC_GetSettingsSubBlock status=cleaned name=CAI_BaseNPC::GetSettingsSubBlock subsys=server_and_world
extern "C" DECOMP_NOINLINE void** CAI_BaseNPC_GetSettingsSubBlock(CNPC_Flyer* self, void** outPtr)
{
    *outPtr = &g_pNPCSettingsArray[self->m_nSettingsIndex].m_SubBlock;
    return outPtr;
}

// @decomp va=0x140d2a8d0 symbol=CAI_BaseNPC_GetHullWidth status=cleaned name=CAI_BaseNPC::GetHullWidth subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CAI_BaseNPC_GetHullWidth(CAI_HullEntity* self)
{
    HullBoundsEntry* entry = &g_HullBoundsTable[self->m_eHull];
    return entry->maxX - entry->minX;
}

// @decomp va=0x140d2a8f0 symbol=CAI_BaseNPC_GetHullDepth status=cleaned name=CAI_BaseNPC::GetHullDepth subsys=server_and_world
extern "C" DECOMP_NOINLINE f32 CAI_BaseNPC_GetHullDepth(CAI_HullEntity* self)
{
    HullBoundsEntry* entry = &g_HullBoundsTable[self->m_eHull];
    return entry->maxY - entry->minY;
}

// @decomp va=0x140d2a510 symbol=CAI_ComponentWrapper_CheckA status=cleaned name=CAI_ComponentWrapper::CheckA subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CAI_ComponentWrapper_CheckA(CAI_ComponentWrapper* self)
{
    return self->m_pDelegate && self->m_pDelegate->CheckA();
}

// @decomp va=0x140d2a540 symbol=CAI_ComponentWrapper_CheckB status=cleaned name=CAI_ComponentWrapper::CheckB subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CAI_ComponentWrapper_CheckB(CAI_ComponentWrapper* self)
{
    return self->m_pDelegate && self->m_pDelegate->CheckB();
}

// @decomp va=0x140d2a570 symbol=CAI_ComponentWrapper_CheckC status=cleaned name=CAI_ComponentWrapper::CheckC subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CAI_ComponentWrapper_CheckC(CAI_ComponentWrapper* self)
{
    return self->m_pDelegate && self->m_pDelegate->CheckC();
}

// @decomp va=0x140d2a5a0 symbol=CAI_ComponentWrapper_CheckD status=cleaned name=CAI_ComponentWrapper::CheckD subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CAI_ComponentWrapper_CheckD(CAI_ComponentWrapper* self)
{
    return self->m_pDelegate && self->m_pDelegate->CheckD();
}

// @decomp va=0x140d2ab80 symbol=CAI_Actor_DispatchSlot5 status=cleaned name=CAI_Actor::DispatchSlot5 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CAI_Actor_DispatchSlot5(CAI_ActorWithBehavior* self)
{
    if (self->m_pBehavior)
        return self->m_pBehavior->MethodSlot5();
    return CAI_Actor_BaseMethod5(self);
}

// @decomp va=0x140d71a90 symbol=CAI_Actor_DispatchSlot21 status=cleaned name=CAI_Actor::DispatchSlot21 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CAI_Actor_DispatchSlot21(CAI_ActorWithBehavior* self)
{
    if (self->m_pBehavior)
        return self->m_pBehavior->MethodSlot21();
    return CAI_Actor_BaseMethod21(self);
}

// @decomp va=0x140d2cde0 symbol=CAI_BaseNPC_SetTargetHandleA status=cleaned name=CAI_BaseNPC::SetTargetHandleA subsys=server_and_world
extern "C" DECOMP_NOINLINE void CAI_BaseNPC_SetTargetHandleA(CBaseEntityHandleHolder* self, IHandleEntityRef* ent)
{
    self->m_hTargetA = ent ? ent->m_RefEHandle : 0xFFFFFFFFu;
}

// @decomp va=0x140dd5f00 symbol=CPlayer_SetTargetHandleB status=cleaned name=CPlayer::SetTargetHandleB subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_SetTargetHandleB(CBaseEntityHandleHolder* self, IHandleEntityRef* ent)
{
    self->m_hTargetB = ent ? ent->m_RefEHandle : 0xFFFFFFFFu;
}
