// Shared projectile, ODE physics geometry, particle operator, and weapon script helpers.

#include "vscript/script_receiver.h"
#include "mathlib/vector.h"

struct CPhysicsWorld_PS
{
    s32 m_nWorldId;             // +0x00
    u8 pad_04[0x9c];
    s32 m_nStepToken;           // +0xa0
};

struct CPhysicsVObj_PS
{
    void* vtable;               // +0x00
};

struct C_BaseProjectile_PS
{
    u8 pad_00[0x1330];
    u8* m_pWeaponInfo;          // +0x1330
};

struct CProjectileKeyOut_PS
{
    u64 m_qFirst;               // +0x00
    u32 pad_08;
    u32 m_nFlags;               // +0x0c
};

struct CParticleOpParams6_PS
{
    u8 pad_00[0x70];
    u32 m_nParams[6];           // +0x70..+0x84
};

struct C_INIT_RingWave_PS
{
    u8 pad_00[0x78];
    s32 m_nControlPoint;        // +0x78
    u8 pad_7c[0x28];
    s32 m_nOverrideCP;          // +0xa4
    s32 m_nOverrideCP2;         // +0xa8
};

struct C_INIT_InitialRepulsionVelocity_PS
{
    u8 pad_00[0x118];
    s32 m_nControlPoint;        // +0x118
    u8 m_bUsePerParticle;       // +0x11c
    u8 pad_11d[0x08];
    u8 m_bUseNextCP;            // +0x125
};

struct IParticleQuery_PS
{
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0; virtual void v0a() = 0; virtual void v0b() = 0;
    virtual void BeginTraceBatch(void* pStart, s64 count) = 0; // +0x60
};

struct CParticleMgr_PS
{
    u8 pad_00[0x1a0];
    IParticleQuery_PS* m_pQuery; // +0x1a0
};

struct C_OP_WorldTraceConstraint_PS
{
    u8 pad_00[0x70];
    s32 m_nCollisionMode;       // +0x70
};

struct CParticleCollection_PS
{
    u8 pad_00[0xa0];
    s32 m_nActiveParticles;     // +0xa0
};

struct CTraceScratch_PS
{
    u32* m_pStart;              // +0x00
    u32* m_pEnd;                // +0x08
    u32 m_Data[1];              // +0x10
};

extern "C" void* g_vtable_CPhysicsBase_PS[];
extern "C" void* g_vtable_IPhysicsObject_PS[];

extern "C" void OperatorDeleteSized_PS(void* ptr, size_t sz);
extern "C" void Script_RaiseError_PS(const char* fmt, ...);
extern "C" void* KeyValues_FindKey_PS(void* kv, const char* key, bool bCreate);
extern "C" void KeyValues_ReadOut_PS(void* kv, CProjectileKeyOut_PS* out);
extern "C" void CPhysicsWorld_BeginStep_PS(CPhysicsWorld_PS* self, s32 arg2, s32 worldId);
extern "C" s32 CPhysicsWorld_EndStep_PS(CPhysicsWorld_PS* self, s32 token);

// @decomp va=0x140a6ebb0 symbol=CPhysicsBase_ScalarDeletingDtor status=cleaned name=CPhysicsBase::ScalarDeletingDtor subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CPhysicsVObj_PS* CPhysicsBase_ScalarDeletingDtor(CPhysicsVObj_PS* self, u32 flags)
{
    self->vtable = g_vtable_CPhysicsBase_PS;
    if (flags & 1)
        OperatorDeleteSized_PS(self, 0x20);
    return self;
}

// @decomp va=0x140a6f070 symbol=IPhysicsObject_ScalarDeletingDtor status=cleaned name=IPhysicsObject::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CPhysicsVObj_PS* IPhysicsObject_ScalarDeletingDtor(CPhysicsVObj_PS* self, u32 flags)
{
    self->vtable = g_vtable_IPhysicsObject_PS;
    if (flags & 1)
        OperatorDeleteSized_PS(self, 0x08);
    return self;
}

// @decomp va=0x140a85230 symbol=CPhysicsWorld_StepSlot status=cleaned name=CPhysicsWorld::StepSlot subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPhysicsWorld_StepSlot(CPhysicsWorld_PS* self, s32 arg2)
{
    CPhysicsWorld_BeginStep_PS(self, arg2, self->m_nWorldId);
    self->m_nStepToken = CPhysicsWorld_EndStep_PS(self, self->m_nStepToken);
}

