// Server-side Squirrel entity and world native query wrappers.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct SQString_SEQ
{
    u8 pad_00[0x40];
    char m_szVal[1];            // +0x40
};

struct SQObject_SEQ
{
    union
    {
        struct
        {
            u32 m_nType;        // +0x00
            u32 pad_04;
            union
            {
                s32 m_nInt;
                f32 m_flFloat;
                void* m_pPtr;
                SQString_SEQ* m_pStr;
            };                  // +0x08
        };
        struct
        {
            u32 m_nVecType;     // +0x00
            Vector m_vecVal;    // +0x04..+0x0f
        };
    };
};

struct SQSharedState_SEQ
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SEQ
{
    u8 pad_00[0x58];
    SQObject_SEQ* m_pStackBase;  // +0x58
    SQSharedState_SEQ* m_pShared; // +0x60
};

struct CPlayerData_SEQ
{
    u8 pad_00[0x5f08];
    void* m_pStore;             // +0x5f08
    void** m_pTable;            // +0x5f10
};

extern "C" u8 sq_getentity_1410586E0(SQVM_SEQ* vm, void** outEnt);
extern "C" void SQScript_ReportError_141055B50(void* handler, SQVM_SEQ* vm);
extern "C" void sq_pushbool_141061CD0(SQVM_SEQ* vm, bool val);
extern "C" void sq_pushentity_140B38440(SQVM_SEQ* vm, void* ent);
extern "C" void sq_pushentity_141061D30(SQVM_SEQ* vm, void* ent);
extern "C" void sq_pushstring_141061A50(SQVM_SEQ* vm, const char* s, s32 len);
extern "C" void sq_pushasset_141061A50(SQVM_SEQ* vm, const char* s, s32 len);
extern "C" void sq_pushasset_141061B50(SQVM_SEQ* vm, const char* s, s32 len);

