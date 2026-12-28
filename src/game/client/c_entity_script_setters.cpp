#include "tier0/platform.h"
#include "mathlib/vector.h"

// ---------------------------------------------------------------------------
// Source Engine client entity Squirrel native setters & actions (client_entities)
// ---------------------------------------------------------------------------

struct SQString_CES
{
    u8 pad_00[0x40];
    char m_szText[1]; // +0x40
};

struct SQObject_CES
{
    u32 m_nType;      // +0x00
    f32 m_flVecX;     // +0x04
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        SQString_CES* m_pString;
        void* m_pPtr;
        struct { f32 y, z; } m_VecYZ;
    };                // +0x08
};

struct SQSharedState_CES
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;       // +0x4438
};

struct SQVM_CES
{
    u8 pad_00[0x58];
    SQObject_CES* m_pStackBase;   // +0x58
    SQSharedState_CES* m_pShared; // +0x60
};

extern "C" {
extern u8 g_EntTypeDesc_CES[];

u8 sq_getentity_CES(SQVM_CES* vm, void** outEnt);
void* sq_castentity_CES(SQVM_CES* vm, SQObject_CES* slot, void* typeDesc);
void SQ_ReportError_CES(void* pHandler, SQVM_CES* vm);

void Ent_Action_CES(void* ent);
void Ent_SetFloat_CES(void* ent, f32 val);
void Ent_SetInt_CES(void* ent, s32 val);
void Ent_SetBool_CES(void* ent, bool val);
s32 Ent_VMCall_CES(void* ent, SQVM_CES* vm);
void Ent_SetEnt_CES(void* ent, void* other);
void Ent_SetVec_CES(void* ent, const Vector* v);
void Ent_SetStr_CES(void* ent, const char* s);
void Ent_SetFloat2_CES(void* ent, f32 a, f32 b);
void Ent_SetVecFloat3_CES(void* ent, const Vector* v, f32 a, f32 b, f32 c);
}

