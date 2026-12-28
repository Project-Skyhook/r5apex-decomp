// Shared weapon and combat Squirrel script binding registrations and native entity wrappers.

#include "tier0/platform.h"

struct CUtlVectorInt_WSB
{
    s32* m_pElements;           // +0x00
    s64 m_nAllocationCount;     // +0x08
    s64 m_nGrowSize;            // +0x10
    s32 m_Size;                 // +0x18
};

struct ScriptFunctionBinding_WSB
{
    u8 pad_00[0x3c];
    s32 m_nReturnType;          // +0x3c
    CUtlVectorInt_WSB m_Params; // +0x40
};

struct SQObject_WSB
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

struct SQSharedState_WSB
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_WSB
{
    u8 pad_00[0x58];
    SQObject_WSB* m_pStackBase; // +0x58
    SQSharedState_WSB* m_pShared; // +0x60
};

extern "C" void CUtlVectorInt_EnsureCapacity_WSB(CUtlVectorInt_WSB* vec, s32 capacity);
extern "C" void CUtlVectorInt_Grow_WSB(CUtlVectorInt_WSB* vec, s64 delta);
extern "C" u8 sq_getentity_WSB(SQVM_WSB* vm, void** outEnt);
extern "C" void SQScript_ReportError_WSB(void* handler, SQVM_WSB* vm);
extern "C" void sq_pushbool_WSB(SQVM_WSB* vm, bool val);
extern "C" void sq_pushentity_WSB(SQVM_WSB* vm, void* ent);
extern "C" void SQEnt_VoidCall_WSB(void* ent);
extern "C" void SQEnt_IntCall_WSB(void* ent, s32 val);
extern "C" void SQEnt_FloatCall_WSB(void* ent, f32 val);
extern "C" bool SQEnt_BoolQuery_WSB(void* ent);
extern "C" void* SQEnt_PtrQuery_WSB(void* ent);

static FORCEINLINE void ScriptBinding_AddParam(CUtlVectorInt_WSB* vec, s32 paramType)
{
    s32 idx = vec->m_Size;
    s64 needed = (s64)(idx + 1) - vec->m_nAllocationCount;
    s32 sz = idx;
    if (needed > 0)
    {
        CUtlVectorInt_Grow_WSB(vec, needed);
        sz = vec->m_Size;
    }
    vec->m_Size = ++sz;
    vec->m_pElements[idx] = paramType;
}

static FORCEINLINE void ScriptBinding_Init(ScriptFunctionBinding_WSB* self, s32 retType, s32 paramCount)
{
    self->m_nReturnType = retType;
    *(s64*)((u8*)self + 0x50) = 1;
    CUtlVectorInt_EnsureCapacity_WSB(&self->m_Params, paramCount);
}

static FORCEINLINE s32 SQCheckError_WSB(SQVM_WSB* vm, s32 retCount)
{
    SQSharedState_WSB* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQScript_ReportError_WSB(shared->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x140a1b5c0 symbol=ScriptBind_Weapon_Init_0x140a1b5c0 status=cleaned name=ScriptBind_Weapon_Init_0x140a1b5c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x140a1b5c0(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 0, 9);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 1);
}

// @decomp va=0x140a1b7a0 symbol=ScriptBind_Weapon_Init_0x140a1b7a0 status=cleaned name=ScriptBind_Weapon_Init_0x140a1b7a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x140a1b7a0(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 0, 8);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 6);
}

// @decomp va=0x140a61830 symbol=ScriptBind_Weapon_Init_0x140a61830 status=cleaned name=ScriptBind_Weapon_Init_0x140a61830 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x140a61830(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 5, 3);
    ScriptBinding_AddParam(&self->m_Params, 34);
    ScriptBinding_AddParam(&self->m_Params, 34);
    ScriptBinding_AddParam(&self->m_Params, 34);
}

// @decomp va=0x140a619a0 symbol=ScriptBind_Weapon_Init_0x140a619a0 status=cleaned name=ScriptBind_Weapon_Init_0x140a619a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x140a619a0(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 0, 4);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 5);
    ScriptBinding_AddParam(&self->m_Params, 5);
}

// @decomp va=0x140a61c80 symbol=ScriptBind_Weapon_Init_0x140a61c80 status=cleaned name=ScriptBind_Weapon_Init_0x140a61c80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x140a61c80(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 0, 2);
    ScriptBinding_AddParam(&self->m_Params, 13);
    ScriptBinding_AddParam(&self->m_Params, 1);
}