// @decomp va=0x1409e5630 symbol=C_BaseProjectile_GetWeaponClassName status=cleaned name=C_BaseProjectile::GetWeaponClassName subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE const char* C_BaseProjectile_GetWeaponClassName(C_BaseProjectile_PS* self)
{
    u8* info = self->m_pWeaponInfo;
    if (!info)
    {
        Script_RaiseError_PS("Projectile does not have a weapon class set.");
        return NULL;
    }
    return (const char*)(info + 6);
}

// @decomp va=0x1409e4010 symbol=C_BaseProjectile_FindKeyData status=cleaned name=C_BaseProjectile::FindKeyData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CProjectileKeyOut_PS* C_BaseProjectile_FindKeyData(
    C_BaseProjectile_PS* self,
    CProjectileKeyOut_PS* out,
    const char* keyName)
{
    u8* info = self->m_pWeaponInfo;
    out->m_nFlags = 0;
    out->m_qFirst = 0;
    void* kv = KeyValues_FindKey_PS(*(void**)(info + 0x4560), keyName, false);
    if (kv)
        KeyValues_ReadOut_PS(kv, out);
    return out;
}

// @decomp va=0x140aac2b0 symbol=CParticleOp_CopyParams6 status=cleaned name=CParticleOp::CopyParams6 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CParticleOp_CopyParams6(void* unused, CParticleOpParams6_PS* dst, const u32* src)
{
    (void)unused;
    dst->m_nParams[0] = src[0];
    dst->m_nParams[1] = src[1];
    dst->m_nParams[2] = src[2];
    dst->m_nParams[3] = src[3];
    dst->m_nParams[4] = src[4];
    dst->m_nParams[5] = src[5];
}

// @decomp va=0x140aaf7a0 symbol=C_INIT_RingWave_GetControlPointMask status=cleaned name=C_INIT_RingWave::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_RingWave_GetControlPointMask(C_INIT_RingWave_PS* self)
{
    u64 mask = 1ull << self->m_nControlPoint;
    if (self->m_nOverrideCP != -1)
        mask |= (1ull << self->m_nOverrideCP);
    if (self->m_nOverrideCP2 != -1)
        mask |= (1ull << self->m_nOverrideCP2);
    return mask;
}

// @decomp va=0x140abae20 symbol=C_INIT_InitialRepulsionVelocity_GetControlPointMask status=cleaned name=C_INIT_InitialRepulsionVelocity::vfunc_9 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u64 C_INIT_InitialRepulsionVelocity_GetControlPointMask(C_INIT_InitialRepulsionVelocity_PS* self)
{
    if (self->m_bUsePerParticle)
        return 0;
    u64 mask = 1ull << self->m_nControlPoint;
    if (self->m_bUseNextCP)
        mask |= (1ull << (self->m_nControlPoint + 1));
    return mask;
}

extern "C" void VoidCall_1403CC3D0(void* ent);
extern "C" void Hud_ClearFlag10(void* ent);
extern "C" void Hud_SetFlag10(void* ent);
extern "C" void CombatSmall_1409cfa10(void* ent);
extern "C" void CombatSmall_140a04f50(void* ent);
extern "C" void CombatLeaf_1409dfc30(void* ent);
extern "C" void SoundEffect_ResetSoundIndex(void* ent);
extern "C" void Proxy_CopyAppearance_1409CAA00(void* ent);
extern "C" void HudElement_OffsetX(void* ent, s32 val);
extern "C" void HudElement_SetY(void* ent, s32 val);
extern "C" void HudElement_SetX(void* ent, s32 val);
extern "C" void CClientScriptHudElement_SetScreenClampType(void* ent, s32 val);
extern "C" void Hud_Set_14097de60(void* ent, s32 val);
extern "C" void CHudCrosshair_ClearSlotActiveB(void* ent, s32 val);
extern "C" void CHudCrosshair_ClearSlotActiveA(void* ent, s32 val);
extern "C" void CombatLeaf_1409ff430(void* ent, s32 val);
extern "C" void Weapon_StartSustainedDischarge_140a436c0(void* ent, f32 val);
extern "C" void C_WeaponX_SetPairTime(void* ent, f32 val);
extern "C" void CliCharge_SetFrac_140a50bb0(void* ent, f32 val);
extern "C" void FloatCall_140A50B00(void* ent, f32 val);
extern "C" void FloatCall_1406BD758(void* ent, f32 val);
extern "C" void SetTraceVolumeRadius_140FB2060(void* ent, f32 val);
extern "C" bool Weapon_HasSustainedAlt_140a43710(void* ent);
extern "C" bool C_WeaponX_IsReloadingClient(void* ent);
extern "C" bool Weapon_HasSustainedFire_140a43510(void* ent);
extern "C" bool CombatLeaf_140a5b280(void* ent);
extern "C" bool BoolQuery_140A4FDF0(void* ent);
extern "C" bool CombatLeaf_140a5b0a0(void* ent);
extern "C" bool CombatLeaf_140a5b090(void* ent);
extern "C" bool CombatLeaf_140a5b170(void* ent);
extern "C" void* ClEHandle_Get_140a506a0(void* ent);
extern "C" void SQVM_PushEntObjNull_5a90b0(ScriptBinding::VM* vm, void* value);
extern "C" void* ClEHandle_Get_140a4d3c0(void* ent);
extern "C" void* PtrQuery_140FFC8E0(void* ent);
extern "C" void SQVM_PushEntObjNullGS(ScriptBinding::VM* vm, void* value);
extern "C" void* SvEHandle_Get_141038280(void* ent);

