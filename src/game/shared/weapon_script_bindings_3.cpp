// Shared weapon and combat Squirrel multi-argument, string, asset, vector, and field script bindings.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct SQObject_WSB3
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

struct SQSharedState_WSB3
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_WSB3
{
    u8 pad_00[0x58];
    SQObject_WSB3* m_pStackBase; // +0x58
    SQSharedState_WSB3* m_pShared; // +0x60
};

struct CAssetStr_WSB3
{
    const char* m_pszName;      // +0x00
};

extern "C" u8 sq_getentity_WSB3(SQVM_WSB3* vm, void** outEnt);
extern "C" void SQScript_ReportError_WSB3(void* handler, SQVM_WSB3* vm);
extern "C" void sq_pushbool_WSB3(SQVM_WSB3* vm, bool val);
extern "C" void sq_pushstring_WSB3(SQVM_WSB3* vm, const char* str, s32 len);
extern "C" void sq_pushasset_WSB3(SQVM_WSB3* vm, const char* str, s32 len);
extern "C" void sq_pushentity_WSB3(SQVM_WSB3* vm, void* ent);

extern "C" void SQEnt_Float1Call_WSB3(void* ent, f32 a1);
extern "C" void SQEnt_Float3Call_WSB3(void* ent, f32 a1, f32 a2, f32 a3);
extern "C" void SQEnt_Vec1Call_WSB3(void* ent, const Vector* v1);
extern "C" void SQEnt_Vec2Call_WSB3(void* ent, const Vector* v1, const Vector* v2);
extern "C" void SQEnt_Vec2Int1Bool2Call_WSB3(void* ent, const Vector* v1, const Vector* v2, s32 a3, bool a4, bool a5);
extern "C" void SQEnt_Str2Call_WSB3(void* ent, const char* a1, const char* a2);
extern "C" bool SQEnt_Str1BoolQuery_WSB3(void* ent, const char* a1);
extern "C" void* SQEnt_Str1PtrQuery_WSB3(void* ent, const char* a1);
extern "C" bool SQEnt_Str1Int1BoolQuery_WSB3(void* ent, const char* a1, s32 a2);
extern "C" void SQEnt_Str1Float1Call_WSB3(void* ent, const char* a1, f32 a2);
extern "C" void SQEnt_Str1Int1Call_WSB3(void* ent, const char* a1, s32 a2);
extern "C" void SQEnt_Int1Float1Call_WSB3(void* ent, s32 a1, f32 a2);
extern "C" void SQEnt_Int1Float2Call_WSB3(void* ent, s32 a1, f32 a2, f32 a3);
extern "C" CAssetStr_WSB3* SQEnt_Str1AssetQuery_WSB3(void* ent, CAssetStr_WSB3* out, const char* a1);
extern "C" CAssetStr_WSB3* SQEnt_AssetStrQuery_WSB3(void* ent, CAssetStr_WSB3* out);
extern "C" void SQEnt_OptObjCall_WSB3(void* ent, SQObject_WSB3* optObj);