// @decomp va=0x140a61d20 symbol=ScriptBind_Weapon_Init_0x140a61d20 status=cleaned name=ScriptBind_Weapon_Init_0x140a61d20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x140a61d20(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 0, 2);
    ScriptBinding_AddParam(&self->m_Params, 6);
    ScriptBinding_AddParam(&self->m_Params, 6);
}

// @decomp va=0x140a61dc0 symbol=ScriptBind_Weapon_Init_0x140a61dc0 status=cleaned name=ScriptBind_Weapon_Init_0x140a61dc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x140a61dc0(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 3, 2);
    ScriptBinding_AddParam(&self->m_Params, 13);
    ScriptBinding_AddParam(&self->m_Params, 5);
}

// @decomp va=0x140a621d0 symbol=ScriptBind_Weapon_Init_0x140a621d0 status=cleaned name=ScriptBind_Weapon_Init_0x140a621d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x140a621d0(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 6, 2);
    ScriptBinding_AddParam(&self->m_Params, 34);
    ScriptBinding_AddParam(&self->m_Params, 5);
}

// @decomp va=0x140a62270 symbol=ScriptBind_Weapon_Init_0x140a62270 status=cleaned name=ScriptBind_Weapon_Init_0x140a62270 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x140a62270(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 13, 4);
    ScriptBinding_AddParam(&self->m_Params, 34);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 6);
}

// @decomp va=0x140fe0030 symbol=ScriptBind_Weapon_Init_0x140fe0030 status=cleaned name=ScriptBind_Weapon_Init_0x140fe0030 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x140fe0030(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 0, 5);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 5);
    ScriptBinding_AddParam(&self->m_Params, 6);
    ScriptBinding_AddParam(&self->m_Params, 6);
}

// @decomp va=0x1410216e0 symbol=ScriptBind_Weapon_Init_0x1410216e0 status=cleaned name=ScriptBind_Weapon_Init_0x1410216e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x1410216e0(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 13, 4);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 3);
}

// @decomp va=0x141036880 symbol=ScriptBind_Weapon_Init_0x141036880 status=cleaned name=ScriptBind_Weapon_Init_0x141036880 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptBind_Weapon_Init_0x141036880(ScriptFunctionBinding_WSB* self)
{
    ScriptBinding_Init(self, 0, 6);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 1);
    ScriptBinding_AddParam(&self->m_Params, 6);
    ScriptBinding_AddParam(&self->m_Params, 3);
    ScriptBinding_AddParam(&self->m_Params, 3);
}