extern "C" bool SQEnt_BoolQuery_14049CA1C(void* ent);
extern "C" bool SQEnt_BoolQuery_140B5ED60(void* ent);
extern "C" bool SQEnt_BoolQuery_140BDE620(void* ent);
extern "C" bool SQEnt_BoolQuery_140BF45D0(void* ent);
extern "C" bool SQEnt_BoolQuery_140BF4690(void* ent);
extern "C" bool SQEnt_BoolQuery_140BF54D0(void* ent);
extern "C" bool SQEnt_BoolQuery_140BF7F90(void* ent);
extern "C" bool SQEnt_BoolQuery_140BF8030(void* ent);
extern "C" bool SQEnt_BoolQuery_140BFEA40(void* ent);
extern "C" bool SQEnt_BoolQuery_140C0FB30(void* ent);
extern "C" bool SQEnt_BoolQuery_140D2A0E4(void* ent);
extern "C" bool SQEnt_BoolQuery_140D2A15C(void* ent);
extern "C" bool SQEnt_BoolQuery_140D2A1B0(void* ent);
extern "C" bool SQEnt_BoolQuery_140D6F8D0(void* ent);
extern "C" bool SQEnt_BoolQuery_140DD75C0(void* ent);
extern "C" bool SQEnt_BoolQuery_140DD7640(void* ent);
extern "C" bool SQEnt_BoolQuery_140E18C00(void* ent);
extern "C" void* SQEnt_PtrQuery_140B548E0(void* ent);
extern "C" void* SQEnt_PtrQuery_140BE8300(void* ent);
extern "C" void* SQEnt_PtrQuery_140BE83A0(void* ent);
extern "C" void* SQEnt_PtrQuery_140BF3200(void* ent);
extern "C" void* SQEnt_PtrQuery_140BF3B40(void* ent);
extern "C" void* SQEnt_PtrQuery_140E0C810(void* ent);
extern "C" void* SQEnt_PtrQuery_141020BF0(void* ent);
extern "C" const char* SQEnt_StrQuery_1404FE4AC(void* ent);
extern "C" const char* SQEnt_StrQuery_140B4CDA0(void* ent);
extern "C" const char* SQEnt_StrQuery_140B5C340(void* ent);
extern "C" const char* SQEnt_StrQuery_140B5E570(void* ent);
extern "C" const char* SQEnt_StrQuery_140C96220(void* ent);
extern "C" const char* SQEnt_StrQuery_140D8A6F0(void* ent);
extern "C" const char** SQEnt_AssetQuery_140D2A24C(void* ent, const char** out);
extern "C" const char** SQEnt_AssetQuery_140E0D3A0(void* ent, const char** out);
extern "C" void* SQEnt_IntPtrQuery_140B485D0(void* ent, s32 a);
extern "C" void* SQEnt_IntPtrQuery_140B52EC0(void* ent, s32 a);
extern "C" void* SQEnt_IntPtrQuery_140B53070(void* ent, s32 a);
extern "C" void* SQEnt_IntPtrQuery_140B54180(void* ent, s32 a);
extern "C" void* SQEnt_IntPtrQuery_140B54320(void* ent, s32 a);
extern "C" void* SQEnt_IntPtrQuery_140CDAB60(void* ent, s32 a);
extern "C" const char* SQEnt_IntStrQuery_140B4F930(void* ent, s32 a);
extern "C" const char* SQEnt_IntStrQuery_140B51B70(void* ent, s32 a);
extern "C" const char* SQEnt_IntStrQuery_140C03BA0(void* ent, s32 a);
extern "C" bool SQEnt_StrBoolQuery_140B4B800(void* ent, const char* s);
extern "C" bool SQEnt_StrBoolQuery_140B4B880(void* ent, const char* s);
extern "C" bool SQEnt_StrBoolQuery_140B61BF0(void* ent, const char* s);
extern "C" bool SQEnt_StrBoolQuery_140B62920(void* ent, const char* s);
extern "C" bool SQEnt_StrBoolQuery_140BE1EE0(void* ent, const char* s);
extern "C" bool SQEnt_StrBoolQuery_140BFA530(void* ent, const char* s);
extern "C" void* SQEnt_StrPtrQuery_140B62CB0(void* ent, const char* s);
extern "C" void* SQEnt_StrPtrQuery_140BFA8E0(void* ent, const char* s);
extern "C" void* SQEnt_StrPtrQuery_140CDAD60(void* ent, const char* s);
extern "C" void* SQEnt_StrPtrQuery_140DF8F30(void* ent, const char* s);
extern "C" bool SQEnt_VecBoolQuery_140BEC190(void* ent, const Vector* v);
extern "C" bool SQEnt_VecBoolQuery_140BF8B20(void* ent, const Vector* v);
extern "C" bool SQEnt_VecBoolQuery_140DD4E70(void* ent, const Vector* v);
extern "C" bool SQEnt_VecBoolQuery_140E27B00(void* ent, const Vector* v);
extern "C" const char* SQPlayer_DataAssetQuery_1408EB870(void* store, void* tbl, const char* key);
extern "C" const char* SQPlayer_DataAssetQuery_1408EB900(void* store, void* tbl, const char* key);
extern "C" void* SQWorld_StrPtrQuery_140B598F0(const char* s);
extern "C" void* SQWorld_StrPtrQuery_140C19B00(const char* s);
extern "C" void* SQWorld_StrPtrQuery_140E0BD00(const char* s);
extern "C" void* SQWorld_StrPtrQuery_140E400A0(const char* s);
extern "C" void* SQWorld_StrPtrQuery_140E469D0(const char* s);
extern "C" void* SQWorld_StrVec2PtrQuery_SEQ(const char* s, const Vector* a, const Vector* b);
extern "C" void* SQWorld_Str2PtrQuery_140E40140(const char* a, const char* b);
extern "C" void* SQWorld_Str2PtrQuery_140E46B90(const char* a, const char* b);
extern "C" void* SQWorld_IntPtrQuery_140C0B190(s32 a);
extern "C" void* SQWorld_IntPtrQuery_140C45AF0(s32 a);
extern "C" bool SQWorld_StrBoolQuery_140C19A00(const char* s);
extern "C" bool SQWorld_StrBoolQuery_140C67680(const char* s);
extern "C" const char** SQWorld_Str2AssetQuery_SEQ(const char** out, const char* a, const char* b);