static FORCEINLINE s32 SQCheckError_WSB3(SQVM_WSB3* vm, s32 retCount)
{
    SQSharedState_WSB3* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQScript_ReportError_WSB3(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQGetIntArg_WSB3(SQObject_WSB3* arg)
{
    return (*(u32*)arg == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQGetFloatArg_WSB3(SQObject_WSB3* arg)
{
    return (*(u32*)arg == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}

// @decomp va=0x140a685e0 symbol=SQ_WeaponEnt_asset_strr_0x140a685e0 status=cleaned name=SQ_WeaponEnt_asset_strr_0x140a685e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_asset_strr_0x140a685e0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    CAssetStr_WSB3 tmp;
    CAssetStr_WSB3* res = SQEnt_AssetStrQuery_WSB3(ent, &tmp);
    sq_pushstring_WSB3(vm, res->m_pszName, -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x140a68670 symbol=SQ_WeaponEnt_asset_strr_0x140a68670 status=cleaned name=SQ_WeaponEnt_asset_strr_0x140a68670 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_asset_strr_0x140a68670(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    CAssetStr_WSB3 tmp;
    CAssetStr_WSB3* res = SQEnt_AssetStrQuery_WSB3(ent, &tmp);
    sq_pushstring_WSB3(vm, res->m_pszName, -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x141023820 symbol=SQ_WeaponEnt_field_strr_0x141023820 status=cleaned name=SQ_WeaponEnt_field_strr_0x141023820 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_strr_0x141023820(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    sq_pushstring_WSB3(vm, *(const char**)((u8*)ent + 0x1fc0), -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x1410238b0 symbol=SQ_WeaponEnt_field_strr_0x1410238b0 status=cleaned name=SQ_WeaponEnt_field_strr_0x1410238b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_strr_0x1410238b0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    sq_pushstring_WSB3(vm, *(const char**)((u8*)ent + 0x1fb8), -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x141023940 symbol=SQ_WeaponEnt_field_strr_0x141023940 status=cleaned name=SQ_WeaponEnt_field_strr_0x141023940 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_strr_0x141023940(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    sq_pushstring_WSB3(vm, *(const char**)((u8*)ent + 0x1a60), -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x141028240 symbol=SQ_WeaponEnt_field_strr_0x141028240 status=cleaned name=SQ_WeaponEnt_field_strr_0x141028240 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_strr_0x141028240(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    sq_pushstring_WSB3(vm, *(const char**)((u8*)ent + 0x1af8), -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x141029090 symbol=SQ_WeaponEnt_field_strr_0x141029090 status=cleaned name=SQ_WeaponEnt_field_strr_0x141029090 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_strr_0x141029090(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    sq_pushstring_WSB3(vm, *(const char**)((u8*)ent + 0x17f0), -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x141029120 symbol=SQ_WeaponEnt_field_strr_0x141029120 status=cleaned name=SQ_WeaponEnt_field_strr_0x141029120 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_field_strr_0x141029120(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    sq_pushstring_WSB3(vm, *(const char**)((u8*)ent + 0x17e0), -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x141022720 symbol=SQ_WeaponEnt_flt1_0x141022720 status=cleaned name=SQ_WeaponEnt_flt1_0x141022720 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x141022720(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    f32 a1 = SQGetFloatArg_WSB3(&vm->m_pStackBase[1]);
    SQEnt_Float1Call_WSB3(ent, a1);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x141024470 symbol=SQ_WeaponEnt_flt1_0x141024470 status=cleaned name=SQ_WeaponEnt_flt1_0x141024470 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x141024470(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    f32 a1 = SQGetFloatArg_WSB3(&vm->m_pStackBase[1]);
    SQEnt_Float1Call_WSB3(ent, a1);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x141026cb0 symbol=SQ_WeaponEnt_flt1_0x141026cb0 status=cleaned name=SQ_WeaponEnt_flt1_0x141026cb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x141026cb0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    f32 a1 = SQGetFloatArg_WSB3(&vm->m_pStackBase[1]);
    SQEnt_Float1Call_WSB3(ent, a1);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x141026d20 symbol=SQ_WeaponEnt_flt1_0x141026d20 status=cleaned name=SQ_WeaponEnt_flt1_0x141026d20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt1_0x141026d20(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    f32 a1 = SQGetFloatArg_WSB3(&vm->m_pStackBase[1]);
    SQEnt_Float1Call_WSB3(ent, a1);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c0f30 symbol=SQ_WeaponEnt_flt3_0x1409c0f30 status=cleaned name=SQ_WeaponEnt_flt3_0x1409c0f30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt3_0x1409c0f30(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a3 = SQGetFloatArg_WSB3(&base[3]);
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    f32 a1 = SQGetFloatArg_WSB3(&base[1]);
    SQEnt_Float3Call_WSB3(ent, a1, a2, a3);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c1a20 symbol=SQ_WeaponEnt_flt3_0x1409c1a20 status=cleaned name=SQ_WeaponEnt_flt3_0x1409c1a20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt3_0x1409c1a20(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a3 = SQGetFloatArg_WSB3(&base[3]);
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    f32 a1 = SQGetFloatArg_WSB3(&base[1]);
    SQEnt_Float3Call_WSB3(ent, a1, a2, a3);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c4440 symbol=SQ_WeaponEnt_flt3_0x1409c4440 status=cleaned name=SQ_WeaponEnt_flt3_0x1409c4440 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_flt3_0x1409c4440(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a3 = SQGetFloatArg_WSB3(&base[3]);
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    f32 a1 = SQGetFloatArg_WSB3(&base[1]);
    SQEnt_Float3Call_WSB3(ent, a1, a2, a3);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c3eb0 symbol=SQ_WeaponEnt_int1_flt1_0x1409c3eb0 status=cleaned name=SQ_WeaponEnt_int1_flt1_0x1409c3eb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_flt1_0x1409c3eb0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    s32 a1 = SQGetIntArg_WSB3(&base[1]);
    SQEnt_Int1Float1Call_WSB3(ent, a1, a2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c41d0 symbol=SQ_WeaponEnt_int1_flt1_0x1409c41d0 status=cleaned name=SQ_WeaponEnt_int1_flt1_0x1409c41d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_flt1_0x1409c41d0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    s32 a1 = SQGetIntArg_WSB3(&base[1]);
    SQEnt_Int1Float1Call_WSB3(ent, a1, a2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c42c0 symbol=SQ_WeaponEnt_int1_flt1_0x1409c42c0 status=cleaned name=SQ_WeaponEnt_int1_flt1_0x1409c42c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_flt1_0x1409c42c0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    s32 a1 = SQGetIntArg_WSB3(&base[1]);
    SQEnt_Int1Float1Call_WSB3(ent, a1, a2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x141021d50 symbol=SQ_WeaponEnt_int1_flt1_0x141021d50 status=cleaned name=SQ_WeaponEnt_int1_flt1_0x141021d50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_flt1_0x141021d50(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    s32 a1 = SQGetIntArg_WSB3(&base[1]);
    SQEnt_Int1Float1Call_WSB3(ent, a1, a2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c40c0 symbol=SQ_WeaponEnt_int1_flt2_0x1409c40c0 status=cleaned name=SQ_WeaponEnt_int1_flt2_0x1409c40c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_flt2_0x1409c40c0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a3 = SQGetFloatArg_WSB3(&base[3]);
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    s32 a1 = SQGetIntArg_WSB3(&base[1]);
    SQEnt_Int1Float2Call_WSB3(ent, a1, a2, a3);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c4660 symbol=SQ_WeaponEnt_int1_flt2_0x1409c4660 status=cleaned name=SQ_WeaponEnt_int1_flt2_0x1409c4660 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_int1_flt2_0x1409c4660(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a3 = SQGetFloatArg_WSB3(&base[3]);
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    s32 a1 = SQGetIntArg_WSB3(&base[1]);
    SQEnt_Int1Float2Call_WSB3(ent, a1, a2, a3);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c16b0 symbol=SQ_WeaponEnt_optvar_0x1409c16b0 status=cleaned name=SQ_WeaponEnt_optvar_0x1409c16b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_optvar_0x1409c16b0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3 copy = vm->m_pStackBase[1];
    SQObject_WSB3* ptr = (*(u32*)&copy == 0x1000001u) ? NULL : &copy;
    SQEnt_OptObjCall_WSB3(ent, ptr);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c1730 symbol=SQ_WeaponEnt_optvar_0x1409c1730 status=cleaned name=SQ_WeaponEnt_optvar_0x1409c1730 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_optvar_0x1409c1730(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3 copy = vm->m_pStackBase[1];
    SQObject_WSB3* ptr = (*(u32*)&copy == 0x1000001u) ? NULL : &copy;
    SQEnt_OptObjCall_WSB3(ent, ptr);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c17b0 symbol=SQ_WeaponEnt_optvar_0x1409c17b0 status=cleaned name=SQ_WeaponEnt_optvar_0x1409c17b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_optvar_0x1409c17b0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3 copy = vm->m_pStackBase[1];
    SQObject_WSB3* ptr = (*(u32*)&copy == 0x1000001u) ? NULL : &copy;
    SQEnt_OptObjCall_WSB3(ent, ptr);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c1830 symbol=SQ_WeaponEnt_optvar_0x1409c1830 status=cleaned name=SQ_WeaponEnt_optvar_0x1409c1830 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_optvar_0x1409c1830(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3 copy = vm->m_pStackBase[1];
    SQObject_WSB3* ptr = (*(u32*)&copy == 0x1000001u) ? NULL : &copy;
    SQEnt_OptObjCall_WSB3(ent, ptr);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140fe2360 symbol=SQ_WeaponEnt_set_field_flt_0x140fe2360 status=cleaned name=SQ_WeaponEnt_set_field_flt_0x140fe2360 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_set_field_flt_0x140fe2360(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    f32 val = SQGetFloatArg_WSB3(&vm->m_pStackBase[1]);
    *(f32*)((u8*)ent + 0x2474) = val;
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140fe2510 symbol=SQ_WeaponEnt_set_field_flt_0x140fe2510 status=cleaned name=SQ_WeaponEnt_set_field_flt_0x140fe2510 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_set_field_flt_0x140fe2510(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    f32 val = SQGetFloatArg_WSB3(&vm->m_pStackBase[1]);
    *(f32*)((u8*)ent + 0x2470) = val;
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140a1d040 symbol=SQ_WeaponEnt_str1_asset_0x140a1d040 status=cleaned name=SQ_WeaponEnt_str1_asset_0x140a1d040 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_asset_0x140a1d040(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    CAssetStr_WSB3 tmp;
    CAssetStr_WSB3* res = SQEnt_Str1AssetQuery_WSB3(ent, &tmp, s1);
    sq_pushasset_WSB3(vm, res->m_pszName, -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x140a66130 symbol=SQ_WeaponEnt_str1_asset_0x140a66130 status=cleaned name=SQ_WeaponEnt_str1_asset_0x140a66130 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_asset_0x140a66130(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    CAssetStr_WSB3 tmp;
    CAssetStr_WSB3* res = SQEnt_Str1AssetQuery_WSB3(ent, &tmp, s1);
    sq_pushasset_WSB3(vm, res->m_pszName, -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x140fe2e00 symbol=SQ_WeaponEnt_str1_asset_0x140fe2e00 status=cleaned name=SQ_WeaponEnt_str1_asset_0x140fe2e00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_asset_0x140fe2e00(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    CAssetStr_WSB3 tmp;
    CAssetStr_WSB3* res = SQEnt_Str1AssetQuery_WSB3(ent, &tmp, s1);
    sq_pushasset_WSB3(vm, res->m_pszName, -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x141026310 symbol=SQ_WeaponEnt_str1_asset_0x141026310 status=cleaned name=SQ_WeaponEnt_str1_asset_0x141026310 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_asset_0x141026310(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    CAssetStr_WSB3 tmp;
    CAssetStr_WSB3* res = SQEnt_Str1AssetQuery_WSB3(ent, &tmp, s1);
    sq_pushasset_WSB3(vm, res->m_pszName, -1);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x140a64fb0 symbol=SQ_WeaponEnt_str1_boolr_0x140a64fb0 status=cleaned name=SQ_WeaponEnt_str1_boolr_0x140a64fb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_boolr_0x140a64fb0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    bool res = SQEnt_Str1BoolQuery_WSB3(ent, s1);
    sq_pushbool_WSB3(vm, res);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x140fe2160 symbol=SQ_WeaponEnt_str1_boolr_0x140fe2160 status=cleaned name=SQ_WeaponEnt_str1_boolr_0x140fe2160 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_boolr_0x140fe2160(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    bool res = SQEnt_Str1BoolQuery_WSB3(ent, s1);
    sq_pushbool_WSB3(vm, res);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x140fe22f0 symbol=SQ_WeaponEnt_str1_boolr_0x140fe22f0 status=cleaned name=SQ_WeaponEnt_str1_boolr_0x140fe22f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_boolr_0x140fe22f0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    bool res = SQEnt_Str1BoolQuery_WSB3(ent, s1);
    sq_pushbool_WSB3(vm, res);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x141024f80 symbol=SQ_WeaponEnt_str1_boolr_0x141024f80 status=cleaned name=SQ_WeaponEnt_str1_boolr_0x141024f80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_boolr_0x141024f80(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    bool res = SQEnt_Str1BoolQuery_WSB3(ent, s1);
    sq_pushbool_WSB3(vm, res);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x141036c80 symbol=SQ_WeaponEnt_str1_boolr_0x141036c80 status=cleaned name=SQ_WeaponEnt_str1_boolr_0x141036c80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_boolr_0x141036c80(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    bool res = SQEnt_Str1BoolQuery_WSB3(ent, s1);
    sq_pushbool_WSB3(vm, res);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x1409c15b0 symbol=SQ_WeaponEnt_str1_flt1_0x1409c15b0 status=cleaned name=SQ_WeaponEnt_str1_flt1_0x1409c15b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_flt1_0x1409c15b0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str1Float1Call_WSB3(ent, s1, a2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x141036d70 symbol=SQ_WeaponEnt_str1_flt1_0x141036d70 status=cleaned name=SQ_WeaponEnt_str1_flt1_0x141036d70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_flt1_0x141036d70(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str1Float1Call_WSB3(ent, s1, a2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x141036e80 symbol=SQ_WeaponEnt_str1_flt1_0x141036e80 status=cleaned name=SQ_WeaponEnt_str1_flt1_0x141036e80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_flt1_0x141036e80(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    f32 a2 = SQGetFloatArg_WSB3(&base[2]);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str1Float1Call_WSB3(ent, s1, a2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140a67dd0 symbol=SQ_WeaponEnt_str1_int1_0x140a67dd0 status=cleaned name=SQ_WeaponEnt_str1_int1_0x140a67dd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_int1_0x140a67dd0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    s32 a2 = SQGetIntArg_WSB3(&base[2]);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str1Int1Call_WSB3(ent, s1, a2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x141021c10 symbol=SQ_WeaponEnt_str1_int1_0x141021c10 status=cleaned name=SQ_WeaponEnt_str1_int1_0x141021c10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_int1_0x141021c10(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    s32 a2 = SQGetIntArg_WSB3(&base[2]);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str1Int1Call_WSB3(ent, s1, a2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x141036f00 symbol=SQ_WeaponEnt_str1_int1_0x141036f00 status=cleaned name=SQ_WeaponEnt_str1_int1_0x141036f00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_int1_0x141036f00(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    s32 a2 = SQGetIntArg_WSB3(&base[2]);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str1Int1Call_WSB3(ent, s1, a2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140a64bd0 symbol=SQ_WeaponEnt_str1_int1_boolr_0x140a64bd0 status=cleaned name=SQ_WeaponEnt_str1_int1_boolr_0x140a64bd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_int1_boolr_0x140a64bd0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    s32 a2 = SQGetIntArg_WSB3(&base[2]);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    bool res = SQEnt_Str1Int1BoolQuery_WSB3(ent, s1, a2);
    sq_pushbool_WSB3(vm, res);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x141024b70 symbol=SQ_WeaponEnt_str1_int1_boolr_0x141024b70 status=cleaned name=SQ_WeaponEnt_str1_int1_boolr_0x141024b70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_int1_boolr_0x141024b70(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    s32 a2 = SQGetIntArg_WSB3(&base[2]);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    bool res = SQEnt_Str1Int1BoolQuery_WSB3(ent, s1, a2);
    sq_pushbool_WSB3(vm, res);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x1409c3b90 symbol=SQ_WeaponEnt_str1_ptrr_0x1409c3b90 status=cleaned name=SQ_WeaponEnt_str1_ptrr_0x1409c3b90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_ptrr_0x1409c3b90(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    void* res = SQEnt_Str1PtrQuery_WSB3(ent, s1);
    sq_pushentity_WSB3(vm, res);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x1409c3c00 symbol=SQ_WeaponEnt_str1_ptrr_0x1409c3c00 status=cleaned name=SQ_WeaponEnt_str1_ptrr_0x1409c3c00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_ptrr_0x1409c3c00(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    void* res = SQEnt_Str1PtrQuery_WSB3(ent, s1);
    sq_pushentity_WSB3(vm, res);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x1410369d0 symbol=SQ_WeaponEnt_str1_ptrr_0x1410369d0 status=cleaned name=SQ_WeaponEnt_str1_ptrr_0x1410369d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str1_ptrr_0x1410369d0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const char* s1 = (const char*)(vm->m_pStackBase[1].m_pStringObj + 0x40);
    void* res = SQEnt_Str1PtrQuery_WSB3(ent, s1);
    sq_pushentity_WSB3(vm, res);
    return SQCheckError_WSB3(vm, 1);
}

// @decomp va=0x140a624e0 symbol=SQ_WeaponEnt_str2_0x140a624e0 status=cleaned name=SQ_WeaponEnt_str2_0x140a624e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str2_0x140a624e0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    const char* s2 = (const char*)(base[2].m_pStringObj + 0x40);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str2Call_WSB3(ent, s1, s2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140a64950 symbol=SQ_WeaponEnt_str2_0x140a64950 status=cleaned name=SQ_WeaponEnt_str2_0x140a64950 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str2_0x140a64950(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    const char* s2 = (const char*)(base[2].m_pStringObj + 0x40);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str2Call_WSB3(ent, s1, s2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140a67d60 symbol=SQ_WeaponEnt_str2_0x140a67d60 status=cleaned name=SQ_WeaponEnt_str2_0x140a67d60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str2_0x140a67d60(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    const char* s2 = (const char*)(base[2].m_pStringObj + 0x40);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str2Call_WSB3(ent, s1, s2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140a680d0 symbol=SQ_WeaponEnt_str2_0x140a680d0 status=cleaned name=SQ_WeaponEnt_str2_0x140a680d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str2_0x140a680d0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    const char* s2 = (const char*)(base[2].m_pStringObj + 0x40);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str2Call_WSB3(ent, s1, s2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1410219d0 symbol=SQ_WeaponEnt_str2_0x1410219d0 status=cleaned name=SQ_WeaponEnt_str2_0x1410219d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str2_0x1410219d0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    const char* s2 = (const char*)(base[2].m_pStringObj + 0x40);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str2Call_WSB3(ent, s1, s2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x141028780 symbol=SQ_WeaponEnt_str2_0x141028780 status=cleaned name=SQ_WeaponEnt_str2_0x141028780 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_str2_0x141028780(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    const char* s2 = (const char*)(base[2].m_pStringObj + 0x40);
    const char* s1 = (const char*)(base[1].m_pStringObj + 0x40);
    SQEnt_Str2Call_WSB3(ent, s1, s2);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x1409c0350 symbol=SQ_WeaponEnt_vec1_0x1409c0350 status=cleaned name=SQ_WeaponEnt_vec1_0x1409c0350 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vec1_0x1409c0350(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const Vector* vec = (const Vector*)((u8*)vm->m_pStackBase + 0x14);
    SQEnt_Vec1Call_WSB3(ent, vec);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140a1bff0 symbol=SQ_WeaponEnt_vec1_0x140a1bff0 status=cleaned name=SQ_WeaponEnt_vec1_0x140a1bff0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vec1_0x140a1bff0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const Vector* vec = (const Vector*)((u8*)vm->m_pStackBase + 0x14);
    SQEnt_Vec1Call_WSB3(ent, vec);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140fe0f30 symbol=SQ_WeaponEnt_vec1_0x140fe0f30 status=cleaned name=SQ_WeaponEnt_vec1_0x140fe0f30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vec1_0x140fe0f30(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const Vector* vec = (const Vector*)((u8*)vm->m_pStackBase + 0x14);
    SQEnt_Vec1Call_WSB3(ent, vec);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x14103d110 symbol=SQ_WeaponEnt_vec1_0x14103d110 status=cleaned name=SQ_WeaponEnt_vec1_0x14103d110 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vec1_0x14103d110(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    const Vector* vec = (const Vector*)((u8*)vm->m_pStackBase + 0x14);
    SQEnt_Vec1Call_WSB3(ent, vec);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140a1be90 symbol=SQ_WeaponEnt_vec2_0x140a1be90 status=cleaned name=SQ_WeaponEnt_vec2_0x140a1be90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vec2_0x140a1be90(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    u8* base = (u8*)vm->m_pStackBase;
    SQEnt_Vec2Call_WSB3(ent, (const Vector*)(base + 0x14), (const Vector*)(base + 0x24));
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140fe0d80 symbol=SQ_WeaponEnt_vec2_0x140fe0d80 status=cleaned name=SQ_WeaponEnt_vec2_0x140fe0d80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vec2_0x140fe0d80(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    u8* base = (u8*)vm->m_pStackBase;
    SQEnt_Vec2Call_WSB3(ent, (const Vector*)(base + 0x14), (const Vector*)(base + 0x24));
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140fe2090 symbol=SQ_WeaponEnt_vec2_0x140fe2090 status=cleaned name=SQ_WeaponEnt_vec2_0x140fe2090 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vec2_0x140fe2090(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    u8* base = (u8*)vm->m_pStackBase;
    SQEnt_Vec2Call_WSB3(ent, (const Vector*)(base + 0x14), (const Vector*)(base + 0x24));
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140a1bac0 symbol=SQ_WeaponEnt_vec2_int1_bool2_0x140a1bac0 status=cleaned name=SQ_WeaponEnt_vec2_int1_bool2_0x140a1bac0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vec2_int1_bool2_0x140a1bac0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    s32 a3 = SQGetIntArg_WSB3(&base[3]);
    bool a5 = (base[5].m_nInt != 0);
    bool a4 = (base[4].m_nInt != 0);
    SQEnt_Vec2Int1Bool2Call_WSB3(
        ent,
        (const Vector*)((u8*)base + 0x14),
        (const Vector*)((u8*)base + 0x24),
        a3,
        a4,
        a5);
    return SQCheckError_WSB3(vm, 0);
}

// @decomp va=0x140fe08b0 symbol=SQ_WeaponEnt_vec2_int1_bool2_0x140fe08b0 status=cleaned name=SQ_WeaponEnt_vec2_int1_bool2_0x140fe08b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WeaponEnt_vec2_int1_bool2_0x140fe08b0(SQVM_WSB3* vm)
{
    void* ent;
    if (!sq_getentity_WSB3(vm, &ent))
        return -1;
    SQObject_WSB3* base = vm->m_pStackBase;
    s32 a3 = SQGetIntArg_WSB3(&base[3]);
    bool a5 = (base[5].m_nInt != 0);
    bool a4 = (base[4].m_nInt != 0);
    SQEnt_Vec2Int1Bool2Call_WSB3(
        ent,
        (const Vector*)((u8*)base + 0x14),
        (const Vector*)((u8*)base + 0x24),
        a3,
        a4,
        a5);
    return SQCheckError_WSB3(vm, 0);
}
