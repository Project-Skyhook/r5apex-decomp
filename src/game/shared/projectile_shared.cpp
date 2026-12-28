// Shared projectile, ODE physics geometry, particle operator, and weapon script helpers.

#include "tier0/platform.h"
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

struct SQObject_PS
{
    u32 m_nType;                // +0x00
    u32 pad_04;
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        void* m_pPtr;
    };                          // +0x08
};

struct SQSharedState_PS
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_PS
{
    u8 pad_00[0x58];
    SQObject_PS* m_pStackBase;  // +0x58
    SQSharedState_PS* m_pShared; // +0x60
};

extern "C" u8 sq_getentity_PS(SQVM_PS* vm, void** outEnt);
extern "C" void SQScript_ReportError_PS(void* handler, SQVM_PS* vm);
extern "C" void sq_pushbool_PS(SQVM_PS* vm, bool val);
extern "C" void sq_pushentity_PS(SQVM_PS* vm, void* ent);
extern "C" void SQProj_VoidCall_PS(void* ent);
extern "C" void SQProj_IntCall_PS(void* ent, s32 val);
extern "C" void SQProj_FloatCall_PS(void* ent, f32 val);
extern "C" bool SQProj_BoolQuery_PS(void* ent);
extern "C" void* SQProj_PtrQuery_PS(void* ent);