static FORCEINLINE s32 SQCheckError_SEQ(SQVM_SEQ* vm, s32 retCount)
{
    SQSharedState_SEQ* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQScript_ReportError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQGetInt_SEQ(SQObject_SEQ* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}


template<class Callback>
static FORCEINLINE s32 SQEnt_BoolQueryBinding(SQVM_SEQ* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    bool res = callback(ent);
    sq_pushbool_141061CD0(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_StrQueryBinding(SQVM_SEQ* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    const char* res = callback(ent);
    sq_pushstring_141061A50(vm, res, -1);
    return SQCheckError_SEQ(vm, 1);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_IntStrQueryBinding(SQVM_SEQ* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEQ(&vm->m_pStackBase[1]);
    const char* res = callback(ent, a);
    sq_pushstring_141061A50(vm, res, -1);
    return SQCheckError_SEQ(vm, 1);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_StrBoolQueryBinding(SQVM_SEQ* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    bool res = callback(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushbool_141061CD0(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_VecBoolQueryBinding(SQVM_SEQ* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    bool res = callback(ent, &vm->m_pStackBase[1].m_vecVal);
    sq_pushbool_141061CD0(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

template<class Callback>
static FORCEINLINE s32 SQWorld_StrBoolQueryBinding(SQVM_SEQ* vm, Callback callback)
{
    bool res = callback(vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushbool_141061CD0(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140d187f0 symbol=SQ_ServerQuery_bool0_0x140d187f0 status=cleaned name=SQ_ServerQuery_bool0_0x140d187f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140d187f0(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140D2A15C);
}

// @decomp va=0x140d19a20 symbol=SQ_ServerQuery_bool0_0x140d19a20 status=cleaned name=SQ_ServerQuery_bool0_0x140d19a20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140d19a20(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140B5ED60);
}

// @decomp va=0x140d1e7f0 symbol=SQ_ServerQuery_bool0_0x140d1e7f0 status=cleaned name=SQ_ServerQuery_bool0_0x140d1e7f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140d1e7f0(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140D2A0E4);
}

// @decomp va=0x140d1e850 symbol=SQ_ServerQuery_bool0_0x140d1e850 status=cleaned name=SQ_ServerQuery_bool0_0x140d1e850 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140d1e850(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140D2A1B0);
}

// @decomp va=0x140d867e0 symbol=SQ_ServerQuery_bool0_0x140d867e0 status=cleaned name=SQ_ServerQuery_bool0_0x140d867e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140d867e0(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140D6F8D0);
}

// @decomp va=0x140e66c90 symbol=SQ_ServerQuery_bool0_0x140e66c90 status=cleaned name=SQ_ServerQuery_bool0_0x140e66c90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e66c90(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140E18C00);
}

// @decomp va=0x140e69bb0 symbol=SQ_ServerQuery_bool0_0x140e69bb0 status=cleaned name=SQ_ServerQuery_bool0_0x140e69bb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e69bb0(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140C0FB30);
}

// @decomp va=0x140e6c580 symbol=SQ_ServerQuery_bool0_0x140e6c580 status=cleaned name=SQ_ServerQuery_bool0_0x140e6c580 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e6c580(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140BDE620);
}

// @decomp va=0x140e6d530 symbol=SQ_ServerQuery_bool0_0x140e6d530 status=cleaned name=SQ_ServerQuery_bool0_0x140e6d530 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e6d530(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140BFEA40);
}

// @decomp va=0x140e6d6b0 symbol=SQ_ServerQuery_bool0_0x140e6d6b0 status=cleaned name=SQ_ServerQuery_bool0_0x140e6d6b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e6d6b0(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_14049CA1C);
}

// @decomp va=0x140e70540 symbol=SQ_ServerQuery_bool0_0x140e70540 status=cleaned name=SQ_ServerQuery_bool0_0x140e70540 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e70540(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140DD7640);
}

// @decomp va=0x140e705a0 symbol=SQ_ServerQuery_bool0_0x140e705a0 status=cleaned name=SQ_ServerQuery_bool0_0x140e705a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e705a0(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140DD75C0);
}

// @decomp va=0x140e710b0 symbol=SQ_ServerQuery_bool0_0x140e710b0 status=cleaned name=SQ_ServerQuery_bool0_0x140e710b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e710b0(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140BF54D0);
}