// @decomp va=0x1409c32a0 symbol=SQ_Projectile_void0_0x1409c32a0 status=cleaned name=SQ_Projectile_void0_0x1409c32a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x1409c32a0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, VoidCall_1403CC3D0);
}

// @decomp va=0x1409c32f0 symbol=SQ_Projectile_void0_0x1409c32f0 status=cleaned name=SQ_Projectile_void0_0x1409c32f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x1409c32f0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, Hud_ClearFlag10);
}

// @decomp va=0x1409c3420 symbol=SQ_Projectile_void0_0x1409c3420 status=cleaned name=SQ_Projectile_void0_0x1409c3420 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x1409c3420(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, Hud_SetFlag10);
}

// @decomp va=0x140a1ba70 symbol=SQ_Projectile_void0_0x140a1ba70 status=cleaned name=SQ_Projectile_void0_0x140a1ba70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x140a1ba70(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, CombatSmall_1409cfa10);
}

// @decomp va=0x140a1bef0 symbol=SQ_Projectile_void0_0x140a1bef0 status=cleaned name=SQ_Projectile_void0_0x140a1bef0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x140a1bef0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, CombatSmall_140a04f50);
}

// @decomp va=0x140a1bf40 symbol=SQ_Projectile_void0_0x140a1bf40 status=cleaned name=SQ_Projectile_void0_0x140a1bf40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x140a1bf40(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, CombatLeaf_1409dfc30);
}

// @decomp va=0x140a1ca70 symbol=SQ_Projectile_void0_0x140a1ca70 status=cleaned name=SQ_Projectile_void0_0x140a1ca70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x140a1ca70(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, SoundEffect_ResetSoundIndex);
}

// @decomp va=0x140a1d920 symbol=SQ_Projectile_void0_0x140a1d920 status=cleaned name=SQ_Projectile_void0_0x140a1d920 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x140a1d920(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiver(vm, Proxy_CopyAppearance_1409CAA00);
}

// @decomp va=0x1409c1330 symbol=SQ_Projectile_int1_0x1409c1330 status=cleaned name=SQ_Projectile_int1_0x1409c1330 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c1330(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, HudElement_OffsetX);
}

// @decomp va=0x1409c13a0 symbol=SQ_Projectile_int1_0x1409c13a0 status=cleaned name=SQ_Projectile_int1_0x1409c13a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c13a0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, HudElement_SetY);
}

// @decomp va=0x1409c1410 symbol=SQ_Projectile_int1_0x1409c1410 status=cleaned name=SQ_Projectile_int1_0x1409c1410 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c1410(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, HudElement_SetX);
}

// @decomp va=0x1409c1e50 symbol=SQ_Projectile_int1_0x1409c1e50 status=cleaned name=SQ_Projectile_int1_0x1409c1e50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c1e50(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, CClientScriptHudElement_SetScreenClampType);
}

// @decomp va=0x1409c3080 symbol=SQ_Projectile_int1_0x1409c3080 status=cleaned name=SQ_Projectile_int1_0x1409c3080 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c3080(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, Hud_Set_14097de60);
}

// @decomp va=0x1409c4160 symbol=SQ_Projectile_int1_0x1409c4160 status=cleaned name=SQ_Projectile_int1_0x1409c4160 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c4160(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, CHudCrosshair_ClearSlotActiveB);
}

// @decomp va=0x1409c4250 symbol=SQ_Projectile_int1_0x1409c4250 status=cleaned name=SQ_Projectile_int1_0x1409c4250 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c4250(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, CHudCrosshair_ClearSlotActiveA);
}

// @decomp va=0x140a1c320 symbol=SQ_Projectile_int1_0x140a1c320 status=cleaned name=SQ_Projectile_int1_0x140a1c320 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x140a1c320(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverInt(vm, CombatLeaf_1409ff430);
}

// @decomp va=0x140a62f00 symbol=SQ_Projectile_flt1_0x140a62f00 status=cleaned name=SQ_Projectile_flt1_0x140a62f00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140a62f00(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, Weapon_StartSustainedDischarge_140a436c0);
}