// @decomp va=0x1409c0300 symbol=SQ_WeaponEnt_void0_0x1409c0300 status=cleaned name=SQ_WeaponEnt_void0_0x1409c0300 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x1409c0300(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB(ent);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c08f0 symbol=SQ_WeaponEnt_void0_0x1409c08f0 status=cleaned name=SQ_WeaponEnt_void0_0x1409c08f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x1409c08f0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB(ent);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c19d0 symbol=SQ_WeaponEnt_void0_0x1409c19d0 status=cleaned name=SQ_WeaponEnt_void0_0x1409c19d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x1409c19d0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB(ent);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c2a00 symbol=SQ_WeaponEnt_void0_0x1409c2a00 status=cleaned name=SQ_WeaponEnt_void0_0x1409c2a00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x1409c2a00(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB(ent);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c2a50 symbol=SQ_WeaponEnt_void0_0x1409c2a50 status=cleaned name=SQ_WeaponEnt_void0_0x1409c2a50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x1409c2a50(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB(ent);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c2b00 symbol=SQ_WeaponEnt_void0_0x1409c2b00 status=cleaned name=SQ_WeaponEnt_void0_0x1409c2b00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x1409c2b00(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB(ent);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c2b50 symbol=SQ_WeaponEnt_void0_0x1409c2b50 status=cleaned name=SQ_WeaponEnt_void0_0x1409c2b50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x1409c2b50(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB(ent);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c3150 symbol=SQ_WeaponEnt_void0_0x1409c3150 status=cleaned name=SQ_WeaponEnt_void0_0x1409c3150 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x1409c3150(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB(ent);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c3200 symbol=SQ_WeaponEnt_void0_0x1409c3200 status=cleaned name=SQ_WeaponEnt_void0_0x1409c3200 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x1409c3200(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB(ent);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c3250 symbol=SQ_WeaponEnt_void0_0x1409c3250 status=cleaned name=SQ_WeaponEnt_void0_0x1409c3250 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x1409c3250(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB(ent);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0640 symbol=SQ_WeaponEnt_int1_0x1409c0640 status=cleaned name=SQ_WeaponEnt_int1_0x1409c0640 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c0640(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0810 symbol=SQ_WeaponEnt_int1_0x1409c0810 status=cleaned name=SQ_WeaponEnt_int1_0x1409c0810 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c0810(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0880 symbol=SQ_WeaponEnt_int1_0x1409c0880 status=cleaned name=SQ_WeaponEnt_int1_0x1409c0880 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c0880(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c09b0 symbol=SQ_WeaponEnt_int1_0x1409c09b0 status=cleaned name=SQ_WeaponEnt_int1_0x1409c09b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c09b0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0a20 symbol=SQ_WeaponEnt_int1_0x1409c0a20 status=cleaned name=SQ_WeaponEnt_int1_0x1409c0a20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c0a20(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0bd0 symbol=SQ_WeaponEnt_int1_0x1409c0bd0 status=cleaned name=SQ_WeaponEnt_int1_0x1409c0bd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c0bd0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0c40 symbol=SQ_WeaponEnt_int1_0x1409c0c40 status=cleaned name=SQ_WeaponEnt_int1_0x1409c0c40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c0c40(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0cb0 symbol=SQ_WeaponEnt_int1_0x1409c0cb0 status=cleaned name=SQ_WeaponEnt_int1_0x1409c0cb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c0cb0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0d20 symbol=SQ_WeaponEnt_int1_0x1409c0d20 status=cleaned name=SQ_WeaponEnt_int1_0x1409c0d20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c0d20(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0d90 symbol=SQ_WeaponEnt_int1_0x1409c0d90 status=cleaned name=SQ_WeaponEnt_int1_0x1409c0d90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c0d90(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c10d0 symbol=SQ_WeaponEnt_int1_0x1409c10d0 status=cleaned name=SQ_WeaponEnt_int1_0x1409c10d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c10d0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c12c0 symbol=SQ_WeaponEnt_int1_0x1409c12c0 status=cleaned name=SQ_WeaponEnt_int1_0x1409c12c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1409c12c0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    s32 val = (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
    SQEnt_IntCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0190 symbol=SQ_WeaponEnt_flt1_0x1409c0190 status=cleaned name=SQ_WeaponEnt_flt1_0x1409c0190 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x1409c0190(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0200 symbol=SQ_WeaponEnt_flt1_0x1409c0200 status=cleaned name=SQ_WeaponEnt_flt1_0x1409c0200 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x1409c0200(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c0940 symbol=SQ_WeaponEnt_flt1_0x1409c0940 status=cleaned name=SQ_WeaponEnt_flt1_0x1409c0940 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x1409c0940(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c1060 symbol=SQ_WeaponEnt_flt1_0x1409c1060 status=cleaned name=SQ_WeaponEnt_flt1_0x1409c1060 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x1409c1060(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c2990 symbol=SQ_WeaponEnt_flt1_0x1409c2990 status=cleaned name=SQ_WeaponEnt_flt1_0x1409c2990 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x1409c2990(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c4050 symbol=SQ_WeaponEnt_flt1_0x1409c4050 status=cleaned name=SQ_WeaponEnt_flt1_0x1409c4050 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x1409c4050(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c45f0 symbol=SQ_WeaponEnt_flt1_0x1409c45f0 status=cleaned name=SQ_WeaponEnt_flt1_0x1409c45f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x1409c45f0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x140a1c990 symbol=SQ_WeaponEnt_flt1_0x140a1c990 status=cleaned name=SQ_WeaponEnt_flt1_0x140a1c990 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x140a1c990(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x140a1cbd0 symbol=SQ_WeaponEnt_flt1_0x140a1cbd0 status=cleaned name=SQ_WeaponEnt_flt1_0x140a1cbd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x140a1cbd0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x140a1cc40 symbol=SQ_WeaponEnt_flt1_0x140a1cc40 status=cleaned name=SQ_WeaponEnt_flt1_0x140a1cc40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x140a1cc40(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x140a62dc0 symbol=SQ_WeaponEnt_flt1_0x140a62dc0 status=cleaned name=SQ_WeaponEnt_flt1_0x140a62dc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x140a62dc0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x140a62e30 symbol=SQ_WeaponEnt_flt1_0x140a62e30 status=cleaned name=SQ_WeaponEnt_flt1_0x140a62e30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x140a62e30(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    SQObject_WSB* arg = &vm->m_pStackBase[1];
    f32 val = (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
    SQEnt_FloatCall_WSB(ent, val);
    return SQCheckError_WSB(vm, 0);
}

// @decomp va=0x1409c18b0 symbol=SQ_WeaponEnt_boolr_0x1409c18b0 status=cleaned name=SQ_WeaponEnt_boolr_0x1409c18b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x1409c18b0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB(ent);
    sq_pushbool_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x1409c1910 symbol=SQ_WeaponEnt_boolr_0x1409c1910 status=cleaned name=SQ_WeaponEnt_boolr_0x1409c1910 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x1409c1910(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB(ent);
    sq_pushbool_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x1409c2aa0 symbol=SQ_WeaponEnt_boolr_0x1409c2aa0 status=cleaned name=SQ_WeaponEnt_boolr_0x1409c2aa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x1409c2aa0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB(ent);
    sq_pushbool_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x1409c30f0 symbol=SQ_WeaponEnt_boolr_0x1409c30f0 status=cleaned name=SQ_WeaponEnt_boolr_0x1409c30f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x1409c30f0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB(ent);
    sq_pushbool_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x1409c3f90 symbol=SQ_WeaponEnt_boolr_0x1409c3f90 status=cleaned name=SQ_WeaponEnt_boolr_0x1409c3f90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x1409c3f90(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB(ent);
    sq_pushbool_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x140a1b950 symbol=SQ_WeaponEnt_boolr_0x140a1b950 status=cleaned name=SQ_WeaponEnt_boolr_0x140a1b950 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a1b950(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB(ent);
    sq_pushbool_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x140a1b9b0 symbol=SQ_WeaponEnt_boolr_0x140a1b9b0 status=cleaned name=SQ_WeaponEnt_boolr_0x140a1b9b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a1b9b0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB(ent);
    sq_pushbool_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x140a1ba10 symbol=SQ_WeaponEnt_boolr_0x140a1ba10 status=cleaned name=SQ_WeaponEnt_boolr_0x140a1ba10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a1ba10(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB(ent);
    sq_pushbool_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x140a1cac0 symbol=SQ_WeaponEnt_boolr_0x140a1cac0 status=cleaned name=SQ_WeaponEnt_boolr_0x140a1cac0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a1cac0(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB(ent);
    sq_pushbool_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x140a62a70 symbol=SQ_WeaponEnt_boolr_0x140a62a70 status=cleaned name=SQ_WeaponEnt_boolr_0x140a62a70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a62a70(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB(ent);
    sq_pushbool_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x140a1bf90 symbol=SQ_WeaponEnt_ptrr_0x140a1bf90 status=cleaned name=SQ_WeaponEnt_ptrr_0x140a1bf90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_ptrr_0x140a1bf90(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_WSB(ent);
    sq_pushentity_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x140a1c050 symbol=SQ_WeaponEnt_ptrr_0x140a1c050 status=cleaned name=SQ_WeaponEnt_ptrr_0x140a1c050 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_ptrr_0x140a1c050(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_WSB(ent);
    sq_pushentity_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x140a1c880 symbol=SQ_WeaponEnt_ptrr_0x140a1c880 status=cleaned name=SQ_WeaponEnt_ptrr_0x140a1c880 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_ptrr_0x140a1c880(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_WSB(ent);
    sq_pushentity_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x140a62650 symbol=SQ_WeaponEnt_ptrr_0x140a62650 status=cleaned name=SQ_WeaponEnt_ptrr_0x140a62650 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_ptrr_0x140a62650(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_WSB(ent);
    sq_pushentity_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x140a62880 symbol=SQ_WeaponEnt_ptrr_0x140a62880 status=cleaned name=SQ_WeaponEnt_ptrr_0x140a62880 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_ptrr_0x140a62880(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_WSB(ent);
    sq_pushentity_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}

// @decomp va=0x140a64c50 symbol=SQ_WeaponEnt_ptrr_0x140a64c50 status=cleaned name=SQ_WeaponEnt_ptrr_0x140a64c50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_ptrr_0x140a64c50(SQVM_WSB* vm)
{
    void* ent;
    if (!sq_getentity_WSB(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_WSB(ent);
    sq_pushentity_WSB(vm, res);
    return SQCheckError_WSB(vm, 1);
}