// @decomp va=0x140e71bf0 symbol=SQ_ServerQuery_bool0_0x140e71bf0 status=cleaned name=SQ_ServerQuery_bool0_0x140e71bf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e71bf0(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140BF4690);
}

// @decomp va=0x140e71d50 symbol=SQ_ServerQuery_bool0_0x140e71d50 status=cleaned name=SQ_ServerQuery_bool0_0x140e71d50 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e71d50(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140BF45D0);
}

// @decomp va=0x140e771b0 symbol=SQ_ServerQuery_bool0_0x140e771b0 status=cleaned name=SQ_ServerQuery_bool0_0x140e771b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e771b0(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140BF8030);
}

// @decomp va=0x140e77210 symbol=SQ_ServerQuery_bool0_0x140e77210 status=cleaned name=SQ_ServerQuery_bool0_0x140e77210 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_bool0_0x140e77210(SQVM_SEQ* vm)
{
    return SQEnt_BoolQueryBinding(vm, SQEnt_BoolQuery_140BF7F90);
}

// @decomp va=0x140d21080 symbol=SQ_ServerQuery_ent0_0x140d21080 status=cleaned name=SQ_ServerQuery_ent0_0x140d21080 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_ent0_0x140d21080(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_140B548E0(ent);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e68220 symbol=SQ_ServerQuery_ent0_0x140e68220 status=cleaned name=SQ_ServerQuery_ent0_0x140e68220 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_ent0_0x140e68220(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_140E0C810(ent);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e6a8d0 symbol=SQ_ServerQuery_ent0_0x140e6a8d0 status=cleaned name=SQ_ServerQuery_ent0_0x140e6a8d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_ent0_0x140e6a8d0(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_141020BF0(ent);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e72340 symbol=SQ_ServerQuery_ent0_0x140e72340 status=cleaned name=SQ_ServerQuery_ent0_0x140e72340 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_ent0_0x140e72340(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_140BF3B40(ent);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e727b0 symbol=SQ_ServerQuery_ent0_0x140e727b0 status=cleaned name=SQ_ServerQuery_ent0_0x140e727b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_ent0_0x140e727b0(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_140BF3200(ent);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e7a780 symbol=SQ_ServerQuery_ent0_0x140e7a780 status=cleaned name=SQ_ServerQuery_ent0_0x140e7a780 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_ent0_0x140e7a780(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_140BE83A0(ent);
    sq_pushentity_141061D30(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e7a7e0 symbol=SQ_ServerQuery_ent0_0x140e7a7e0 status=cleaned name=SQ_ServerQuery_ent0_0x140e7a7e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_ent0_0x140e7a7e0(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    void* res = SQEnt_PtrQuery_140BE8300(ent);
    sq_pushentity_141061D30(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140d18850 symbol=SQ_ServerQuery_str0_0x140d18850 status=cleaned name=SQ_ServerQuery_str0_0x140d18850 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str0_0x140d18850(SQVM_SEQ* vm)
{
    return SQEnt_StrQueryBinding(vm, SQEnt_StrQuery_1404FE4AC);
}

// @decomp va=0x140d19d00 symbol=SQ_ServerQuery_str0_0x140d19d00 status=cleaned name=SQ_ServerQuery_str0_0x140d19d00 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str0_0x140d19d00(SQVM_SEQ* vm)
{
    return SQEnt_StrQueryBinding(vm, SQEnt_StrQuery_140B5C340);
}

// @decomp va=0x140d1a810 symbol=SQ_ServerQuery_str0_0x140d1a810 status=cleaned name=SQ_ServerQuery_str0_0x140d1a810 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str0_0x140d1a810(SQVM_SEQ* vm)
{
    return SQEnt_StrQueryBinding(vm, SQEnt_StrQuery_140B5E570);
}

// @decomp va=0x140d1c5a0 symbol=SQ_ServerQuery_str0_0x140d1c5a0 status=cleaned name=SQ_ServerQuery_str0_0x140d1c5a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str0_0x140d1c5a0(SQVM_SEQ* vm)
{
    return SQEnt_StrQueryBinding(vm, SQEnt_StrQuery_140C96220);
}

// @decomp va=0x140d231f0 symbol=SQ_ServerQuery_str0_0x140d231f0 status=cleaned name=SQ_ServerQuery_str0_0x140d231f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str0_0x140d231f0(SQVM_SEQ* vm)
{
    return SQEnt_StrQueryBinding(vm, SQEnt_StrQuery_140B4CDA0);
}

// @decomp va=0x140e69000 symbol=SQ_ServerQuery_str0_0x140e69000 status=cleaned name=SQ_ServerQuery_str0_0x140e69000 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str0_0x140e69000(SQVM_SEQ* vm)
{
    return SQEnt_StrQueryBinding(vm, SQEnt_StrQuery_140D8A6F0);
}

// @decomp va=0x140d1f740 symbol=SQ_ServerQuery_asset0_0x140d1f740 status=cleaned name=SQ_ServerQuery_asset0_0x140d1f740 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_asset0_0x140d1f740(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    const char* tmp;
    const char* res = *SQEnt_AssetQuery_140D2A24C(ent, &tmp);
    sq_pushasset_141061B50(vm, res, -1);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e67fa0 symbol=SQ_ServerQuery_asset0_0x140e67fa0 status=cleaned name=SQ_ServerQuery_asset0_0x140e67fa0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_asset0_0x140e67fa0(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    const char* tmp;
    const char* res = *SQEnt_AssetQuery_140E0D3A0(ent, &tmp);
    sq_pushasset_141061B50(vm, res, -1);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140d205b0 symbol=SQ_ServerQuery_int1_ent_0x140d205b0 status=cleaned name=SQ_ServerQuery_int1_ent_0x140d205b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_int1_ent_0x140d205b0(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEQ(&vm->m_pStackBase[1]);
    void* res = SQEnt_IntPtrQuery_140B54320(ent, a);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140d20630 symbol=SQ_ServerQuery_int1_ent_0x140d20630 status=cleaned name=SQ_ServerQuery_int1_ent_0x140d20630 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_int1_ent_0x140d20630(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEQ(&vm->m_pStackBase[1]);
    void* res = SQEnt_IntPtrQuery_140CDAB60(ent, a);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140d207b0 symbol=SQ_ServerQuery_int1_ent_0x140d207b0 status=cleaned name=SQ_ServerQuery_int1_ent_0x140d207b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_int1_ent_0x140d207b0(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEQ(&vm->m_pStackBase[1]);
    void* res = SQEnt_IntPtrQuery_140B54180(ent, a);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140d20e60 symbol=SQ_ServerQuery_int1_ent_0x140d20e60 status=cleaned name=SQ_ServerQuery_int1_ent_0x140d20e60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_int1_ent_0x140d20e60(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEQ(&vm->m_pStackBase[1]);
    void* res = SQEnt_IntPtrQuery_140B53070(ent, a);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140d211e0 symbol=SQ_ServerQuery_int1_ent_0x140d211e0 status=cleaned name=SQ_ServerQuery_int1_ent_0x140d211e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_int1_ent_0x140d211e0(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEQ(&vm->m_pStackBase[1]);
    void* res = SQEnt_IntPtrQuery_140B52EC0(ent, a);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140d248c0 symbol=SQ_ServerQuery_int1_ent_0x140d248c0 status=cleaned name=SQ_ServerQuery_int1_ent_0x140d248c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_int1_ent_0x140d248c0(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 a = SQGetInt_SEQ(&vm->m_pStackBase[1]);
    void* res = SQEnt_IntPtrQuery_140B485D0(ent, a);
    sq_pushentity_141061D30(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140c8b900 symbol=SQ_ServerQuery_int1_str_0x140c8b900 status=cleaned name=SQ_ServerQuery_int1_str_0x140c8b900 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_int1_str_0x140c8b900(SQVM_SEQ* vm)
{
    return SQEnt_IntStrQueryBinding(vm, SQEnt_IntStrQuery_140C03BA0);
}

// @decomp va=0x140d224b0 symbol=SQ_ServerQuery_int1_str_0x140d224b0 status=cleaned name=SQ_ServerQuery_int1_str_0x140d224b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_int1_str_0x140d224b0(SQVM_SEQ* vm)
{
    return SQEnt_IntStrQueryBinding(vm, SQEnt_IntStrQuery_140B51B70);
}

// @decomp va=0x140d23c80 symbol=SQ_ServerQuery_int1_str_0x140d23c80 status=cleaned name=SQ_ServerQuery_int1_str_0x140d23c80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_int1_str_0x140d23c80(SQVM_SEQ* vm)
{
    return SQEnt_IntStrQueryBinding(vm, SQEnt_IntStrQuery_140B4F930);
}

// @decomp va=0x140d12c40 symbol=SQ_ServerQuery_str1_bool_0x140d12c40 status=cleaned name=SQ_ServerQuery_str1_bool_0x140d12c40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str1_bool_0x140d12c40(SQVM_SEQ* vm)
{
    return SQEnt_StrBoolQueryBinding(vm, SQEnt_StrBoolQuery_140B62920);
}

// @decomp va=0x140d1cff0 symbol=SQ_ServerQuery_str1_bool_0x140d1cff0 status=cleaned name=SQ_ServerQuery_str1_bool_0x140d1cff0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str1_bool_0x140d1cff0(SQVM_SEQ* vm)
{
    return SQEnt_StrBoolQueryBinding(vm, SQEnt_StrBoolQuery_140B61BF0);
}

// @decomp va=0x140d23470 symbol=SQ_ServerQuery_str1_bool_0x140d23470 status=cleaned name=SQ_ServerQuery_str1_bool_0x140d23470 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str1_bool_0x140d23470(SQVM_SEQ* vm)
{
    return SQEnt_StrBoolQueryBinding(vm, SQEnt_StrBoolQuery_140B4B880);
}

// @decomp va=0x140d234e0 symbol=SQ_ServerQuery_str1_bool_0x140d234e0 status=cleaned name=SQ_ServerQuery_str1_bool_0x140d234e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str1_bool_0x140d234e0(SQVM_SEQ* vm)
{
    return SQEnt_StrBoolQueryBinding(vm, SQEnt_StrBoolQuery_140B4B800);
}

// @decomp va=0x140e6c030 symbol=SQ_ServerQuery_str1_bool_0x140e6c030 status=cleaned name=SQ_ServerQuery_str1_bool_0x140e6c030 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str1_bool_0x140e6c030(SQVM_SEQ* vm)
{
    return SQEnt_StrBoolQueryBinding(vm, SQEnt_StrBoolQuery_140BFA530);
}

// @decomp va=0x140e759f0 symbol=SQ_ServerQuery_str1_bool_0x140e759f0 status=cleaned name=SQ_ServerQuery_str1_bool_0x140e759f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str1_bool_0x140e759f0(SQVM_SEQ* vm)
{
    return SQEnt_StrBoolQueryBinding(vm, SQEnt_StrBoolQuery_140BE1EE0);
}

// @decomp va=0x140d12990 symbol=SQ_ServerQuery_str1_ent_0x140d12990 status=cleaned name=SQ_ServerQuery_str1_ent_0x140d12990 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str1_ent_0x140d12990(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    void* res = SQEnt_StrPtrQuery_140B62CB0(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140d200f0 symbol=SQ_ServerQuery_str1_ent_0x140d200f0 status=cleaned name=SQ_ServerQuery_str1_ent_0x140d200f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str1_ent_0x140d200f0(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    void* res = SQEnt_StrPtrQuery_140CDAD60(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e69d60 symbol=SQ_ServerQuery_str1_ent_0x140e69d60 status=cleaned name=SQ_ServerQuery_str1_ent_0x140e69d60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str1_ent_0x140e69d60(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    void* res = SQEnt_StrPtrQuery_140DF8F30(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e6bd80 symbol=SQ_ServerQuery_str1_ent_0x140e6bd80 status=cleaned name=SQ_ServerQuery_str1_ent_0x140e6bd80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_str1_ent_0x140e6bd80(SQVM_SEQ* vm)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    void* res = SQEnt_StrPtrQuery_140BFA8E0(ent, vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e66c20 symbol=SQ_ServerQuery_vec1_bool_0x140e66c20 status=cleaned name=SQ_ServerQuery_vec1_bool_0x140e66c20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_vec1_bool_0x140e66c20(SQVM_SEQ* vm)
{
    return SQEnt_VecBoolQueryBinding(vm, SQEnt_VecBoolQuery_140E27B00);
}

// @decomp va=0x140e6d760 symbol=SQ_ServerQuery_vec1_bool_0x140e6d760 status=cleaned name=SQ_ServerQuery_vec1_bool_0x140e6d760 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_vec1_bool_0x140e6d760(SQVM_SEQ* vm)
{
    return SQEnt_VecBoolQueryBinding(vm, SQEnt_VecBoolQuery_140BF8B20);
}

// @decomp va=0x140e70870 symbol=SQ_ServerQuery_vec1_bool_0x140e70870 status=cleaned name=SQ_ServerQuery_vec1_bool_0x140e70870 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_vec1_bool_0x140e70870(SQVM_SEQ* vm)
{
    return SQEnt_VecBoolQueryBinding(vm, SQEnt_VecBoolQuery_140BEC190);
}

// @decomp va=0x140e7c7a0 symbol=SQ_ServerQuery_vec1_bool_0x140e7c7a0 status=cleaned name=SQ_ServerQuery_vec1_bool_0x140e7c7a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_vec1_bool_0x140e7c7a0(SQVM_SEQ* vm)
{
    return SQEnt_VecBoolQueryBinding(vm, SQEnt_VecBoolQuery_140DD4E70);
}

// @decomp va=0x140e75050 symbol=SQ_ServerQuery_player_str1_asset_0x140e75050 status=cleaned name=SQ_ServerQuery_player_str1_asset_0x140e75050 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_player_str1_asset_0x140e75050(SQVM_SEQ* vm)
{
    CPlayerData_SEQ* ent;
    if (!sq_getentity_1410586E0(vm, (void**)&ent))
        return -1;
    const char* res = SQPlayer_DataAssetQuery_1408EB870(ent->m_pStore, *ent->m_pTable, vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushasset_141061B50(vm, res, -1);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e750f0 symbol=SQ_ServerQuery_player_str1_asset_0x140e750f0 status=cleaned name=SQ_ServerQuery_player_str1_asset_0x140e750f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_player_str1_asset_0x140e750f0(SQVM_SEQ* vm)
{
    CPlayerData_SEQ* ent;
    if (!sq_getentity_1410586E0(vm, (void**)&ent))
        return -1;
    const char* res = SQPlayer_DataAssetQuery_1408EB900(ent->m_pStore, *ent->m_pTable, vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushasset_141061B50(vm, res, -1);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e75190 symbol=SQ_ServerQuery_player_str1_asset_0x140e75190 status=cleaned name=SQ_ServerQuery_player_str1_asset_0x140e75190 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_player_str1_asset_0x140e75190(SQVM_SEQ* vm)
{
    CPlayerData_SEQ* ent;
    if (!sq_getentity_1410586E0(vm, (void**)&ent))
        return -1;
    const char* res = SQPlayer_DataAssetQuery_1408EB870(ent->m_pStore, *ent->m_pTable, vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushasset_141061A50(vm, res, -1);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140c89b60 symbol=SQ_ServerQuery_gstr1_ent_0x140c89b60 status=cleaned name=SQ_ServerQuery_gstr1_ent_0x140c89b60 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_gstr1_ent_0x140c89b60(SQVM_SEQ* vm)
{
    void* res = SQWorld_StrPtrQuery_140C19B00(vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e61640 symbol=SQ_ServerQuery_gstr1_ent_0x140e61640 status=cleaned name=SQ_ServerQuery_gstr1_ent_0x140e61640 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_gstr1_ent_0x140e61640(SQVM_SEQ* vm)
{
    void* res = SQWorld_StrPtrQuery_140B598F0(vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e64450 symbol=SQ_ServerQuery_gstr1_ent_0x140e64450 status=cleaned name=SQ_ServerQuery_gstr1_ent_0x140e64450 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_gstr1_ent_0x140e64450(SQVM_SEQ* vm)
{
    void* res = SQWorld_StrPtrQuery_140E469D0(vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e64e30 symbol=SQ_ServerQuery_gstr1_ent_0x140e64e30 status=cleaned name=SQ_ServerQuery_gstr1_ent_0x140e64e30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_gstr1_ent_0x140e64e30(SQVM_SEQ* vm)
{
    void* res = SQWorld_StrPtrQuery_140E400A0(vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e67f40 symbol=SQ_ServerQuery_gstr1_ent_0x140e67f40 status=cleaned name=SQ_ServerQuery_gstr1_ent_0x140e67f40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_gstr1_ent_0x140e67f40(SQVM_SEQ* vm)
{
    void* res = SQWorld_StrPtrQuery_140E0BD00(vm->m_pStackBase[1].m_pStr->m_szVal);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e643f0 symbol=SQ_ServerQuery_gstr2_ent_0x140e643f0 status=cleaned name=SQ_ServerQuery_gstr2_ent_0x140e643f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_gstr2_ent_0x140e643f0(SQVM_SEQ* vm)
{
    SQObject_SEQ* base = vm->m_pStackBase;
    void* res = SQWorld_Str2PtrQuery_140E46B90(base[1].m_pStr->m_szVal, base[2].m_pStr->m_szVal);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140e64dd0 symbol=SQ_ServerQuery_gstr2_ent_0x140e64dd0 status=cleaned name=SQ_ServerQuery_gstr2_ent_0x140e64dd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_gstr2_ent_0x140e64dd0(SQVM_SEQ* vm)
{
    SQObject_SEQ* base = vm->m_pStackBase;
    void* res = SQWorld_Str2PtrQuery_140E40140(base[1].m_pStr->m_szVal, base[2].m_pStr->m_szVal);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140c84240 symbol=SQ_ServerQuery_gint1_ent_0x140c84240 status=cleaned name=SQ_ServerQuery_gint1_ent_0x140c84240 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_gint1_ent_0x140c84240(SQVM_SEQ* vm)
{
    s32 a = SQGetInt_SEQ(&vm->m_pStackBase[1]);
    void* res = SQWorld_IntPtrQuery_140C45AF0(a);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140c8a660 symbol=SQ_ServerQuery_gint1_ent_0x140c8a660 status=cleaned name=SQ_ServerQuery_gint1_ent_0x140c8a660 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_gint1_ent_0x140c8a660(SQVM_SEQ* vm)
{
    s32 a = SQGetInt_SEQ(&vm->m_pStackBase[1]);
    void* res = SQWorld_IntPtrQuery_140C0B190(a);
    sq_pushentity_140B38440(vm, res);
    return SQCheckError_SEQ(vm, 1);
}

// @decomp va=0x140c82a10 symbol=SQ_ServerQuery_gstr1_bool_0x140c82a10 status=cleaned name=SQ_ServerQuery_gstr1_bool_0x140c82a10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_gstr1_bool_0x140c82a10(SQVM_SEQ* vm)
{
    return SQWorld_StrBoolQueryBinding(vm, SQWorld_StrBoolQuery_140C67680);
}

// @decomp va=0x140c89e20 symbol=SQ_ServerQuery_gstr1_bool_0x140c89e20 status=cleaned name=SQ_ServerQuery_gstr1_bool_0x140c89e20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerQuery_gstr1_bool_0x140c89e20(SQVM_SEQ* vm)
{
    return SQWorld_StrBoolQueryBinding(vm, SQWorld_StrBoolQuery_140C19A00);
}