// @decomp va=0x140a64730 symbol=SQ_Projectile_flt1_0x140a64730 status=cleaned name=SQ_Projectile_flt1_0x140a64730 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140a64730(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, C_WeaponX_SetPairTime);
}

// @decomp va=0x140a668a0 symbol=SQ_Projectile_flt1_0x140a668a0 status=cleaned name=SQ_Projectile_flt1_0x140a668a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140a668a0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, CliCharge_SetFrac_140a50bb0);
}

// @decomp va=0x140a66910 symbol=SQ_Projectile_flt1_0x140a66910 status=cleaned name=SQ_Projectile_flt1_0x140a66910 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140a66910(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, FloatCall_140A50B00);
}

// @decomp va=0x140fe1370 symbol=SQ_Projectile_flt1_0x140fe1370 status=cleaned name=SQ_Projectile_flt1_0x140fe1370 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140fe1370(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, FloatCall_1406BD758);
}

// @decomp va=0x140fe20f0 symbol=SQ_Projectile_flt1_0x140fe20f0 status=cleaned name=SQ_Projectile_flt1_0x140fe20f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140fe20f0(ScriptBinding::VM* vm)
{
    return ScriptBinding::CallReceiverFloat(vm, SetTraceVolumeRadius_140FB2060);
}

// @decomp va=0x140a62ea0 symbol=SQ_Projectile_boolr_0x140a62ea0 status=cleaned name=SQ_Projectile_boolr_0x140a62ea0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a62ea0(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, Weapon_HasSustainedAlt_140a43710);
}

// @decomp va=0x140a63230 symbol=SQ_Projectile_boolr_0x140a63230 status=cleaned name=SQ_Projectile_boolr_0x140a63230 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a63230(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, C_WeaponX_IsReloadingClient);
}

// @decomp va=0x140a63290 symbol=SQ_Projectile_boolr_0x140a63290 status=cleaned name=SQ_Projectile_boolr_0x140a63290 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a63290(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, Weapon_HasSustainedFire_140a43510);
}

// @decomp va=0x140a63980 symbol=SQ_Projectile_boolr_0x140a63980 status=cleaned name=SQ_Projectile_boolr_0x140a63980 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a63980(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, CombatLeaf_140a5b280);
}

// @decomp va=0x140a63bc0 symbol=SQ_Projectile_boolr_0x140a63bc0 status=cleaned name=SQ_Projectile_boolr_0x140a63bc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a63bc0(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, BoolQuery_140A4FDF0);
}

// @decomp va=0x140a64150 symbol=SQ_Projectile_boolr_0x140a64150 status=cleaned name=SQ_Projectile_boolr_0x140a64150 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a64150(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, CombatLeaf_140a5b0a0);
}

// @decomp va=0x140a641b0 symbol=SQ_Projectile_boolr_0x140a641b0 status=cleaned name=SQ_Projectile_boolr_0x140a641b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a641b0(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, CombatLeaf_140a5b090);
}

// @decomp va=0x140a64370 symbol=SQ_Projectile_boolr_0x140a64370 status=cleaned name=SQ_Projectile_boolr_0x140a64370 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a64370(ScriptBinding::VM* vm)
{
    return ScriptBinding::QueryReceiverBool(vm, CombatLeaf_140a5b170);
}

// @decomp va=0x140a66e20 symbol=SQ_Projectile_ptrr_0x140a66e20 status=cleaned name=SQ_Projectile_ptrr_0x140a66e20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_ptrr_0x140a66e20(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, ClEHandle_Get_140a506a0, SQVM_PushEntObjNull_5a90b0);
}

// @decomp va=0x140a683a0 symbol=SQ_Projectile_ptrr_0x140a683a0 status=cleaned name=SQ_Projectile_ptrr_0x140a683a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_ptrr_0x140a683a0(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, ClEHandle_Get_140a4d3c0, SQVM_PushEntObjNull_5a90b0);
}

// @decomp va=0x141024bf0 symbol=SQ_Projectile_ptrr_0x141024bf0 status=cleaned name=SQ_Projectile_ptrr_0x141024bf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_ptrr_0x141024bf0(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, PtrQuery_140FFC8E0, SQVM_PushEntObjNullGS);
}

// @decomp va=0x14103d220 symbol=SQ_Projectile_ptrr_0x14103d220 status=cleaned name=SQ_Projectile_ptrr_0x14103d220 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_ptrr_0x14103d220(ScriptBinding::VM* vm)
{
    return ScriptBinding::PushReceiverResult(vm, SvEHandle_Get_141038280, SQVM_PushEntObjNullGS);
}