static FORCEINLINE s32 SQ_CheckErr_CES(SQVM_CES* vm, s32 retCount)
{
    SQSharedState_CES* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQ_ReportError_CES(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQ_CheckErrDyn_CES(SQVM_CES* vm, s32 retCount)
{
    SQSharedState_CES* shared = vm->m_pShared;
    if (shared->m_bHasError != 0)
    {
        SQ_ReportError_CES(shared->m_pErrorHandler, vm);
        return -1;
    }
    return retCount;
}

static FORCEINLINE s32 SQ_ArgToInt_CES(const SQObject_CES* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQ_ArgToFloat_CES(const SQObject_CES* arg)
{
    return (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}

extern "C" {

// @decomp va=0x140699290 symbol=SQ_ClientEnt_vm_call_699290 status=cleaned name=sub_140699290 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699290(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x1406992e0 symbol=SQ_ClientEnt_vm_call_6992e0 status=cleaned name=sub_1406992e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_6992e0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x140699330 symbol=SQ_ClientEnt_vm_call_699330 status=cleaned name=sub_140699330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699330(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x140699380 symbol=SQ_ClientEnt_vm_call_699380 status=cleaned name=sub_140699380 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699380(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x1406994b0 symbol=SQ_ClientEnt_vm_call_6994b0 status=cleaned name=sub_1406994b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_6994b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x1406998c0 symbol=SQ_ClientEnt_vm_call_6998c0 status=cleaned name=sub_1406998c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_6998c0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x140699910 symbol=SQ_ClientEnt_vm_call_699910 status=cleaned name=sub_140699910 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699910(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x140699a00 symbol=SQ_ClientEnt_vm_call_699a00 status=cleaned name=sub_140699a00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699a00(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x140699b60 symbol=SQ_ClientEnt_vm_call_699b60 status=cleaned name=sub_140699b60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699b60(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x140699d00 symbol=SQ_ClientEnt_vm_call_699d00 status=cleaned name=sub_140699d00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699d00(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x140699d50 symbol=SQ_ClientEnt_vm_call_699d50 status=cleaned name=sub_140699d50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699d50(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x140699f90 symbol=SQ_ClientEnt_vm_call_699f90 status=cleaned name=sub_140699f90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699f90(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069a5c0 symbol=SQ_ClientEnt_vm_call_69a5c0 status=cleaned name=sub_14069a5c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69a5c0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069a610 symbol=SQ_ClientEnt_vm_call_69a610 status=cleaned name=sub_14069a610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69a610(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069a660 symbol=SQ_ClientEnt_vm_call_69a660 status=cleaned name=sub_14069a660 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69a660(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069a6b0 symbol=SQ_ClientEnt_vm_call_69a6b0 status=cleaned name=sub_14069a6b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69a6b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069a700 symbol=SQ_ClientEnt_vm_call_69a700 status=cleaned name=sub_14069a700 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69a700(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069bac0 symbol=SQ_ClientEnt_vm_call_69bac0 status=cleaned name=sub_14069bac0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69bac0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069bb10 symbol=SQ_ClientEnt_vm_call_69bb10 status=cleaned name=sub_14069bb10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69bb10(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069bd50 symbol=SQ_ClientEnt_vm_call_69bd50 status=cleaned name=sub_14069bd50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69bd50(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069be40 symbol=SQ_ClientEnt_vm_call_69be40 status=cleaned name=sub_14069be40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69be40(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069c150 symbol=SQ_ClientEnt_vm_call_69c150 status=cleaned name=sub_14069c150 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69c150(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069c1a0 symbol=SQ_ClientEnt_vm_call_69c1a0 status=cleaned name=sub_14069c1a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69c1a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069c410 symbol=SQ_ClientEnt_vm_call_69c410 status=cleaned name=sub_14069c410 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69c410(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069c460 symbol=SQ_ClientEnt_vm_call_69c460 status=cleaned name=sub_14069c460 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69c460(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14069c650 symbol=SQ_ClientEnt_void0_69c650 status=cleaned name=sub_14069c650 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69c650(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069c6a0 symbol=SQ_ClientEnt_void0_69c6a0 status=cleaned name=sub_14069c6a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69c6a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069c850 symbol=SQ_ClientEnt_void_int1_69c850 status=cleaned name=sub_14069c850 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_69c850(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069cb10 symbol=SQ_ClientEnt_void_int1_69cb10 status=cleaned name=sub_14069cb10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_69cb10(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069ccb0 symbol=SQ_ClientEnt_void_int1_69ccb0 status=cleaned name=sub_14069ccb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_69ccb0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069d150 symbol=SQ_ClientEnt_void_flt1_69d150 status=cleaned name=sub_14069d150 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_69d150(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069d1c0 symbol=SQ_ClientEnt_void_flt1_69d1c0 status=cleaned name=sub_14069d1c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_69d1c0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069d6b0 symbol=SQ_ClientEnt_void_flt1_69d6b0 status=cleaned name=sub_14069d6b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_69d6b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069d720 symbol=SQ_ClientEnt_void_flt1_69d720 status=cleaned name=sub_14069d720 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_69d720(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069dc80 symbol=SQ_ClientEnt_void_flt2_69dc80 status=cleaned name=sub_14069dc80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_69dc80(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    SQObject_CES* stack = vm->m_pStackBase;
    f32 b = SQ_ArgToFloat_CES(&stack[2]);
    f32 a = SQ_ArgToFloat_CES(&stack[1]);
    Ent_SetFloat2_CES(ent, a, b);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069dd80 symbol=SQ_ClientEnt_void0_69dd80 status=cleaned name=sub_14069dd80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69dd80(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069ec10 symbol=SQ_ClientEnt_void0_69ec10 status=cleaned name=sub_14069ec10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69ec10(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069f890 symbol=SQ_ClientEnt_void_bool1_69f890 status=cleaned name=sub_14069f890 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_69f890(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069f960 symbol=SQ_ClientEnt_void_flt1_69f960 status=cleaned name=sub_14069f960 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_69f960(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069f9d0 symbol=SQ_ClientEnt_void_bool1_69f9d0 status=cleaned name=sub_14069f9d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_69f9d0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069fa30 symbol=SQ_ClientEnt_void0_69fa30 status=cleaned name=sub_14069fa30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69fa30(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069fa80 symbol=SQ_ClientEnt_void0_69fa80 status=cleaned name=sub_14069fa80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69fa80(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069fb40 symbol=SQ_ClientEnt_void0_69fb40 status=cleaned name=sub_14069fb40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69fb40(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14069fb90 symbol=SQ_ClientEnt_void0_69fb90 status=cleaned name=sub_14069fb90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69fb90(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a05d0 symbol=SQ_ClientEnt_void0_6a05d0 status=cleaned name=sub_1406a05d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a05d0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a0620 symbol=SQ_ClientEnt_void0_6a0620 status=cleaned name=sub_1406a0620 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a0620(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a09c0 symbol=SQ_ClientEnt_void_flt1_6a09c0 status=cleaned name=sub_1406a09c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a09c0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a0a30 symbol=SQ_ClientEnt_void_flt1_6a0a30 status=cleaned name=sub_1406a0a30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a0a30(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a0aa0 symbol=SQ_ClientEnt_void_flt1_6a0aa0 status=cleaned name=sub_1406a0aa0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a0aa0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a0bc0 symbol=SQ_ClientEnt_void_bool1_6a0bc0 status=cleaned name=sub_1406a0bc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a0bc0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a0c20 symbol=SQ_ClientEnt_void0_6a0c20 status=cleaned name=sub_1406a0c20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a0c20(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a0c70 symbol=SQ_ClientEnt_void0_6a0c70 status=cleaned name=sub_1406a0c70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a0c70(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a0d90 symbol=SQ_ClientEnt_void_vec1_6a0d90 status=cleaned name=sub_1406a0d90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6a0d90(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a0ec0 symbol=SQ_ClientEnt_void_vec1_6a0ec0 status=cleaned name=sub_1406a0ec0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6a0ec0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a10b0 symbol=SQ_ClientEnt_void0_6a10b0 status=cleaned name=sub_1406a10b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a10b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a1100 symbol=SQ_ClientEnt_void0_6a1100 status=cleaned name=sub_1406a1100 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a1100(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a11b0 symbol=SQ_ClientEnt_void_bool1_6a11b0 status=cleaned name=sub_1406a11b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a11b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a1270 symbol=SQ_ClientEnt_void_bool1_6a1270 status=cleaned name=sub_1406a1270 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a1270(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a1380 symbol=SQ_ClientEnt_void_int1_6a1380 status=cleaned name=sub_1406a1380 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a1380(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a1450 symbol=SQ_ClientEnt_void_bool1_6a1450 status=cleaned name=sub_1406a1450 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a1450(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a15f0 symbol=SQ_ClientEnt_void0_6a15f0 status=cleaned name=sub_1406a15f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a15f0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a1640 symbol=SQ_ClientEnt_void_int1_6a1640 status=cleaned name=sub_1406a1640 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a1640(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a19a0 symbol=SQ_ClientEnt_void0_6a19a0 status=cleaned name=sub_1406a19a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a19a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a19f0 symbol=SQ_ClientEnt_void0_6a19f0 status=cleaned name=sub_1406a19f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a19f0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a1c50 symbol=SQ_ClientEnt_void_bool1_6a1c50 status=cleaned name=sub_1406a1c50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a1c50(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a2b00 symbol=SQ_ClientEnt_void0_6a2b00 status=cleaned name=sub_1406a2b00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2b00(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a2b50 symbol=SQ_ClientEnt_void0_6a2b50 status=cleaned name=sub_1406a2b50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2b50(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a2ba0 symbol=SQ_ClientEnt_void0_6a2ba0 status=cleaned name=sub_1406a2ba0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2ba0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a2bf0 symbol=SQ_ClientEnt_void0_6a2bf0 status=cleaned name=sub_1406a2bf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2bf0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a2d00 symbol=SQ_ClientEnt_void0_6a2d00 status=cleaned name=sub_1406a2d00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2d00(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a2da0 symbol=SQ_ClientEnt_void0_6a2da0 status=cleaned name=sub_1406a2da0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2da0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a2df0 symbol=SQ_ClientEnt_void0_6a2df0 status=cleaned name=sub_1406a2df0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2df0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a2e40 symbol=SQ_ClientEnt_void0_6a2e40 status=cleaned name=sub_1406a2e40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2e40(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a2ff0 symbol=SQ_ClientEnt_void_flt1_6a2ff0 status=cleaned name=sub_1406a2ff0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a2ff0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a3060 symbol=SQ_ClientEnt_void_flt1_6a3060 status=cleaned name=sub_1406a3060 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a3060(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a3db0 symbol=SQ_ClientEnt_void0_6a3db0 status=cleaned name=sub_1406a3db0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a3db0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a3e80 symbol=SQ_ClientEnt_void_flt1_6a3e80 status=cleaned name=sub_1406a3e80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a3e80(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a5330 symbol=SQ_ClientEnt_void_int1_6a5330 status=cleaned name=sub_1406a5330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a5330(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a5460 symbol=SQ_ClientEnt_void_bool1_6a5460 status=cleaned name=sub_1406a5460 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a5460(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a54c0 symbol=SQ_ClientEnt_void0_6a54c0 status=cleaned name=sub_1406a54c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a54c0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a5510 symbol=SQ_ClientEnt_void0_6a5510 status=cleaned name=sub_1406a5510 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a5510(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a5670 symbol=SQ_ClientEnt_void0_6a5670 status=cleaned name=sub_1406a5670 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a5670(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a56c0 symbol=SQ_ClientEnt_void0_6a56c0 status=cleaned name=sub_1406a56c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a56c0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a5770 symbol=SQ_ClientEnt_void0_6a5770 status=cleaned name=sub_1406a5770 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a5770(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a57c0 symbol=SQ_ClientEnt_void0_6a57c0 status=cleaned name=sub_1406a57c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a57c0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a5810 symbol=SQ_ClientEnt_void_str1_6a5810 status=cleaned name=sub_1406a5810 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6a5810(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetStr_CES(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a61c0 symbol=SQ_ClientEnt_void_flt2_6a61c0 status=cleaned name=sub_1406a61c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_6a61c0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    SQObject_CES* stack = vm->m_pStackBase;
    f32 b = SQ_ArgToFloat_CES(&stack[2]);
    f32 a = SQ_ArgToFloat_CES(&stack[1]);
    Ent_SetFloat2_CES(ent, a, b);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a6250 symbol=SQ_ClientEnt_void0_6a6250 status=cleaned name=sub_1406a6250 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a6250(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a62a0 symbol=SQ_ClientEnt_void_flt2_6a62a0 status=cleaned name=sub_1406a62a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_6a62a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    SQObject_CES* stack = vm->m_pStackBase;
    f32 b = SQ_ArgToFloat_CES(&stack[2]);
    f32 a = SQ_ArgToFloat_CES(&stack[1]);
    Ent_SetFloat2_CES(ent, a, b);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a6330 symbol=SQ_ClientEnt_void_bool1_6a6330 status=cleaned name=sub_1406a6330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a6330(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a6390 symbol=SQ_ClientEnt_void_int1_6a6390 status=cleaned name=sub_1406a6390 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a6390(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a6400 symbol=SQ_ClientEnt_void_flt1_6a6400 status=cleaned name=sub_1406a6400 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a6400(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a6470 symbol=SQ_ClientEnt_void_vec1_6a6470 status=cleaned name=sub_1406a6470 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6a6470(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a6d30 symbol=SQ_ClientEnt_void0_6a6d30 status=cleaned name=sub_1406a6d30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a6d30(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a6e00 symbol=SQ_ClientEnt_void0_6a6e00 status=cleaned name=sub_1406a6e00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a6e00(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a6e50 symbol=SQ_ClientEnt_void0_6a6e50 status=cleaned name=sub_1406a6e50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a6e50(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a6f00 symbol=SQ_ClientEnt_void_bool1_6a6f00 status=cleaned name=sub_1406a6f00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a6f00(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a6fc0 symbol=SQ_ClientEnt_void_int1_6a6fc0 status=cleaned name=sub_1406a6fc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a6fc0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a7030 symbol=SQ_ClientEnt_void0_6a7030 status=cleaned name=sub_1406a7030 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a7030(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a7080 symbol=SQ_ClientEnt_void0_6a7080 status=cleaned name=sub_1406a7080 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a7080(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a70d0 symbol=SQ_ClientEnt_void_flt1_6a70d0 status=cleaned name=sub_1406a70d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a70d0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a7140 symbol=SQ_ClientEnt_void_int1_6a7140 status=cleaned name=sub_1406a7140 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a7140(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a71b0 symbol=SQ_ClientEnt_void_int1_6a71b0 status=cleaned name=sub_1406a71b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a71b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a7530 symbol=SQ_ClientEnt_void_bool1_6a7530 status=cleaned name=sub_1406a7530 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a7530(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a7590 symbol=SQ_ClientEnt_void_bool1_6a7590 status=cleaned name=sub_1406a7590 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a7590(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a75f0 symbol=SQ_ClientEnt_void_bool1_6a75f0 status=cleaned name=sub_1406a75f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a75f0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a7860 symbol=SQ_ClientEnt_void0_6a7860 status=cleaned name=sub_1406a7860 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a7860(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a78b0 symbol=SQ_ClientEnt_void0_6a78b0 status=cleaned name=sub_1406a78b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a78b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a7aa0 symbol=SQ_ClientEnt_void_flt1_6a7aa0 status=cleaned name=sub_1406a7aa0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a7aa0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a7bd0 symbol=SQ_ClientEnt_void_bool1_6a7bd0 status=cleaned name=sub_1406a7bd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a7bd0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a7c30 symbol=SQ_ClientEnt_void0_6a7c30 status=cleaned name=sub_1406a7c30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a7c30(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a7c80 symbol=SQ_ClientEnt_void0_6a7c80 status=cleaned name=sub_1406a7c80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a7c80(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8010 symbol=SQ_ClientEnt_void0_6a8010 status=cleaned name=sub_1406a8010 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a8010(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8060 symbol=SQ_ClientEnt_void0_6a8060 status=cleaned name=sub_1406a8060 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a8060(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8130 symbol=SQ_ClientEnt_void_int1_6a8130 status=cleaned name=sub_1406a8130 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a8130(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a81a0 symbol=SQ_ClientEnt_void_int1_6a81a0 status=cleaned name=sub_1406a81a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a81a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8210 symbol=SQ_ClientEnt_void_int1_6a8210 status=cleaned name=sub_1406a8210 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a8210(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8280 symbol=SQ_ClientEnt_void0_6a8280 status=cleaned name=sub_1406a8280 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a8280(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8350 symbol=SQ_ClientEnt_void0_6a8350 status=cleaned name=sub_1406a8350 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a8350(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8570 symbol=SQ_ClientEnt_void_flt1_6a8570 status=cleaned name=sub_1406a8570 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8570(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a85e0 symbol=SQ_ClientEnt_void_flt1_6a85e0 status=cleaned name=sub_1406a85e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a85e0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8650 symbol=SQ_ClientEnt_void_flt1_6a8650 status=cleaned name=sub_1406a8650 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8650(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a86c0 symbol=SQ_ClientEnt_void_int1_6a86c0 status=cleaned name=sub_1406a86c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a86c0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8730 symbol=SQ_ClientEnt_void_flt1_6a8730 status=cleaned name=sub_1406a8730 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8730(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a87a0 symbol=SQ_ClientEnt_void_flt1_6a87a0 status=cleaned name=sub_1406a87a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a87a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8810 symbol=SQ_ClientEnt_void_flt1_6a8810 status=cleaned name=sub_1406a8810 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8810(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8880 symbol=SQ_ClientEnt_void_flt1_6a8880 status=cleaned name=sub_1406a8880 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8880(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a88f0 symbol=SQ_ClientEnt_void_flt1_6a88f0 status=cleaned name=sub_1406a88f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a88f0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8960 symbol=SQ_ClientEnt_void_flt1_6a8960 status=cleaned name=sub_1406a8960 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8960(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8b50 symbol=SQ_ClientEnt_void_bool1_6a8b50 status=cleaned name=sub_1406a8b50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a8b50(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8bb0 symbol=SQ_ClientEnt_void_int1_6a8bb0 status=cleaned name=sub_1406a8bb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a8bb0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a8c20 symbol=SQ_ClientEnt_void0_6a8c20 status=cleaned name=sub_1406a8c20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a8c20(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a94a0 symbol=SQ_ClientEnt_void_bool1_6a94a0 status=cleaned name=sub_1406a94a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a94a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a9bb0 symbol=SQ_ClientEnt_void_bool1_6a9bb0 status=cleaned name=sub_1406a9bb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a9bb0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a9c10 symbol=SQ_ClientEnt_void0_6a9c10 status=cleaned name=sub_1406a9c10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a9c10(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a9c60 symbol=SQ_ClientEnt_void0_6a9c60 status=cleaned name=sub_1406a9c60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a9c60(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a9cb0 symbol=SQ_ClientEnt_void_int1_6a9cb0 status=cleaned name=sub_1406a9cb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a9cb0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406a9d20 symbol=SQ_ClientEnt_void_int1_6a9d20 status=cleaned name=sub_1406a9d20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a9d20(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aa010 symbol=SQ_ClientEnt_void_int1_6aa010 status=cleaned name=sub_1406aa010 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6aa010(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aa080 symbol=SQ_ClientEnt_void_bool1_6aa080 status=cleaned name=sub_1406aa080 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6aa080(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aa270 symbol=SQ_ClientEnt_void0_6aa270 status=cleaned name=sub_1406aa270 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa270(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aa2c0 symbol=SQ_ClientEnt_void0_6aa2c0 status=cleaned name=sub_1406aa2c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa2c0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aa310 symbol=SQ_ClientEnt_void0_6aa310 status=cleaned name=sub_1406aa310 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa310(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aa360 symbol=SQ_ClientEnt_void0_6aa360 status=cleaned name=sub_1406aa360 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa360(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aa3b0 symbol=SQ_ClientEnt_void0_6aa3b0 status=cleaned name=sub_1406aa3b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa3b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aa400 symbol=SQ_ClientEnt_void0_6aa400 status=cleaned name=sub_1406aa400 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa400(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aa4b0 symbol=SQ_ClientEnt_void0_6aa4b0 status=cleaned name=sub_1406aa4b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa4b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aa500 symbol=SQ_ClientEnt_void0_6aa500 status=cleaned name=sub_1406aa500 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa500(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aa550 symbol=SQ_ClientEnt_void_bool1_6aa550 status=cleaned name=sub_1406aa550 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6aa550(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aaff0 symbol=SQ_ClientEnt_void_str1_6aaff0 status=cleaned name=sub_1406aaff0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6aaff0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetStr_CES(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ab0e0 symbol=SQ_ClientEnt_void_str1_6ab0e0 status=cleaned name=sub_1406ab0e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6ab0e0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetStr_CES(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ab1d0 symbol=SQ_ClientEnt_void_str1_6ab1d0 status=cleaned name=sub_1406ab1d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6ab1d0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetStr_CES(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ab230 symbol=SQ_ClientEnt_void0_6ab230 status=cleaned name=sub_1406ab230 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ab230(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ab280 symbol=SQ_ClientEnt_void_flt1_6ab280 status=cleaned name=sub_1406ab280 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6ab280(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ab4a0 symbol=SQ_ClientEnt_void_str1_6ab4a0 status=cleaned name=sub_1406ab4a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6ab4a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetStr_CES(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ac1f0 symbol=SQ_ClientEnt_void_vec1_6ac1f0 status=cleaned name=sub_1406ac1f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6ac1f0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ac250 symbol=SQ_ClientEnt_void_vec1_6ac250 status=cleaned name=sub_1406ac250 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6ac250(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ac450 symbol=SQ_ClientEnt_void_vec1_6ac450 status=cleaned name=sub_1406ac450 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6ac450(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ac4b0 symbol=SQ_ClientEnt_void_vec1_6ac4b0 status=cleaned name=sub_1406ac4b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6ac4b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ac760 symbol=SQ_ClientEnt_void0_6ac760 status=cleaned name=sub_1406ac760 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ac760(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ac7b0 symbol=SQ_ClientEnt_void0_6ac7b0 status=cleaned name=sub_1406ac7b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ac7b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ac980 symbol=SQ_ClientEnt_void_int1_6ac980 status=cleaned name=sub_1406ac980 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ac980(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ac9f0 symbol=SQ_ClientEnt_void0_6ac9f0 status=cleaned name=sub_1406ac9f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ac9f0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aca40 symbol=SQ_ClientEnt_void_vec1_6aca40 status=cleaned name=sub_1406aca40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6aca40(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406acaa0 symbol=SQ_ClientEnt_void_vec1_6acaa0 status=cleaned name=sub_1406acaa0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6acaa0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ace10 symbol=SQ_ClientEnt_void_int1_6ace10 status=cleaned name=sub_1406ace10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ace10(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ace80 symbol=SQ_ClientEnt_void_flt1_6ace80 status=cleaned name=sub_1406ace80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6ace80(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406acfa0 symbol=SQ_ClientEnt_void_flt1_6acfa0 status=cleaned name=sub_1406acfa0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6acfa0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ad0c0 symbol=SQ_ClientEnt_void_flt1_6ad0c0 status=cleaned name=sub_1406ad0c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6ad0c0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ad1e0 symbol=SQ_ClientEnt_void_int1_6ad1e0 status=cleaned name=sub_1406ad1e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ad1e0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ad380 symbol=SQ_ClientEnt_void_int1_6ad380 status=cleaned name=sub_1406ad380 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ad380(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ad3f0 symbol=SQ_ClientEnt_void_int1_6ad3f0 status=cleaned name=sub_1406ad3f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ad3f0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ad7a0 symbol=SQ_ClientEnt_void0_6ad7a0 status=cleaned name=sub_1406ad7a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ad7a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ad7f0 symbol=SQ_ClientEnt_void0_6ad7f0 status=cleaned name=sub_1406ad7f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ad7f0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ad840 symbol=SQ_ClientEnt_void0_6ad840 status=cleaned name=sub_1406ad840 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ad840(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ad890 symbol=SQ_ClientEnt_void_flt2_6ad890 status=cleaned name=sub_1406ad890 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_6ad890(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    SQObject_CES* stack = vm->m_pStackBase;
    f32 b = SQ_ArgToFloat_CES(&stack[2]);
    f32 a = SQ_ArgToFloat_CES(&stack[1]);
    Ent_SetFloat2_CES(ent, a, b);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aded0 symbol=SQ_ClientEnt_void0_6aded0 status=cleaned name=sub_1406aded0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aded0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406adf20 symbol=SQ_ClientEnt_void0_6adf20 status=cleaned name=sub_1406adf20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6adf20(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406adf70 symbol=SQ_ClientEnt_void0_6adf70 status=cleaned name=sub_1406adf70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6adf70(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406adfc0 symbol=SQ_ClientEnt_void0_6adfc0 status=cleaned name=sub_1406adfc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6adfc0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ae010 symbol=SQ_ClientEnt_void0_6ae010 status=cleaned name=sub_1406ae010 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae010(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ae060 symbol=SQ_ClientEnt_void0_6ae060 status=cleaned name=sub_1406ae060 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae060(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ae0b0 symbol=SQ_ClientEnt_void0_6ae0b0 status=cleaned name=sub_1406ae0b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae0b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ae100 symbol=SQ_ClientEnt_void0_6ae100 status=cleaned name=sub_1406ae100 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae100(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ae150 symbol=SQ_ClientEnt_void0_6ae150 status=cleaned name=sub_1406ae150 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae150(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ae1a0 symbol=SQ_ClientEnt_void0_6ae1a0 status=cleaned name=sub_1406ae1a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae1a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406ae750 symbol=SQ_ClientEnt_void_int1_6ae750 status=cleaned name=sub_1406ae750 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ae750(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aef00 symbol=SQ_ClientEnt_void_flt1_6aef00 status=cleaned name=sub_1406aef00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6aef00(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406af020 symbol=SQ_ClientEnt_void0_6af020 status=cleaned name=sub_1406af020 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6af020(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406af120 symbol=SQ_ClientEnt_void_flt1_6af120 status=cleaned name=sub_1406af120 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6af120(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406af240 symbol=SQ_ClientEnt_void_flt1_6af240 status=cleaned name=sub_1406af240 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6af240(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406af2b0 symbol=SQ_ClientEnt_void_flt1_6af2b0 status=cleaned name=sub_1406af2b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6af2b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406af3d0 symbol=SQ_ClientEnt_void_bool1_6af3d0 status=cleaned name=sub_1406af3d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6af3d0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406af4a0 symbol=SQ_ClientEnt_void_flt2_6af4a0 status=cleaned name=sub_1406af4a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_6af4a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    SQObject_CES* stack = vm->m_pStackBase;
    f32 b = SQ_ArgToFloat_CES(&stack[2]);
    f32 a = SQ_ArgToFloat_CES(&stack[1]);
    Ent_SetFloat2_CES(ent, a, b);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406af830 symbol=SQ_ClientEnt_void0_6af830 status=cleaned name=sub_1406af830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6af830(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406af880 symbol=SQ_ClientEnt_void0_6af880 status=cleaned name=sub_1406af880 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6af880(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406af8d0 symbol=SQ_ClientEnt_void0_6af8d0 status=cleaned name=sub_1406af8d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6af8d0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406af920 symbol=SQ_ClientEnt_void_bool1_6af920 status=cleaned name=sub_1406af920 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6af920(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406afa30 symbol=SQ_ClientEnt_void_flt1_6afa30 status=cleaned name=sub_1406afa30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6afa30(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406afb10 symbol=SQ_ClientEnt_void0_6afb10 status=cleaned name=sub_1406afb10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6afb10(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406afd30 symbol=SQ_ClientEnt_void_str1_6afd30 status=cleaned name=sub_1406afd30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6afd30(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetStr_CES(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406afd90 symbol=SQ_ClientEnt_void_bool1_6afd90 status=cleaned name=sub_1406afd90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6afd90(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406afdf0 symbol=SQ_ClientEnt_void0_6afdf0 status=cleaned name=sub_1406afdf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6afdf0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406afed0 symbol=SQ_ClientEnt_void_str1_6afed0 status=cleaned name=sub_1406afed0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6afed0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetStr_CES(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aff30 symbol=SQ_ClientEnt_void_str1_6aff30 status=cleaned name=sub_1406aff30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6aff30(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetStr_CES(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406aff90 symbol=SQ_ClientEnt_void_str1_6aff90 status=cleaned name=sub_1406aff90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6aff90(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetStr_CES(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406b0720 symbol=SQ_ClientEnt_void_int1_6b0720 status=cleaned name=sub_1406b0720 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6b0720(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406b0840 symbol=SQ_ClientEnt_void_int1_6b0840 status=cleaned name=sub_1406b0840 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6b0840(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406b08b0 symbol=SQ_ClientEnt_void_str1_6b08b0 status=cleaned name=sub_1406b08b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6b08b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetStr_CES(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406b0bd0 symbol=SQ_ClientEnt_void_int1_6b0bd0 status=cleaned name=sub_1406b0bd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6b0bd0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406b1230 symbol=SQ_ClientEnt_void_flt1_6b1230 status=cleaned name=sub_1406b1230 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6b1230(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406b12a0 symbol=SQ_ClientEnt_void0_6b12a0 status=cleaned name=sub_1406b12a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6b12a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406b1350 symbol=SQ_ClientEnt_void_str1_6b1350 status=cleaned name=sub_1406b1350 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6b1350(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetStr_CES(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1406b13b0 symbol=SQ_ClientEnt_void_bool1_6b13b0 status=cleaned name=sub_1406b13b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6b13b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x140709d90 symbol=SQ_ClientEnt_vm_call_709d90 status=cleaned name=sub_140709d90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_709d90(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x140709de0 symbol=SQ_ClientEnt_vm_call_709de0 status=cleaned name=sub_140709de0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_709de0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x140709e30 symbol=SQ_ClientEnt_vm_call_709e30 status=cleaned name=sub_140709e30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_709e30(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 ret = Ent_VMCall_CES(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

// @decomp va=0x14070ba20 symbol=SQ_ClientEnt_void_bool1_70ba20 status=cleaned name=sub_14070ba20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_70ba20(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070ba80 symbol=SQ_ClientEnt_void_flt2_70ba80 status=cleaned name=sub_14070ba80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_70ba80(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    SQObject_CES* stack = vm->m_pStackBase;
    f32 b = SQ_ArgToFloat_CES(&stack[2]);
    f32 a = SQ_ArgToFloat_CES(&stack[1]);
    Ent_SetFloat2_CES(ent, a, b);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070bb10 symbol=SQ_ClientEnt_void_int1_70bb10 status=cleaned name=sub_14070bb10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_70bb10(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070bb80 symbol=SQ_ClientEnt_void_bool1_70bb80 status=cleaned name=sub_14070bb80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_70bb80(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070be10 symbol=SQ_ClientEnt_void0_70be10 status=cleaned name=sub_14070be10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_70be10(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070bf90 symbol=SQ_ClientEnt_void_flt1_70bf90 status=cleaned name=sub_14070bf90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70bf90(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c000 symbol=SQ_ClientEnt_void_vec1_70c000 status=cleaned name=sub_14070c000 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_70c000(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c060 symbol=SQ_ClientEnt_void_int1_70c060 status=cleaned name=sub_14070c060 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_70c060(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c0d0 symbol=SQ_ClientEnt_void_int1_70c0d0 status=cleaned name=sub_14070c0d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_70c0d0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c140 symbol=SQ_ClientEnt_void_bool1_70c140 status=cleaned name=sub_14070c140 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_70c140(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c1a0 symbol=SQ_ClientEnt_void_bool1_70c1a0 status=cleaned name=sub_14070c1a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_70c1a0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c200 symbol=SQ_ClientEnt_void_flt1_70c200 status=cleaned name=sub_14070c200 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c200(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c270 symbol=SQ_ClientEnt_void_bool1_70c270 status=cleaned name=sub_14070c270 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_70c270(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c2d0 symbol=SQ_ClientEnt_void_flt1_70c2d0 status=cleaned name=sub_14070c2d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c2d0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c340 symbol=SQ_ClientEnt_void_flt1_70c340 status=cleaned name=sub_14070c340 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c340(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c3b0 symbol=SQ_ClientEnt_void_flt1_70c3b0 status=cleaned name=sub_14070c3b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c3b0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c420 symbol=SQ_ClientEnt_void_flt1_70c420 status=cleaned name=sub_14070c420 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c420(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c490 symbol=SQ_ClientEnt_void_flt1_70c490 status=cleaned name=sub_14070c490 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c490(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c500 symbol=SQ_ClientEnt_void_vec1_70c500 status=cleaned name=sub_14070c500 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_70c500(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c560 symbol=SQ_ClientEnt_void_vec1_70c560 status=cleaned name=sub_14070c560 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_70c560(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070c870 symbol=SQ_ClientEnt_void_int1_70c870 status=cleaned name=sub_14070c870 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_70c870(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14070ca40 symbol=SQ_ClientEnt_void_flt1_70ca40 status=cleaned name=sub_14070ca40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70ca40(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x140849ea0 symbol=SQ_ClientEnt_void_bool1_849ea0 status=cleaned name=sub_140849ea0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_849ea0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x140849f60 symbol=SQ_ClientEnt_void0_849f60 status=cleaned name=sub_140849f60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_849f60(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14084a330 symbol=SQ_ClientEnt_void_vec1_84a330 status=cleaned name=sub_14084a330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_84a330(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14084a390 symbol=SQ_ClientEnt_void_vec1_84a390 status=cleaned name=sub_14084a390 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_84a390(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetVec_CES(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x14084a450 symbol=SQ_ClientEnt_void0_84a450 status=cleaned name=sub_14084a450 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_84a450(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fbc20 symbol=SQ_ClientEnt_void_bool1_8fbc20 status=cleaned name=sub_1408fbc20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_8fbc20(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fbc80 symbol=SQ_ClientEnt_void_bool1_8fbc80 status=cleaned name=sub_1408fbc80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_8fbc80(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fbd50 symbol=SQ_ClientEnt_void_vec_flt3_8fbd50 status=cleaned name=sub_1408fbd50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec_flt3_8fbd50(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    SQObject_CES* stack = vm->m_pStackBase;
    f32 c = SQ_ArgToFloat_CES(&stack[4]);
    f32 b = SQ_ArgToFloat_CES(&stack[3]);
    f32 a = SQ_ArgToFloat_CES(&stack[2]);
    Ent_SetVecFloat3_CES(ent, (const Vector*)&stack[1].m_flVecX, a, b, c);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fbe60 symbol=SQ_ClientEnt_void_vec_flt3_8fbe60 status=cleaned name=sub_1408fbe60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec_flt3_8fbe60(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    SQObject_CES* stack = vm->m_pStackBase;
    f32 c = SQ_ArgToFloat_CES(&stack[4]);
    f32 b = SQ_ArgToFloat_CES(&stack[3]);
    f32 a = SQ_ArgToFloat_CES(&stack[2]);
    Ent_SetVecFloat3_CES(ent, (const Vector*)&stack[1].m_flVecX, a, b, c);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fbf10 symbol=SQ_ClientEnt_void_vec_flt3_8fbf10 status=cleaned name=sub_1408fbf10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec_flt3_8fbf10(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    SQObject_CES* stack = vm->m_pStackBase;
    f32 c = SQ_ArgToFloat_CES(&stack[4]);
    f32 b = SQ_ArgToFloat_CES(&stack[3]);
    f32 a = SQ_ArgToFloat_CES(&stack[2]);
    Ent_SetVecFloat3_CES(ent, (const Vector*)&stack[1].m_flVecX, a, b, c);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fbfc0 symbol=SQ_ClientEnt_void0_8fbfc0 status=cleaned name=sub_1408fbfc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_8fbfc0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fc580 symbol=SQ_ClientEnt_void_flt1_8fc580 status=cleaned name=sub_1408fc580 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_8fc580(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fc8f0 symbol=SQ_ClientEnt_void_int1_8fc8f0 status=cleaned name=sub_1408fc8f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_8fc8f0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fcc20 symbol=SQ_ClientEnt_void_flt1_8fcc20 status=cleaned name=sub_1408fcc20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_8fcc20(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    Ent_SetFloat_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fcd10 symbol=SQ_ClientEnt_void_int1_8fcd10 status=cleaned name=sub_1408fcd10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_8fcd10(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fcd80 symbol=SQ_ClientEnt_void_int1_8fcd80 status=cleaned name=sub_1408fcd80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_8fcd80(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    Ent_SetInt_CES(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fcdf0 symbol=SQ_ClientEnt_void_bool1_8fcdf0 status=cleaned name=sub_1408fcdf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_8fcdf0(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_SetBool_CES(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fcf00 symbol=SQ_ClientEnt_void0_8fcf00 status=cleaned name=sub_1408fcf00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_8fcf00(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

// @decomp va=0x1408fcf50 symbol=SQ_ClientEnt_void0_8fcf50 status=cleaned name=sub_1408fcf50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_8fcf50(SQVM_CES* vm)
{
    void* ent;
    if (!sq_getentity_CES(vm, &ent))
        return -1;
    Ent_Action_CES(ent);
    return SQ_CheckErr_CES(vm, 0);
}

} // extern "C"
