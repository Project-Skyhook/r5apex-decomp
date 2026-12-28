// Shared weapon and combat Squirrel script native entity wrappers.

#include "tier0/platform.h"

struct SQObject_WSB2
{
    u64 m_uType;                // +0x00
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        u8* m_pStringObj;
        void* m_pPtr;
        u64 m_uRaw;
    };                          // +0x08
};

struct SQSharedState_WSB2
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_WSB2
{
    u8 pad_00[0x58];
    SQObject_WSB2* m_pStackBase; // +0x58
    SQSharedState_WSB2* m_pShared; // +0x60
};

extern "C" u8 sq_getentity_WSB2(SQVM_WSB2* vm, void** outEnt);
extern "C" void SQScript_ReportError_WSB2(void* handler, SQVM_WSB2* vm);
extern "C" void sq_pushbool_WSB2(SQVM_WSB2* vm, bool val);
extern "C" void sq_pushstring_WSB2(SQVM_WSB2* vm, const char* str, s32 len);

extern "C" bool SQEnt_BoolQuery_WSB2(void* ent);
extern "C" const char* SQEnt_StrQuery_WSB2(void* ent);
extern "C" s32 SQEnt_VMCall_WSB2(void* ent, SQVM_WSB2* vm);
extern "C" void SQEnt_VoidCall_WSB2(void* ent);
extern "C" void SQEnt_IntCall_WSB2(void* ent, s32 a1);
extern "C" void SQEnt_Int2Call_WSB2(void* ent, s32 a1, s32 a2);
extern "C" void SQEnt_BoolCall_WSB2(void* ent, bool a1);
extern "C" void SQEnt_StrCall_WSB2(void* ent, const char* a1);
extern "C" void SQEnt_Float2Call_WSB2(void* ent, f32 a1, f32 a2);
extern "C" void SQEnt_Float4Call_WSB2(void* ent, f32 a1, f32 a2, f32 a3, f32 a4);