static FORCEINLINE s32 SQCheckError_PS(SQVM_PS* vm, s32 retCount)
{
    SQSharedState_PS* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQScript_ReportError_PS(shared->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x1409c32a0 symbol=SQ_Projectile_void0_0x1409c32a0 status=cleaned name=SQ_Projectile_void0_0x1409c32a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x1409c32a0(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQProj_VoidCall_PS(ent);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x1409c32f0 symbol=SQ_Projectile_void0_0x1409c32f0 status=cleaned name=SQ_Projectile_void0_0x1409c32f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x1409c32f0(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQProj_VoidCall_PS(ent);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x1409c3420 symbol=SQ_Projectile_void0_0x1409c3420 status=cleaned name=SQ_Projectile_void0_0x1409c3420 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x1409c3420(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQProj_VoidCall_PS(ent);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140a1ba70 symbol=SQ_Projectile_void0_0x140a1ba70 status=cleaned name=SQ_Projectile_void0_0x140a1ba70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x140a1ba70(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQProj_VoidCall_PS(ent);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140a1bef0 symbol=SQ_Projectile_void0_0x140a1bef0 status=cleaned name=SQ_Projectile_void0_0x140a1bef0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x140a1bef0(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQProj_VoidCall_PS(ent);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140a1bf40 symbol=SQ_Projectile_void0_0x140a1bf40 status=cleaned name=SQ_Projectile_void0_0x140a1bf40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x140a1bf40(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQProj_VoidCall_PS(ent);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140a1ca70 symbol=SQ_Projectile_void0_0x140a1ca70 status=cleaned name=SQ_Projectile_void0_0x140a1ca70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x140a1ca70(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQProj_VoidCall_PS(ent);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140a1d920 symbol=SQ_Projectile_void0_0x140a1d920 status=cleaned name=SQ_Projectile_void0_0x140a1d920 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_void0_0x140a1d920(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQProj_VoidCall_PS(ent);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x1409c1330 symbol=SQ_Projectile_int1_0x1409c1330 status=cleaned name=SQ_Projectile_int1_0x1409c1330 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c1330(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQProj_IntCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x1409c13a0 symbol=SQ_Projectile_int1_0x1409c13a0 status=cleaned name=SQ_Projectile_int1_0x1409c13a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c13a0(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQProj_IntCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x1409c1410 symbol=SQ_Projectile_int1_0x1409c1410 status=cleaned name=SQ_Projectile_int1_0x1409c1410 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c1410(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQProj_IntCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x1409c1e50 symbol=SQ_Projectile_int1_0x1409c1e50 status=cleaned name=SQ_Projectile_int1_0x1409c1e50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c1e50(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQProj_IntCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x1409c3080 symbol=SQ_Projectile_int1_0x1409c3080 status=cleaned name=SQ_Projectile_int1_0x1409c3080 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c3080(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQProj_IntCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x1409c4160 symbol=SQ_Projectile_int1_0x1409c4160 status=cleaned name=SQ_Projectile_int1_0x1409c4160 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c4160(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQProj_IntCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x1409c4250 symbol=SQ_Projectile_int1_0x1409c4250 status=cleaned name=SQ_Projectile_int1_0x1409c4250 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x1409c4250(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQProj_IntCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140a1c320 symbol=SQ_Projectile_int1_0x140a1c320 status=cleaned name=SQ_Projectile_int1_0x140a1c320 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_int1_0x140a1c320(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQProj_IntCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140a62f00 symbol=SQ_Projectile_flt1_0x140a62f00 status=cleaned name=SQ_Projectile_flt1_0x140a62f00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140a62f00(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQProj_FloatCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140a64730 symbol=SQ_Projectile_flt1_0x140a64730 status=cleaned name=SQ_Projectile_flt1_0x140a64730 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140a64730(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQProj_FloatCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140a668a0 symbol=SQ_Projectile_flt1_0x140a668a0 status=cleaned name=SQ_Projectile_flt1_0x140a668a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140a668a0(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQProj_FloatCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140a66910 symbol=SQ_Projectile_flt1_0x140a66910 status=cleaned name=SQ_Projectile_flt1_0x140a66910 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140a66910(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQProj_FloatCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140fe1370 symbol=SQ_Projectile_flt1_0x140fe1370 status=cleaned name=SQ_Projectile_flt1_0x140fe1370 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140fe1370(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQProj_FloatCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140fe20f0 symbol=SQ_Projectile_flt1_0x140fe20f0 status=cleaned name=SQ_Projectile_flt1_0x140fe20f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_flt1_0x140fe20f0(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    SQObject_PS* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQProj_FloatCall_PS(ent, val);
    return SQCheckError_PS(vm, 0);
}

// @decomp va=0x140a62ea0 symbol=SQ_Projectile_boolr_0x140a62ea0 status=cleaned name=SQ_Projectile_boolr_0x140a62ea0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a62ea0(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    bool res = SQProj_BoolQuery_PS(ent);
    sq_pushbool_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}

// @decomp va=0x140a63230 symbol=SQ_Projectile_boolr_0x140a63230 status=cleaned name=SQ_Projectile_boolr_0x140a63230 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a63230(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    bool res = SQProj_BoolQuery_PS(ent);
    sq_pushbool_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}

// @decomp va=0x140a63290 symbol=SQ_Projectile_boolr_0x140a63290 status=cleaned name=SQ_Projectile_boolr_0x140a63290 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a63290(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    bool res = SQProj_BoolQuery_PS(ent);
    sq_pushbool_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}

// @decomp va=0x140a63980 symbol=SQ_Projectile_boolr_0x140a63980 status=cleaned name=SQ_Projectile_boolr_0x140a63980 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a63980(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    bool res = SQProj_BoolQuery_PS(ent);
    sq_pushbool_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}

// @decomp va=0x140a63bc0 symbol=SQ_Projectile_boolr_0x140a63bc0 status=cleaned name=SQ_Projectile_boolr_0x140a63bc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a63bc0(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    bool res = SQProj_BoolQuery_PS(ent);
    sq_pushbool_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}

// @decomp va=0x140a64150 symbol=SQ_Projectile_boolr_0x140a64150 status=cleaned name=SQ_Projectile_boolr_0x140a64150 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a64150(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    bool res = SQProj_BoolQuery_PS(ent);
    sq_pushbool_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}

// @decomp va=0x140a641b0 symbol=SQ_Projectile_boolr_0x140a641b0 status=cleaned name=SQ_Projectile_boolr_0x140a641b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a641b0(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    bool res = SQProj_BoolQuery_PS(ent);
    sq_pushbool_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}

// @decomp va=0x140a64370 symbol=SQ_Projectile_boolr_0x140a64370 status=cleaned name=SQ_Projectile_boolr_0x140a64370 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_boolr_0x140a64370(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    bool res = SQProj_BoolQuery_PS(ent);
    sq_pushbool_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}

// @decomp va=0x140a66e20 symbol=SQ_Projectile_ptrr_0x140a66e20 status=cleaned name=SQ_Projectile_ptrr_0x140a66e20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_ptrr_0x140a66e20(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    void* res = SQProj_PtrQuery_PS(ent);
    sq_pushentity_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}

// @decomp va=0x140a683a0 symbol=SQ_Projectile_ptrr_0x140a683a0 status=cleaned name=SQ_Projectile_ptrr_0x140a683a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_ptrr_0x140a683a0(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    void* res = SQProj_PtrQuery_PS(ent);
    sq_pushentity_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}

// @decomp va=0x141024bf0 symbol=SQ_Projectile_ptrr_0x141024bf0 status=cleaned name=SQ_Projectile_ptrr_0x141024bf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_ptrr_0x141024bf0(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    void* res = SQProj_PtrQuery_PS(ent);
    sq_pushentity_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}

// @decomp va=0x14103d220 symbol=SQ_Projectile_ptrr_0x14103d220 status=cleaned name=SQ_Projectile_ptrr_0x14103d220 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Projectile_ptrr_0x14103d220(SQVM_PS* vm)
{
    void* ent;
    if (!sq_getentity_PS(vm, &ent))
        return -1;
    void* res = SQProj_PtrQuery_PS(ent);
    sq_pushentity_PS(vm, res);
    return SQCheckError_PS(vm, 1);
}