static FORCEINLINE s32 SQCheckError_WSB2(SQVM_WSB2* vm, s32 retCount)
{
    SQSharedState_WSB2* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQScript_ReportError_WSB2(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQGetIntArg_WSB2(SQObject_WSB2* arg)
{
    return (*(u32*)arg == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQGetFloatArg_WSB2(SQObject_WSB2* arg)
{
    return (*(u32*)arg == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}

// @decomp va=0x140a1ade0 symbol=SQ_WeaponEnt_vmcall_0x140a1ade0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a1ade0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a1ade0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a1ae30 symbol=SQ_WeaponEnt_vmcall_0x140a1ae30 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a1ae30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a1ae30(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a1ae80 symbol=SQ_WeaponEnt_vmcall_0x140a1ae80 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a1ae80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a1ae80(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a1aed0 symbol=SQ_WeaponEnt_vmcall_0x140a1aed0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a1aed0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a1aed0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a1af20 symbol=SQ_WeaponEnt_vmcall_0x140a1af20 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a1af20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a1af20(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a1af70 symbol=SQ_WeaponEnt_vmcall_0x140a1af70 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a1af70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a1af70(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a1afc0 symbol=SQ_WeaponEnt_vmcall_0x140a1afc0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a1afc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a1afc0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61900 symbol=SQ_WeaponEnt_vmcall_0x140a61900 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61900 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61900(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61950 symbol=SQ_WeaponEnt_vmcall_0x140a61950 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61950 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61950(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61aa0 symbol=SQ_WeaponEnt_vmcall_0x140a61aa0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61aa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61aa0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61af0 symbol=SQ_WeaponEnt_vmcall_0x140a61af0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61af0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61af0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61b40 symbol=SQ_WeaponEnt_vmcall_0x140a61b40 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61b40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61b40(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61b90 symbol=SQ_WeaponEnt_vmcall_0x140a61b90 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61b90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61b90(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61be0 symbol=SQ_WeaponEnt_vmcall_0x140a61be0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61be0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61be0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61c30 symbol=SQ_WeaponEnt_vmcall_0x140a61c30 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61c30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61c30(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61e60 symbol=SQ_WeaponEnt_vmcall_0x140a61e60 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61e60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61e60(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61eb0 symbol=SQ_WeaponEnt_vmcall_0x140a61eb0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61eb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61eb0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61f00 symbol=SQ_WeaponEnt_vmcall_0x140a61f00 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61f00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61f00(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61f50 symbol=SQ_WeaponEnt_vmcall_0x140a61f50 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61f50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61f50(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61fa0 symbol=SQ_WeaponEnt_vmcall_0x140a61fa0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61fa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61fa0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a61ff0 symbol=SQ_WeaponEnt_vmcall_0x140a61ff0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a61ff0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a61ff0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a62040 symbol=SQ_WeaponEnt_vmcall_0x140a62040 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a62040 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a62040(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a62090 symbol=SQ_WeaponEnt_vmcall_0x140a62090 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a62090 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a62090(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a620e0 symbol=SQ_WeaponEnt_vmcall_0x140a620e0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a620e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a620e0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a62130 symbol=SQ_WeaponEnt_vmcall_0x140a62130 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a62130 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a62130(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a62180 symbol=SQ_WeaponEnt_vmcall_0x140a62180 status=cleaned name=SQ_WeaponEnt_vmcall_0x140a62180 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140a62180(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140fdfc40 symbol=SQ_WeaponEnt_vmcall_0x140fdfc40 status=cleaned name=SQ_WeaponEnt_vmcall_0x140fdfc40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140fdfc40(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140fdfc90 symbol=SQ_WeaponEnt_vmcall_0x140fdfc90 status=cleaned name=SQ_WeaponEnt_vmcall_0x140fdfc90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140fdfc90(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140fdfce0 symbol=SQ_WeaponEnt_vmcall_0x140fdfce0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140fdfce0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140fdfce0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140fdfd30 symbol=SQ_WeaponEnt_vmcall_0x140fdfd30 status=cleaned name=SQ_WeaponEnt_vmcall_0x140fdfd30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140fdfd30(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140fdfd80 symbol=SQ_WeaponEnt_vmcall_0x140fdfd80 status=cleaned name=SQ_WeaponEnt_vmcall_0x140fdfd80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140fdfd80(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140fdfdd0 symbol=SQ_WeaponEnt_vmcall_0x140fdfdd0 status=cleaned name=SQ_WeaponEnt_vmcall_0x140fdfdd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140fdfdd0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140fdfe20 symbol=SQ_WeaponEnt_vmcall_0x140fdfe20 status=cleaned name=SQ_WeaponEnt_vmcall_0x140fdfe20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x140fdfe20(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x141020f00 symbol=SQ_WeaponEnt_vmcall_0x141020f00 status=cleaned name=SQ_WeaponEnt_vmcall_0x141020f00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x141020f00(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x141020f50 symbol=SQ_WeaponEnt_vmcall_0x141020f50 status=cleaned name=SQ_WeaponEnt_vmcall_0x141020f50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x141020f50(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x141021040 symbol=SQ_WeaponEnt_vmcall_0x141021040 status=cleaned name=SQ_WeaponEnt_vmcall_0x141021040 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x141021040(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x141021090 symbol=SQ_WeaponEnt_vmcall_0x141021090 status=cleaned name=SQ_WeaponEnt_vmcall_0x141021090 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x141021090(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x1410210e0 symbol=SQ_WeaponEnt_vmcall_0x1410210e0 status=cleaned name=SQ_WeaponEnt_vmcall_0x1410210e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x1410210e0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x141021130 symbol=SQ_WeaponEnt_vmcall_0x141021130 status=cleaned name=SQ_WeaponEnt_vmcall_0x141021130 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x141021130(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x141021180 symbol=SQ_WeaponEnt_vmcall_0x141021180 status=cleaned name=SQ_WeaponEnt_vmcall_0x141021180 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x141021180(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x1410211d0 symbol=SQ_WeaponEnt_vmcall_0x1410211d0 status=cleaned name=SQ_WeaponEnt_vmcall_0x1410211d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x1410211d0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x141021220 symbol=SQ_WeaponEnt_vmcall_0x141021220 status=cleaned name=SQ_WeaponEnt_vmcall_0x141021220 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x141021220(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x141021320 symbol=SQ_WeaponEnt_vmcall_0x141021320 status=cleaned name=SQ_WeaponEnt_vmcall_0x141021320 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vmcall_0x141021320(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 ret = SQEnt_VMCall_WSB2(ent, vm);
    return SQCheckError_WSB2(vm, ret);
}

// @decomp va=0x140a1d970 symbol=SQ_WeaponEnt_void0_0x140a1d970 status=cleaned name=SQ_WeaponEnt_void0_0x140a1d970 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a1d970(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a62370 symbol=SQ_WeaponEnt_void0_0x140a62370 status=cleaned name=SQ_WeaponEnt_void0_0x140a62370 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a62370(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a62830 symbol=SQ_WeaponEnt_void0_0x140a62830 status=cleaned name=SQ_WeaponEnt_void0_0x140a62830 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a62830(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a629d0 symbol=SQ_WeaponEnt_void0_0x140a629d0 status=cleaned name=SQ_WeaponEnt_void0_0x140a629d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a629d0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a62a20 symbol=SQ_WeaponEnt_void0_0x140a62a20 status=cleaned name=SQ_WeaponEnt_void0_0x140a62a20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a62a20(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a636d0 symbol=SQ_WeaponEnt_void0_0x140a636d0 status=cleaned name=SQ_WeaponEnt_void0_0x140a636d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a636d0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a63720 symbol=SQ_WeaponEnt_void0_0x140a63720 status=cleaned name=SQ_WeaponEnt_void0_0x140a63720 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a63720(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a64900 symbol=SQ_WeaponEnt_void0_0x140a64900 status=cleaned name=SQ_WeaponEnt_void0_0x140a64900 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a64900(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a64b80 symbol=SQ_WeaponEnt_void0_0x140a64b80 status=cleaned name=SQ_WeaponEnt_void0_0x140a64b80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a64b80(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a65080 symbol=SQ_WeaponEnt_void0_0x140a65080 status=cleaned name=SQ_WeaponEnt_void0_0x140a65080 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a65080(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a65a60 symbol=SQ_WeaponEnt_void0_0x140a65a60 status=cleaned name=SQ_WeaponEnt_void0_0x140a65a60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a65a60(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a65d70 symbol=SQ_WeaponEnt_void0_0x140a65d70 status=cleaned name=SQ_WeaponEnt_void0_0x140a65d70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a65d70(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a66310 symbol=SQ_WeaponEnt_void0_0x140a66310 status=cleaned name=SQ_WeaponEnt_void0_0x140a66310 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a66310(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a670c0 symbol=SQ_WeaponEnt_void0_0x140a670c0 status=cleaned name=SQ_WeaponEnt_void0_0x140a670c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a670c0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a67180 symbol=SQ_WeaponEnt_void0_0x140a67180 status=cleaned name=SQ_WeaponEnt_void0_0x140a67180 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a67180(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a67af0 symbol=SQ_WeaponEnt_void0_0x140a67af0 status=cleaned name=SQ_WeaponEnt_void0_0x140a67af0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140a67af0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140fe1450 symbol=SQ_WeaponEnt_void0_0x140fe1450 status=cleaned name=SQ_WeaponEnt_void0_0x140fe1450 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140fe1450(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140fe14a0 symbol=SQ_WeaponEnt_void0_0x140fe14a0 status=cleaned name=SQ_WeaponEnt_void0_0x140fe14a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140fe14a0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140fe1610 symbol=SQ_WeaponEnt_void0_0x140fe1610 status=cleaned name=SQ_WeaponEnt_void0_0x140fe1610 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140fe1610(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140fe1660 symbol=SQ_WeaponEnt_void0_0x140fe1660 status=cleaned name=SQ_WeaponEnt_void0_0x140fe1660 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140fe1660(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140fe2640 symbol=SQ_WeaponEnt_void0_0x140fe2640 status=cleaned name=SQ_WeaponEnt_void0_0x140fe2640 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140fe2640(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140fe3cc0 symbol=SQ_WeaponEnt_void0_0x140fe3cc0 status=cleaned name=SQ_WeaponEnt_void0_0x140fe3cc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x140fe3cc0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141021f60 symbol=SQ_WeaponEnt_void0_0x141021f60 status=cleaned name=SQ_WeaponEnt_void0_0x141021f60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x141021f60(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141022040 symbol=SQ_WeaponEnt_void0_0x141022040 status=cleaned name=SQ_WeaponEnt_void0_0x141022040 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x141022040(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141025080 symbol=SQ_WeaponEnt_void0_0x141025080 status=cleaned name=SQ_WeaponEnt_void0_0x141025080 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x141025080(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141025140 symbol=SQ_WeaponEnt_void0_0x141025140 status=cleaned name=SQ_WeaponEnt_void0_0x141025140 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x141025140(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141025b90 symbol=SQ_WeaponEnt_void0_0x141025b90 status=cleaned name=SQ_WeaponEnt_void0_0x141025b90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x141025b90(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141027990 symbol=SQ_WeaponEnt_void0_0x141027990 status=cleaned name=SQ_WeaponEnt_void0_0x141027990 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x141027990(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141028fe0 symbol=SQ_WeaponEnt_void0_0x141028fe0 status=cleaned name=SQ_WeaponEnt_void0_0x141028fe0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x141028fe0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x14103d1d0 symbol=SQ_WeaponEnt_void0_0x14103d1d0 status=cleaned name=SQ_WeaponEnt_void0_0x14103d1d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x14103d1d0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x14103d3b0 symbol=SQ_WeaponEnt_void0_0x14103d3b0 status=cleaned name=SQ_WeaponEnt_void0_0x14103d3b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x14103d3b0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x14103d400 symbol=SQ_WeaponEnt_void0_0x14103d400 status=cleaned name=SQ_WeaponEnt_void0_0x14103d400 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_void0_0x14103d400(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQEnt_VoidCall_WSB2(ent);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a64530 symbol=SQ_WeaponEnt_boolr_0x140a64530 status=cleaned name=SQ_WeaponEnt_boolr_0x140a64530 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a64530(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a64590 symbol=SQ_WeaponEnt_boolr_0x140a64590 status=cleaned name=SQ_WeaponEnt_boolr_0x140a64590 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a64590(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a64b20 symbol=SQ_WeaponEnt_boolr_0x140a64b20 status=cleaned name=SQ_WeaponEnt_boolr_0x140a64b20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a64b20(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a64cb0 symbol=SQ_WeaponEnt_boolr_0x140a64cb0 status=cleaned name=SQ_WeaponEnt_boolr_0x140a64cb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a64cb0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a64d10 symbol=SQ_WeaponEnt_boolr_0x140a64d10 status=cleaned name=SQ_WeaponEnt_boolr_0x140a64d10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a64d10(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a64d70 symbol=SQ_WeaponEnt_boolr_0x140a64d70 status=cleaned name=SQ_WeaponEnt_boolr_0x140a64d70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a64d70(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a65020 symbol=SQ_WeaponEnt_boolr_0x140a65020 status=cleaned name=SQ_WeaponEnt_boolr_0x140a65020 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a65020(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a65420 symbol=SQ_WeaponEnt_boolr_0x140a65420 status=cleaned name=SQ_WeaponEnt_boolr_0x140a65420 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a65420(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a65480 symbol=SQ_WeaponEnt_boolr_0x140a65480 status=cleaned name=SQ_WeaponEnt_boolr_0x140a65480 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a65480(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a65dc0 symbol=SQ_WeaponEnt_boolr_0x140a65dc0 status=cleaned name=SQ_WeaponEnt_boolr_0x140a65dc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a65dc0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a65e20 symbol=SQ_WeaponEnt_boolr_0x140a65e20 status=cleaned name=SQ_WeaponEnt_boolr_0x140a65e20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a65e20(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a65e80 symbol=SQ_WeaponEnt_boolr_0x140a65e80 status=cleaned name=SQ_WeaponEnt_boolr_0x140a65e80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a65e80(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a65ee0 symbol=SQ_WeaponEnt_boolr_0x140a65ee0 status=cleaned name=SQ_WeaponEnt_boolr_0x140a65ee0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a65ee0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a65f40 symbol=SQ_WeaponEnt_boolr_0x140a65f40 status=cleaned name=SQ_WeaponEnt_boolr_0x140a65f40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a65f40(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a65fa0 symbol=SQ_WeaponEnt_boolr_0x140a65fa0 status=cleaned name=SQ_WeaponEnt_boolr_0x140a65fa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a65fa0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a66630 symbol=SQ_WeaponEnt_boolr_0x140a66630 status=cleaned name=SQ_WeaponEnt_boolr_0x140a66630 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a66630(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a66b90 symbol=SQ_WeaponEnt_boolr_0x140a66b90 status=cleaned name=SQ_WeaponEnt_boolr_0x140a66b90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a66b90(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a66bf0 symbol=SQ_WeaponEnt_boolr_0x140a66bf0 status=cleaned name=SQ_WeaponEnt_boolr_0x140a66bf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a66bf0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a66d00 symbol=SQ_WeaponEnt_boolr_0x140a66d00 status=cleaned name=SQ_WeaponEnt_boolr_0x140a66d00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a66d00(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a66d60 symbol=SQ_WeaponEnt_boolr_0x140a66d60 status=cleaned name=SQ_WeaponEnt_boolr_0x140a66d60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a66d60(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a66dc0 symbol=SQ_WeaponEnt_boolr_0x140a66dc0 status=cleaned name=SQ_WeaponEnt_boolr_0x140a66dc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a66dc0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a671d0 symbol=SQ_WeaponEnt_boolr_0x140a671d0 status=cleaned name=SQ_WeaponEnt_boolr_0x140a671d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a671d0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a67590 symbol=SQ_WeaponEnt_boolr_0x140a67590 status=cleaned name=SQ_WeaponEnt_boolr_0x140a67590 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a67590(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a676a0 symbol=SQ_WeaponEnt_boolr_0x140a676a0 status=cleaned name=SQ_WeaponEnt_boolr_0x140a676a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a676a0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a67f20 symbol=SQ_WeaponEnt_boolr_0x140a67f20 status=cleaned name=SQ_WeaponEnt_boolr_0x140a67f20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a67f20(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a68140 symbol=SQ_WeaponEnt_boolr_0x140a68140 status=cleaned name=SQ_WeaponEnt_boolr_0x140a68140 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x140a68140(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x141023660 symbol=SQ_WeaponEnt_boolr_0x141023660 status=cleaned name=SQ_WeaponEnt_boolr_0x141023660 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x141023660(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x1410279e0 symbol=SQ_WeaponEnt_boolr_0x1410279e0 status=cleaned name=SQ_WeaponEnt_boolr_0x1410279e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x1410279e0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x1410288a0 symbol=SQ_WeaponEnt_boolr_0x1410288a0 status=cleaned name=SQ_WeaponEnt_boolr_0x1410288a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x1410288a0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x1410376b0 symbol=SQ_WeaponEnt_boolr_0x1410376b0 status=cleaned name=SQ_WeaponEnt_boolr_0x1410376b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x1410376b0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x1410380e0 symbol=SQ_WeaponEnt_boolr_0x1410380e0 status=cleaned name=SQ_WeaponEnt_boolr_0x1410380e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_boolr_0x1410380e0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool res = SQEnt_BoolQuery_WSB2(ent);
    sq_pushbool_WSB2(vm, res);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a1ca00 symbol=SQ_WeaponEnt_int1_0x140a1ca00 status=cleaned name=SQ_WeaponEnt_int1_0x140a1ca00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a1ca00(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a1ccb0 symbol=SQ_WeaponEnt_int1_0x140a1ccb0 status=cleaned name=SQ_WeaponEnt_int1_0x140a1ccb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a1ccb0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a62470 symbol=SQ_WeaponEnt_int1_0x140a62470 status=cleaned name=SQ_WeaponEnt_int1_0x140a62470 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a62470(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a62550 symbol=SQ_WeaponEnt_int1_0x140a62550 status=cleaned name=SQ_WeaponEnt_int1_0x140a62550 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a62550(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a62960 symbol=SQ_WeaponEnt_int1_0x140a62960 status=cleaned name=SQ_WeaponEnt_int1_0x140a62960 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a62960(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a62b80 symbol=SQ_WeaponEnt_int1_0x140a62b80 status=cleaned name=SQ_WeaponEnt_int1_0x140a62b80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a62b80(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a62ca0 symbol=SQ_WeaponEnt_int1_0x140a62ca0 status=cleaned name=SQ_WeaponEnt_int1_0x140a62ca0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a62ca0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a63450 symbol=SQ_WeaponEnt_int1_0x140a63450 status=cleaned name=SQ_WeaponEnt_int1_0x140a63450 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a63450(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a64e80 symbol=SQ_WeaponEnt_int1_0x140a64e80 status=cleaned name=SQ_WeaponEnt_int1_0x140a64e80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a64e80(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a662a0 symbol=SQ_WeaponEnt_int1_0x140a662a0 status=cleaned name=SQ_WeaponEnt_int1_0x140a662a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a662a0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a66e80 symbol=SQ_WeaponEnt_int1_0x140a66e80 status=cleaned name=SQ_WeaponEnt_int1_0x140a66e80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a66e80(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a66fa0 symbol=SQ_WeaponEnt_int1_0x140a66fa0 status=cleaned name=SQ_WeaponEnt_int1_0x140a66fa0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a66fa0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a67110 symbol=SQ_WeaponEnt_int1_0x140a67110 status=cleaned name=SQ_WeaponEnt_int1_0x140a67110 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a67110(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a67700 symbol=SQ_WeaponEnt_int1_0x140a67700 status=cleaned name=SQ_WeaponEnt_int1_0x140a67700 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a67700(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a67770 symbol=SQ_WeaponEnt_int1_0x140a67770 status=cleaned name=SQ_WeaponEnt_int1_0x140a67770 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a67770(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a677e0 symbol=SQ_WeaponEnt_int1_0x140a677e0 status=cleaned name=SQ_WeaponEnt_int1_0x140a677e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a677e0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a67bd0 symbol=SQ_WeaponEnt_int1_0x140a67bd0 status=cleaned name=SQ_WeaponEnt_int1_0x140a67bd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a67bd0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a67cf0 symbol=SQ_WeaponEnt_int1_0x140a67cf0 status=cleaned name=SQ_WeaponEnt_int1_0x140a67cf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x140a67cf0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141021a40 symbol=SQ_WeaponEnt_int1_0x141021a40 status=cleaned name=SQ_WeaponEnt_int1_0x141021a40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x141021a40(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141024e50 symbol=SQ_WeaponEnt_int1_0x141024e50 status=cleaned name=SQ_WeaponEnt_int1_0x141024e50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x141024e50(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141027410 symbol=SQ_WeaponEnt_int1_0x141027410 status=cleaned name=SQ_WeaponEnt_int1_0x141027410 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x141027410(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141027570 symbol=SQ_WeaponEnt_int1_0x141027570 status=cleaned name=SQ_WeaponEnt_int1_0x141027570 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x141027570(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1410285a0 symbol=SQ_WeaponEnt_int1_0x1410285a0 status=cleaned name=SQ_WeaponEnt_int1_0x1410285a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_0x1410285a0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    s32 a1 = SQGetIntArg_WSB2(&vm->m_pStackBase[1]);
    SQEnt_IntCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c0e00 symbol=SQ_WeaponEnt_int2_0x1409c0e00 status=cleaned name=SQ_WeaponEnt_int2_0x1409c0e00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int2_0x1409c0e00(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    s32 a2 = SQGetIntArg_WSB2(&base[2]);
    s32 a1 = SQGetIntArg_WSB2(&base[1]);
    SQEnt_Int2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c1530 symbol=SQ_WeaponEnt_int2_0x1409c1530 status=cleaned name=SQ_WeaponEnt_int2_0x1409c1530 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int2_0x1409c1530(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    s32 a2 = SQGetIntArg_WSB2(&base[2]);
    s32 a1 = SQGetIntArg_WSB2(&base[1]);
    SQEnt_Int2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c1630 symbol=SQ_WeaponEnt_int2_0x1409c1630 status=cleaned name=SQ_WeaponEnt_int2_0x1409c1630 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int2_0x1409c1630(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    s32 a2 = SQGetIntArg_WSB2(&base[2]);
    s32 a1 = SQGetIntArg_WSB2(&base[1]);
    SQEnt_Int2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a67230 symbol=SQ_WeaponEnt_int2_0x140a67230 status=cleaned name=SQ_WeaponEnt_int2_0x140a67230 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int2_0x140a67230(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    s32 a2 = SQGetIntArg_WSB2(&base[2]);
    s32 a1 = SQGetIntArg_WSB2(&base[1]);
    SQEnt_Int2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141021dd0 symbol=SQ_WeaponEnt_int2_0x141021dd0 status=cleaned name=SQ_WeaponEnt_int2_0x141021dd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int2_0x141021dd0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    s32 a2 = SQGetIntArg_WSB2(&base[2]);
    s32 a1 = SQGetIntArg_WSB2(&base[1]);
    SQEnt_Int2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c03b0 symbol=SQ_WeaponEnt_bool1_0x1409c03b0 status=cleaned name=SQ_WeaponEnt_bool1_0x1409c03b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x1409c03b0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c1970 symbol=SQ_WeaponEnt_bool1_0x1409c1970 status=cleaned name=SQ_WeaponEnt_bool1_0x1409c1970 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x1409c1970(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c31a0 symbol=SQ_WeaponEnt_bool1_0x1409c31a0 status=cleaned name=SQ_WeaponEnt_bool1_0x1409c31a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x1409c31a0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c3f30 symbol=SQ_WeaponEnt_bool1_0x1409c3f30 status=cleaned name=SQ_WeaponEnt_bool1_0x1409c3f30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x1409c3f30(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c3ff0 symbol=SQ_WeaponEnt_bool1_0x1409c3ff0 status=cleaned name=SQ_WeaponEnt_bool1_0x1409c3ff0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x1409c3ff0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a1ce80 symbol=SQ_WeaponEnt_bool1_0x140a1ce80 status=cleaned name=SQ_WeaponEnt_bool1_0x140a1ce80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x140a1ce80(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a1d1b0 symbol=SQ_WeaponEnt_bool1_0x140a1d1b0 status=cleaned name=SQ_WeaponEnt_bool1_0x140a1d1b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x140a1d1b0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a1d210 symbol=SQ_WeaponEnt_bool1_0x140a1d210 status=cleaned name=SQ_WeaponEnt_bool1_0x140a1d210 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x140a1d210(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a681a0 symbol=SQ_WeaponEnt_bool1_0x140a681a0 status=cleaned name=SQ_WeaponEnt_bool1_0x140a681a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x140a681a0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141021cf0 symbol=SQ_WeaponEnt_bool1_0x141021cf0 status=cleaned name=SQ_WeaponEnt_bool1_0x141021cf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x141021cf0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141028bf0 symbol=SQ_WeaponEnt_bool1_0x141028bf0 status=cleaned name=SQ_WeaponEnt_bool1_0x141028bf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x141028bf0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141038140 symbol=SQ_WeaponEnt_bool1_0x141038140 status=cleaned name=SQ_WeaponEnt_bool1_0x141038140 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x141038140(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x14103d170 symbol=SQ_WeaponEnt_bool1_0x14103d170 status=cleaned name=SQ_WeaponEnt_bool1_0x14103d170 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_bool1_0x14103d170(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    bool a1 = (vm->m_pStackBase[1].m_nInt != 0);
    SQEnt_BoolCall_WSB2(ent, a1);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c3b30 symbol=SQ_WeaponEnt_str1_0x1409c3b30 status=cleaned name=SQ_WeaponEnt_str1_0x1409c3b30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x1409c3b30(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c44e0 symbol=SQ_WeaponEnt_str1_0x1409c44e0 status=cleaned name=SQ_WeaponEnt_str1_0x1409c44e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x1409c44e0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a64ef0 symbol=SQ_WeaponEnt_str1_0x140a64ef0 status=cleaned name=SQ_WeaponEnt_str1_0x140a64ef0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x140a64ef0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a64f50 symbol=SQ_WeaponEnt_str1_0x140a64f50 status=cleaned name=SQ_WeaponEnt_str1_0x140a64f50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x140a64f50(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a68010 symbol=SQ_WeaponEnt_str1_0x140a68010 status=cleaned name=SQ_WeaponEnt_str1_0x140a68010 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x140a68010(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a68070 symbol=SQ_WeaponEnt_str1_0x140a68070 status=cleaned name=SQ_WeaponEnt_str1_0x140a68070 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x140a68070(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a68580 symbol=SQ_WeaponEnt_str1_0x140a68580 status=cleaned name=SQ_WeaponEnt_str1_0x140a68580 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x140a68580(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140fe1740 symbol=SQ_WeaponEnt_str1_0x140fe1740 status=cleaned name=SQ_WeaponEnt_str1_0x140fe1740 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x140fe1740(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141021bb0 symbol=SQ_WeaponEnt_str1_0x141021bb0 status=cleaned name=SQ_WeaponEnt_str1_0x141021bb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x141021bb0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141021c90 symbol=SQ_WeaponEnt_str1_0x141021c90 status=cleaned name=SQ_WeaponEnt_str1_0x141021c90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x141021c90(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141024ec0 symbol=SQ_WeaponEnt_str1_0x141024ec0 status=cleaned name=SQ_WeaponEnt_str1_0x141024ec0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x141024ec0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141024f20 symbol=SQ_WeaponEnt_str1_0x141024f20 status=cleaned name=SQ_WeaponEnt_str1_0x141024f20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x141024f20(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x141029030 symbol=SQ_WeaponEnt_str1_0x141029030 status=cleaned name=SQ_WeaponEnt_str1_0x141029030 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_0x141029030(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    SQEnt_StrCall_WSB2(ent, s);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c0270 symbol=SQ_WeaponEnt_flt2_0x1409c0270 status=cleaned name=SQ_WeaponEnt_flt2_0x1409c0270 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt2_0x1409c0270(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c0fd0 symbol=SQ_WeaponEnt_flt2_0x1409c0fd0 status=cleaned name=SQ_WeaponEnt_flt2_0x1409c0fd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt2_0x1409c0fd0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c1dc0 symbol=SQ_WeaponEnt_flt2_0x1409c1dc0 status=cleaned name=SQ_WeaponEnt_flt2_0x1409c1dc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt2_0x1409c1dc0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a1c290 symbol=SQ_WeaponEnt_flt2_0x140a1c290 status=cleaned name=SQ_WeaponEnt_flt2_0x140a1c290 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt2_0x140a1c290(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140a67f80 symbol=SQ_WeaponEnt_flt2_0x140a67f80 status=cleaned name=SQ_WeaponEnt_flt2_0x140a67f80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt2_0x140a67f80(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140fe12e0 symbol=SQ_WeaponEnt_flt2_0x140fe12e0 status=cleaned name=SQ_WeaponEnt_flt2_0x140fe12e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt2_0x140fe12e0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x140fe1c70 symbol=SQ_WeaponEnt_flt2_0x140fe1c70 status=cleaned name=SQ_WeaponEnt_flt2_0x140fe1c70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt2_0x140fe1c70(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float2Call_WSB2(ent, a1, a2);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c0a90 symbol=SQ_WeaponEnt_flt4_0x1409c0a90 status=cleaned name=SQ_WeaponEnt_flt4_0x1409c0a90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt4_0x1409c0a90(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a4 = SQGetFloatArg_WSB2(&base[4]);
    f32 a3 = SQGetFloatArg_WSB2(&base[3]);
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float4Call_WSB2(ent, a1, a2, a3, a4);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c1ac0 symbol=SQ_WeaponEnt_flt4_0x1409c1ac0 status=cleaned name=SQ_WeaponEnt_flt4_0x1409c1ac0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt4_0x1409c1ac0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a4 = SQGetFloatArg_WSB2(&base[4]);
    f32 a3 = SQGetFloatArg_WSB2(&base[3]);
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float4Call_WSB2(ent, a1, a2, a3, a4);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c1b80 symbol=SQ_WeaponEnt_flt4_0x1409c1b80 status=cleaned name=SQ_WeaponEnt_flt4_0x1409c1b80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt4_0x1409c1b80(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a4 = SQGetFloatArg_WSB2(&base[4]);
    f32 a3 = SQGetFloatArg_WSB2(&base[3]);
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float4Call_WSB2(ent, a1, a2, a3, a4);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c1c40 symbol=SQ_WeaponEnt_flt4_0x1409c1c40 status=cleaned name=SQ_WeaponEnt_flt4_0x1409c1c40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt4_0x1409c1c40(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a4 = SQGetFloatArg_WSB2(&base[4]);
    f32 a3 = SQGetFloatArg_WSB2(&base[3]);
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float4Call_WSB2(ent, a1, a2, a3, a4);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c1d00 symbol=SQ_WeaponEnt_flt4_0x1409c1d00 status=cleaned name=SQ_WeaponEnt_flt4_0x1409c1d00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt4_0x1409c1d00(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    SQObject_WSB2* base = vm->m_pStackBase;
    f32 a4 = SQGetFloatArg_WSB2(&base[4]);
    f32 a3 = SQGetFloatArg_WSB2(&base[3]);
    f32 a2 = SQGetFloatArg_WSB2(&base[2]);
    f32 a1 = SQGetFloatArg_WSB2(&base[1]);
    SQEnt_Float4Call_WSB2(ent, a1, a2, a3, a4);
    return SQCheckError_WSB2(vm, 0);
}

// @decomp va=0x1409c2eb0 symbol=SQ_WeaponEnt_strr_0x1409c2eb0 status=cleaned name=SQ_WeaponEnt_strr_0x1409c2eb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_strr_0x1409c2eb0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = SQEnt_StrQuery_WSB2(ent);
    sq_pushstring_WSB2(vm, s, -1);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x1409c2f40 symbol=SQ_WeaponEnt_strr_0x1409c2f40 status=cleaned name=SQ_WeaponEnt_strr_0x1409c2f40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_strr_0x1409c2f40(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = SQEnt_StrQuery_WSB2(ent);
    sq_pushstring_WSB2(vm, s, -1);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a1d270 symbol=SQ_WeaponEnt_strr_0x140a1d270 status=cleaned name=SQ_WeaponEnt_strr_0x140a1d270 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_strr_0x140a1d270(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = SQEnt_StrQuery_WSB2(ent);
    sq_pushstring_WSB2(vm, s, -1);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a625c0 symbol=SQ_WeaponEnt_strr_0x140a625c0 status=cleaned name=SQ_WeaponEnt_strr_0x140a625c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_strr_0x140a625c0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = SQEnt_StrQuery_WSB2(ent);
    sq_pushstring_WSB2(vm, s, -1);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a63d80 symbol=SQ_WeaponEnt_strr_0x140a63d80 status=cleaned name=SQ_WeaponEnt_strr_0x140a63d80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_strr_0x140a63d80(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = SQEnt_StrQuery_WSB2(ent);
    sq_pushstring_WSB2(vm, s, -1);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a63e10 symbol=SQ_WeaponEnt_strr_0x140a63e10 status=cleaned name=SQ_WeaponEnt_strr_0x140a63e10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_strr_0x140a63e10(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = SQEnt_StrQuery_WSB2(ent);
    sq_pushstring_WSB2(vm, s, -1);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a63ea0 symbol=SQ_WeaponEnt_strr_0x140a63ea0 status=cleaned name=SQ_WeaponEnt_strr_0x140a63ea0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_strr_0x140a63ea0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = SQEnt_StrQuery_WSB2(ent);
    sq_pushstring_WSB2(vm, s, -1);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a645f0 symbol=SQ_WeaponEnt_strr_0x140a645f0 status=cleaned name=SQ_WeaponEnt_strr_0x140a645f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_strr_0x140a645f0(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = SQEnt_StrQuery_WSB2(ent);
    sq_pushstring_WSB2(vm, s, -1);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a65230 symbol=SQ_WeaponEnt_strr_0x140a65230 status=cleaned name=SQ_WeaponEnt_strr_0x140a65230 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_strr_0x140a65230(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = SQEnt_StrQuery_WSB2(ent);
    sq_pushstring_WSB2(vm, s, -1);
    return SQCheckError_WSB2(vm, 1);
}

// @decomp va=0x140a67900 symbol=SQ_WeaponEnt_strr_0x140a67900 status=cleaned name=SQ_WeaponEnt_strr_0x140a67900 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_strr_0x140a67900(SQVM_WSB2* vm)
{
    void* ent;
    if (!sq_getentity_WSB2(vm, &ent))
        return -1;
    const char* s = SQEnt_StrQuery_WSB2(ent);
    sq_pushstring_WSB2(vm, s, -1);
    return SQCheckError_WSB2(vm, 1);
}
