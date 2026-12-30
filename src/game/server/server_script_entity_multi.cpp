// Server-side Squirrel multi-argument entity and world native call wrappers.

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct SQString_SEM
{
    u8 pad_00[0x40];
    char m_szVal[1];            // +0x40
};

struct SQObject_SEM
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
                SQString_SEM* m_pStr;
            };                  // +0x08
        };
        struct
        {
            u32 m_nVecType;     // +0x00
            Vector m_vecVal;    // +0x04..+0x0f
        };
    };
};

struct SQSharedState_SEM
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler;      // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;            // +0x4438
};

struct SQVM_SEM
{
    u8 pad_00[0x58];
    SQObject_SEM* m_pStackBase;  // +0x58
    SQSharedState_SEM* m_pShared; // +0x60
};

extern "C" u8 sq_getentity_1410586E0(SQVM_SEM* vm, void** outEnt);
extern "C" void SQScript_ReportError_141055B50(void* handler, SQVM_SEM* vm);
extern "C" void SQEnt_Int2Call_140B4F600(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140C03360(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140C03400(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140C034A0(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140C03540(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140C035E0(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140C03700(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140C077C0(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140CDE960(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140CDEA40(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140CDEF20(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140DC5850(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140DC6930(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140DC7100(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140DC71C0(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140DD5200(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140DD5280(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140DD7CA0(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140E0DE30(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140E0DEC0(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int2Call_140E0DF50(void* ent, s32 a, s32 b);
extern "C" void SQEnt_Int3Call_140D04680(void* ent, s32 a, s32 b, s32 c);
extern "C" void SQEnt_Int3Call_140E3E360(void* ent, s32 a, s32 b, s32 c);
extern "C" void SQEnt_Float2Call_140B55AA0(void* ent, f32 a, f32 b);
extern "C" void SQEnt_Float2Call_140C1FE90(void* ent, f32 a, f32 b);
extern "C" void SQEnt_Float2Call_140C1FEF0(void* ent, f32 a, f32 b);
extern "C" void SQEnt_Float2Call_140CCB280(void* ent, f32 a, f32 b);
extern "C" void SQEnt_Float2Call_140D09FB0(void* ent, f32 a, f32 b);
extern "C" void SQEnt_Float2Call_140DDD0F0(void* ent, f32 a, f32 b);
extern "C" void SQEnt_Float2Call_140E333A0(void* ent, f32 a, f32 b);
extern "C" void SQEnt_Float3Call_140C24C40(void* ent, f32 a, f32 b, f32 c);
extern "C" void SQEnt_Float3Call_140D09B10(void* ent, f32 a, f32 b, f32 c);
extern "C" void SQEnt_Float3Call_140DC47C0(void* ent, f32 a, f32 b, f32 c);
extern "C" void SQEnt_Float3Call_140E33420(void* ent, f32 a, f32 b, f32 c);
extern "C" void SQEnt_IntFloatCall_140C03680(void* ent, s32 a, f32 b);
extern "C" void SQEnt_IntFloatCall_140C03770(void* ent, s32 a, f32 b);
extern "C" void SQEnt_IntFloatCall_140C07740(void* ent, s32 a, f32 b);
extern "C" void SQEnt_IntFloatCall_140C07830(void* ent, s32 a, f32 b);
extern "C" void SQEnt_IntFloatCall_140CC87A0(void* ent, s32 a, f32 b);
extern "C" void SQEnt_IntStrCall_140B4F6C0(void* ent, s32 a, const char* s);
extern "C" void SQEnt_IntStrCall_140C078B0(void* ent, s32 a, const char* s);
extern "C" void SQEnt_IntStrCall_140C07940(void* ent, s32 a, const char* s);
extern "C" void SQEnt_IntStrCall_140CDEEC0(void* ent, s32 a, const char* s);
extern "C" void SQEnt_StrFloatCall_140D0C320(void* ent, const char* s, f32 a);
extern "C" void SQEnt_StrFloatCall_140D0C420(void* ent, const char* s, f32 a);
extern "C" void SQEnt_StrFloatCall_140DD9BD0(void* ent, const char* s, f32 a);
extern "C" void SQEnt_StrFloatCall_140DD9D00(void* ent, const char* s, f32 a);
extern "C" void SQEnt_StrFloat2Call_140D0C390(void* ent, const char* s, f32 a, f32 b);
extern "C" void SQEnt_StrFloat2Call_140DD9C60(void* ent, const char* s, f32 a, f32 b);
extern "C" void SQEnt_StrIntCall_140D0C2B0(void* ent, const char* s, s32 a);
extern "C" void SQEnt_StrIntCall_140DD9B40(void* ent, const char* s, s32 a);
extern "C" void SQEnt_StrBoolCall_140D0C200(void* ent, const char* s, bool b);
extern "C" void SQEnt_StrBoolCall_140DD9A70(void* ent, const char* s, bool b);
extern "C" void SQEnt_Str2Call_140CE81E0(void* ent, const char* a, const char* b);
extern "C" void SQEnt_Str2Call_140D6E4C0(void* ent, const char* a, const char* b);
extern "C" void SQEnt_Vec2Call_140C23530(void* ent, const Vector* a, const Vector* b);
extern "C" void SQEnt_Vec2Call_140CBDDE0(void* ent, const Vector* a, const Vector* b);
extern "C" void SQEnt_Vec2Call_140D05DB0(void* ent, const Vector* a, const Vector* b);
extern "C" void SQEnt_Vec2Call_140D05E20(void* ent, const Vector* a, const Vector* b);
extern "C" void SQEnt_VecFloatCall_140BFE760(void* ent, const Vector* v, f32 a);
extern "C" void SQEnt_VecFloatCall_140C23CA0(void* ent, const Vector* v, f32 a);
extern "C" void SQEnt_VecFloatCall_140D52520(void* ent, const Vector* v, f32 a);
extern "C" void SQEnt_VecFloat3Call_140C22D50(void* ent, const Vector* v, f32 a, f32 b, f32 c);
extern "C" void SQEnt_VecFloat3Call_140C23150(void* ent, const Vector* v, f32 a, f32 b, f32 c);
extern "C" void SQEnt_VecFloat3Call_140C23810(void* ent, const Vector* v, f32 a, f32 b, f32 c);
extern "C" void SQEnt_VecFloat3Call_140DB9B90(void* ent, const Vector* v, f32 a, f32 b, f32 c);
extern "C" void SQWorld_StrBoolCall_140C19900(const char* s, bool b);
extern "C" void SQWorld_StrBoolCall_140C67E40(const char* s, bool b);
extern "C" void SQWorld_StrIntCall_140C46D80(const char* s, s32 a);
extern "C" void SQWorld_StrIntCall_140C67C40(const char* s, s32 a);
extern "C" void SQWorld_StrFloatCall_140C19980(const char* s, f32 a);
extern "C" void SQWorld_StrFloatCall_140C67D40(const char* s, f32 a);

static FORCEINLINE s32 SQCheckError_SEM(SQVM_SEM* vm, s32 retCount)
{
    SQSharedState_SEM* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQScript_ReportError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQGetInt_SEM(SQObject_SEM* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

static FORCEINLINE f32 SQGetFloat_SEM(SQObject_SEM* arg)
{
    return (arg->m_nType == 0x5000004u) ? arg->m_flFloat : (f32)arg->m_nInt;
}


template<class Callback>
static FORCEINLINE s32 SQEnt_Int2CallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    s32 b = SQGetInt_SEM(&base[2]);
    s32 a = SQGetInt_SEM(&base[1]);
    callback(ent, a, b);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_Int3CallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    s32 c = SQGetInt_SEM(&base[3]);
    s32 b = SQGetInt_SEM(&base[2]);
    s32 a = SQGetInt_SEM(&base[1]);
    callback(ent, a, b, c);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_Float2CallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    f32 b = SQGetFloat_SEM(&base[2]);
    f32 a = SQGetFloat_SEM(&base[1]);
    callback(ent, a, b);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_Float3CallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    f32 c = SQGetFloat_SEM(&base[3]);
    f32 b = SQGetFloat_SEM(&base[2]);
    f32 a = SQGetFloat_SEM(&base[1]);
    callback(ent, a, b, c);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_IntFloatCallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    f32 b = SQGetFloat_SEM(&base[2]);
    s32 a = SQGetInt_SEM(&base[1]);
    callback(ent, a, b);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_IntStrCallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    s32 a = SQGetInt_SEM(&base[1]);
    callback(ent, a, base[2].m_pStr->m_szVal);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_StrFloatCallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    f32 b = SQGetFloat_SEM(&base[2]);
    callback(ent, base[1].m_pStr->m_szVal, b);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_StrFloat2CallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    f32 c = SQGetFloat_SEM(&base[3]);
    f32 b = SQGetFloat_SEM(&base[2]);
    callback(ent, base[1].m_pStr->m_szVal, b, c);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_StrIntCallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    s32 b = SQGetInt_SEM(&base[2]);
    callback(ent, base[1].m_pStr->m_szVal, b);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_StrBoolCallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    callback(ent, base[1].m_pStr->m_szVal, base[2].m_nInt != 0);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_Str2CallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    callback(ent, base[1].m_pStr->m_szVal, base[2].m_pStr->m_szVal);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_Vec2CallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    callback(ent, &base[1].m_vecVal, &base[2].m_vecVal);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_VecFloatCallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    f32 b = SQGetFloat_SEM(&base[2]);
    callback(ent, &base[1].m_vecVal, b);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQEnt_VecFloat3CallBinding(SQVM_SEM* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_SEM* base = vm->m_pStackBase;
    f32 c = SQGetFloat_SEM(&base[4]);
    f32 b = SQGetFloat_SEM(&base[3]);
    f32 a = SQGetFloat_SEM(&base[2]);
    callback(ent, &base[1].m_vecVal, a, b, c);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQWorld_StrBoolCallBinding(SQVM_SEM* vm, Callback callback)
{
    SQObject_SEM* base = vm->m_pStackBase;
    callback(base[1].m_pStr->m_szVal, base[2].m_nInt != 0);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQWorld_StrIntCallBinding(SQVM_SEM* vm, Callback callback)
{
    SQObject_SEM* base = vm->m_pStackBase;
    s32 b = SQGetInt_SEM(&base[2]);
    callback(base[1].m_pStr->m_szVal, b);
    return SQCheckError_SEM(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 SQWorld_StrFloatCallBinding(SQVM_SEM* vm, Callback callback)
{
    SQObject_SEM* base = vm->m_pStackBase;
    f32 b = SQGetFloat_SEM(&base[2]);
    callback(base[1].m_pStr->m_szVal, b);
    return SQCheckError_SEM(vm, 0);
}

// @decomp va=0x140c8b450 symbol=SQ_ServerEntMulti_int2_0x140c8b450 status=cleaned name=SQ_ServerEntMulti_int2_0x140c8b450 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140c8b450(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140C077C0);
}

// @decomp va=0x140c8c350 symbol=SQ_ServerEntMulti_int2_0x140c8c350 status=cleaned name=SQ_ServerEntMulti_int2_0x140c8c350 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140c8c350(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140C03700);
}

// @decomp va=0x140c8c450 symbol=SQ_ServerEntMulti_int2_0x140c8c450 status=cleaned name=SQ_ServerEntMulti_int2_0x140c8c450 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140c8c450(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140C035E0);
}

// @decomp va=0x140c8c4d0 symbol=SQ_ServerEntMulti_int2_0x140c8c4d0 status=cleaned name=SQ_ServerEntMulti_int2_0x140c8c4d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140c8c4d0(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140C03540);
}

// @decomp va=0x140c8c550 symbol=SQ_ServerEntMulti_int2_0x140c8c550 status=cleaned name=SQ_ServerEntMulti_int2_0x140c8c550 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140c8c550(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140C034A0);
}

// @decomp va=0x140c8c5d0 symbol=SQ_ServerEntMulti_int2_0x140c8c5d0 status=cleaned name=SQ_ServerEntMulti_int2_0x140c8c5d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140c8c5d0(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140C03400);
}

// @decomp va=0x140c8c650 symbol=SQ_ServerEntMulti_int2_0x140c8c650 status=cleaned name=SQ_ServerEntMulti_int2_0x140c8c650 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140c8c650(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140C03360);
}

// @decomp va=0x140d20830 symbol=SQ_ServerEntMulti_int2_0x140d20830 status=cleaned name=SQ_ServerEntMulti_int2_0x140d20830 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140d20830(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140CDEA40);
}

// @decomp va=0x140d208b0 symbol=SQ_ServerEntMulti_int2_0x140d208b0 status=cleaned name=SQ_ServerEntMulti_int2_0x140d208b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140d208b0(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140CDE960);
}

// @decomp va=0x140d210e0 symbol=SQ_ServerEntMulti_int2_0x140d210e0 status=cleaned name=SQ_ServerEntMulti_int2_0x140d210e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140d210e0(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140CDEF20);
}

// @decomp va=0x140d241d0 symbol=SQ_ServerEntMulti_int2_0x140d241d0 status=cleaned name=SQ_ServerEntMulti_int2_0x140d241d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140d241d0(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140B4F600);
}

// @decomp va=0x140e67bc0 symbol=SQ_ServerEntMulti_int2_0x140e67bc0 status=cleaned name=SQ_ServerEntMulti_int2_0x140e67bc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140e67bc0(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140E0DF50);
}

// @decomp va=0x140e67c40 symbol=SQ_ServerEntMulti_int2_0x140e67c40 status=cleaned name=SQ_ServerEntMulti_int2_0x140e67c40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140e67c40(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140E0DEC0);
}

// @decomp va=0x140e67cc0 symbol=SQ_ServerEntMulti_int2_0x140e67cc0 status=cleaned name=SQ_ServerEntMulti_int2_0x140e67cc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140e67cc0(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140E0DE30);
}

// @decomp va=0x140e6ea90 symbol=SQ_ServerEntMulti_int2_0x140e6ea90 status=cleaned name=SQ_ServerEntMulti_int2_0x140e6ea90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140e6ea90(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140DD7CA0);
}

// @decomp va=0x140e78bf0 symbol=SQ_ServerEntMulti_int2_0x140e78bf0 status=cleaned name=SQ_ServerEntMulti_int2_0x140e78bf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140e78bf0(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140DC71C0);
}

// @decomp va=0x140e78c70 symbol=SQ_ServerEntMulti_int2_0x140e78c70 status=cleaned name=SQ_ServerEntMulti_int2_0x140e78c70 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140e78c70(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140DC7100);
}

// @decomp va=0x140e78dc0 symbol=SQ_ServerEntMulti_int2_0x140e78dc0 status=cleaned name=SQ_ServerEntMulti_int2_0x140e78dc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140e78dc0(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140DC6930);
}

// @decomp va=0x140e79a40 symbol=SQ_ServerEntMulti_int2_0x140e79a40 status=cleaned name=SQ_ServerEntMulti_int2_0x140e79a40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140e79a40(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140DC5850);
}

// @decomp va=0x140e7aa90 symbol=SQ_ServerEntMulti_int2_0x140e7aa90 status=cleaned name=SQ_ServerEntMulti_int2_0x140e7aa90 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140e7aa90(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140DD5280);
}

// @decomp va=0x140e7ab10 symbol=SQ_ServerEntMulti_int2_0x140e7ab10 status=cleaned name=SQ_ServerEntMulti_int2_0x140e7ab10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int2_0x140e7ab10(SQVM_SEM* vm)
{
    return SQEnt_Int2CallBinding(vm, SQEnt_Int2Call_140DD5200);
}

// @decomp va=0x140d18320 symbol=SQ_ServerEntMulti_int3_0x140d18320 status=cleaned name=SQ_ServerEntMulti_int3_0x140d18320 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int3_0x140d18320(SQVM_SEM* vm)
{
    return SQEnt_Int3CallBinding(vm, SQEnt_Int3Call_140D04680);
}

// @decomp va=0x140e65390 symbol=SQ_ServerEntMulti_int3_0x140e65390 status=cleaned name=SQ_ServerEntMulti_int3_0x140e65390 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int3_0x140e65390(SQVM_SEM* vm)
{
    return SQEnt_Int3CallBinding(vm, SQEnt_Int3Call_140E3E360);
}

// @decomp va=0x140c88f40 symbol=SQ_ServerEntMulti_flt2_0x140c88f40 status=cleaned name=SQ_ServerEntMulti_flt2_0x140c88f40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_flt2_0x140c88f40(SQVM_SEM* vm)
{
    return SQEnt_Float2CallBinding(vm, SQEnt_Float2Call_140C1FEF0);
}

// @decomp va=0x140c88fd0 symbol=SQ_ServerEntMulti_flt2_0x140c88fd0 status=cleaned name=SQ_ServerEntMulti_flt2_0x140c88fd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_flt2_0x140c88fd0(SQVM_SEM* vm)
{
    return SQEnt_Float2CallBinding(vm, SQEnt_Float2Call_140C1FE90);
}

// @decomp va=0x140d16800 symbol=SQ_ServerEntMulti_flt2_0x140d16800 status=cleaned name=SQ_ServerEntMulti_flt2_0x140d16800 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_flt2_0x140d16800(SQVM_SEM* vm)
{
    return SQEnt_Float2CallBinding(vm, SQEnt_Float2Call_140D09FB0);
}

// @decomp va=0x140d1f5c0 symbol=SQ_ServerEntMulti_flt2_0x140d1f5c0 status=cleaned name=SQ_ServerEntMulti_flt2_0x140d1f5c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_flt2_0x140d1f5c0(SQVM_SEM* vm)
{
    return SQEnt_Float2CallBinding(vm, SQEnt_Float2Call_140B55AA0);
}

// @decomp va=0x140d21c20 symbol=SQ_ServerEntMulti_flt2_0x140d21c20 status=cleaned name=SQ_ServerEntMulti_flt2_0x140d21c20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_flt2_0x140d21c20(SQVM_SEM* vm)
{
    return SQEnt_Float2CallBinding(vm, SQEnt_Float2Call_140CCB280);
}

// @decomp va=0x140e66390 symbol=SQ_ServerEntMulti_flt2_0x140e66390 status=cleaned name=SQ_ServerEntMulti_flt2_0x140e66390 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_flt2_0x140e66390(SQVM_SEM* vm)
{
    return SQEnt_Float2CallBinding(vm, SQEnt_Float2Call_140E333A0);
}

// @decomp va=0x140e6a930 symbol=SQ_ServerEntMulti_flt2_0x140e6a930 status=cleaned name=SQ_ServerEntMulti_flt2_0x140e6a930 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_flt2_0x140e6a930(SQVM_SEM* vm)
{
    return SQEnt_Float2CallBinding(vm, SQEnt_Float2Call_140DDD0F0);
}

// @decomp va=0x140c887b0 symbol=SQ_ServerEntMulti_flt3_0x140c887b0 status=cleaned name=SQ_ServerEntMulti_flt3_0x140c887b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_flt3_0x140c887b0(SQVM_SEM* vm)
{
    return SQEnt_Float3CallBinding(vm, SQEnt_Float3Call_140C24C40);
}

// @decomp va=0x140d16890 symbol=SQ_ServerEntMulti_flt3_0x140d16890 status=cleaned name=SQ_ServerEntMulti_flt3_0x140d16890 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_flt3_0x140d16890(SQVM_SEM* vm)
{
    return SQEnt_Float3CallBinding(vm, SQEnt_Float3Call_140D09B10);
}

// @decomp va=0x140e662f0 symbol=SQ_ServerEntMulti_flt3_0x140e662f0 status=cleaned name=SQ_ServerEntMulti_flt3_0x140e662f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_flt3_0x140e662f0(SQVM_SEM* vm)
{
    return SQEnt_Float3CallBinding(vm, SQEnt_Float3Call_140E33420);
}

// @decomp va=0x140e7c4d0 symbol=SQ_ServerEntMulti_flt3_0x140e7c4d0 status=cleaned name=SQ_ServerEntMulti_flt3_0x140e7c4d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_flt3_0x140e7c4d0(SQVM_SEM* vm)
{
    return SQEnt_Float3CallBinding(vm, SQEnt_Float3Call_140DC47C0);
}

// @decomp va=0x140c8b3d0 symbol=SQ_ServerEntMulti_int1_flt1_0x140c8b3d0 status=cleaned name=SQ_ServerEntMulti_int1_flt1_0x140c8b3d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int1_flt1_0x140c8b3d0(SQVM_SEM* vm)
{
    return SQEnt_IntFloatCallBinding(vm, SQEnt_IntFloatCall_140C07830);
}

// @decomp va=0x140c8b4d0 symbol=SQ_ServerEntMulti_int1_flt1_0x140c8b4d0 status=cleaned name=SQ_ServerEntMulti_int1_flt1_0x140c8b4d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int1_flt1_0x140c8b4d0(SQVM_SEM* vm)
{
    return SQEnt_IntFloatCallBinding(vm, SQEnt_IntFloatCall_140C07740);
}

// @decomp va=0x140c8c2d0 symbol=SQ_ServerEntMulti_int1_flt1_0x140c8c2d0 status=cleaned name=SQ_ServerEntMulti_int1_flt1_0x140c8c2d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int1_flt1_0x140c8c2d0(SQVM_SEM* vm)
{
    return SQEnt_IntFloatCallBinding(vm, SQEnt_IntFloatCall_140C03770);
}

// @decomp va=0x140c8c3d0 symbol=SQ_ServerEntMulti_int1_flt1_0x140c8c3d0 status=cleaned name=SQ_ServerEntMulti_int1_flt1_0x140c8c3d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int1_flt1_0x140c8c3d0(SQVM_SEM* vm)
{
    return SQEnt_IntFloatCallBinding(vm, SQEnt_IntFloatCall_140C03680);
}

// @decomp va=0x140d237b0 symbol=SQ_ServerEntMulti_int1_flt1_0x140d237b0 status=cleaned name=SQ_ServerEntMulti_int1_flt1_0x140d237b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int1_flt1_0x140d237b0(SQVM_SEM* vm)
{
    return SQEnt_IntFloatCallBinding(vm, SQEnt_IntFloatCall_140CC87A0);
}

// @decomp va=0x140c8b2d0 symbol=SQ_ServerEntMulti_int1_str1_0x140c8b2d0 status=cleaned name=SQ_ServerEntMulti_int1_str1_0x140c8b2d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int1_str1_0x140c8b2d0(SQVM_SEM* vm)
{
    return SQEnt_IntStrCallBinding(vm, SQEnt_IntStrCall_140C07940);
}

// @decomp va=0x140c8b350 symbol=SQ_ServerEntMulti_int1_str1_0x140c8b350 status=cleaned name=SQ_ServerEntMulti_int1_str1_0x140c8b350 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int1_str1_0x140c8b350(SQVM_SEM* vm)
{
    return SQEnt_IntStrCallBinding(vm, SQEnt_IntStrCall_140C078B0);
}

// @decomp va=0x140d21160 symbol=SQ_ServerEntMulti_int1_str1_0x140d21160 status=cleaned name=SQ_ServerEntMulti_int1_str1_0x140d21160 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int1_str1_0x140d21160(SQVM_SEM* vm)
{
    return SQEnt_IntStrCallBinding(vm, SQEnt_IntStrCall_140CDEEC0);
}

// @decomp va=0x140d24150 symbol=SQ_ServerEntMulti_int1_str1_0x140d24150 status=cleaned name=SQ_ServerEntMulti_int1_str1_0x140d24150 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_int1_str1_0x140d24150(SQVM_SEM* vm)
{
    return SQEnt_IntStrCallBinding(vm, SQEnt_IntStrCall_140B4F6C0);
}

// @decomp va=0x140d12d30 symbol=SQ_ServerEntMulti_str1_flt1_0x140d12d30 status=cleaned name=SQ_ServerEntMulti_str1_flt1_0x140d12d30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str1_flt1_0x140d12d30(SQVM_SEM* vm)
{
    return SQEnt_StrFloatCallBinding(vm, SQEnt_StrFloatCall_140D0C420);
}

// @decomp va=0x140d12e40 symbol=SQ_ServerEntMulti_str1_flt1_0x140d12e40 status=cleaned name=SQ_ServerEntMulti_str1_flt1_0x140d12e40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str1_flt1_0x140d12e40(SQVM_SEM* vm)
{
    return SQEnt_StrFloatCallBinding(vm, SQEnt_StrFloatCall_140D0C320);
}

// @decomp va=0x140e6c120 symbol=SQ_ServerEntMulti_str1_flt1_0x140e6c120 status=cleaned name=SQ_ServerEntMulti_str1_flt1_0x140e6c120 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str1_flt1_0x140e6c120(SQVM_SEM* vm)
{
    return SQEnt_StrFloatCallBinding(vm, SQEnt_StrFloatCall_140DD9D00);
}

// @decomp va=0x140e6c230 symbol=SQ_ServerEntMulti_str1_flt1_0x140e6c230 status=cleaned name=SQ_ServerEntMulti_str1_flt1_0x140e6c230 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str1_flt1_0x140e6c230(SQVM_SEM* vm)
{
    return SQEnt_StrFloatCallBinding(vm, SQEnt_StrFloatCall_140DD9BD0);
}

// @decomp va=0x140d12db0 symbol=SQ_ServerEntMulti_str1_flt2_0x140d12db0 status=cleaned name=SQ_ServerEntMulti_str1_flt2_0x140d12db0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str1_flt2_0x140d12db0(SQVM_SEM* vm)
{
    return SQEnt_StrFloat2CallBinding(vm, SQEnt_StrFloat2Call_140D0C390);
}

// @decomp va=0x140e6c1a0 symbol=SQ_ServerEntMulti_str1_flt2_0x140e6c1a0 status=cleaned name=SQ_ServerEntMulti_str1_flt2_0x140e6c1a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str1_flt2_0x140e6c1a0(SQVM_SEM* vm)
{
    return SQEnt_StrFloat2CallBinding(vm, SQEnt_StrFloat2Call_140DD9C60);
}

// @decomp va=0x140d12ec0 symbol=SQ_ServerEntMulti_str1_int1_0x140d12ec0 status=cleaned name=SQ_ServerEntMulti_str1_int1_0x140d12ec0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str1_int1_0x140d12ec0(SQVM_SEM* vm)
{
    return SQEnt_StrIntCallBinding(vm, SQEnt_StrIntCall_140D0C2B0);
}

// @decomp va=0x140e6c2b0 symbol=SQ_ServerEntMulti_str1_int1_0x140e6c2b0 status=cleaned name=SQ_ServerEntMulti_str1_int1_0x140e6c2b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str1_int1_0x140e6c2b0(SQVM_SEM* vm)
{
    return SQEnt_StrIntCallBinding(vm, SQEnt_StrIntCall_140DD9B40);
}

// @decomp va=0x140d12f40 symbol=SQ_ServerEntMulti_str1_bool1_0x140d12f40 status=cleaned name=SQ_ServerEntMulti_str1_bool1_0x140d12f40 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str1_bool1_0x140d12f40(SQVM_SEM* vm)
{
    return SQEnt_StrBoolCallBinding(vm, SQEnt_StrBoolCall_140D0C200);
}

// @decomp va=0x140e6c330 symbol=SQ_ServerEntMulti_str1_bool1_0x140e6c330 status=cleaned name=SQ_ServerEntMulti_str1_bool1_0x140e6c330 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str1_bool1_0x140e6c330(SQVM_SEM* vm)
{
    return SQEnt_StrBoolCallBinding(vm, SQEnt_StrBoolCall_140DD9A70);
}

// @decomp va=0x140d1cf80 symbol=SQ_ServerEntMulti_str2_0x140d1cf80 status=cleaned name=SQ_ServerEntMulti_str2_0x140d1cf80 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str2_0x140d1cf80(SQVM_SEM* vm)
{
    return SQEnt_Str2CallBinding(vm, SQEnt_Str2Call_140CE81E0);
}

// @decomp va=0x140d86ac0 symbol=SQ_ServerEntMulti_str2_0x140d86ac0 status=cleaned name=SQ_ServerEntMulti_str2_0x140d86ac0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_str2_0x140d86ac0(SQVM_SEM* vm)
{
    return SQEnt_Str2CallBinding(vm, SQEnt_Str2Call_140D6E4C0);
}

// @decomp va=0x140c884e0 symbol=SQ_ServerEntMulti_vec2_0x140c884e0 status=cleaned name=SQ_ServerEntMulti_vec2_0x140c884e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_vec2_0x140c884e0(SQVM_SEM* vm)
{
    return SQEnt_Vec2CallBinding(vm, SQEnt_Vec2Call_140C23530);
}

// @decomp va=0x140d1bec0 symbol=SQ_ServerEntMulti_vec2_0x140d1bec0 status=cleaned name=SQ_ServerEntMulti_vec2_0x140d1bec0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_vec2_0x140d1bec0(SQVM_SEM* vm)
{
    return SQEnt_Vec2CallBinding(vm, SQEnt_Vec2Call_140D05E20);
}

// @decomp va=0x140d1bf20 symbol=SQ_ServerEntMulti_vec2_0x140d1bf20 status=cleaned name=SQ_ServerEntMulti_vec2_0x140d1bf20 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_vec2_0x140d1bf20(SQVM_SEM* vm)
{
    return SQEnt_Vec2CallBinding(vm, SQEnt_Vec2Call_140D05DB0);
}

// @decomp va=0x140d24c10 symbol=SQ_ServerEntMulti_vec2_0x140d24c10 status=cleaned name=SQ_ServerEntMulti_vec2_0x140d24c10 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_vec2_0x140d24c10(SQVM_SEM* vm)
{
    return SQEnt_Vec2CallBinding(vm, SQEnt_Vec2Call_140CBDDE0);
}

// @decomp va=0x140c883c0 symbol=SQ_ServerEntMulti_vec1_flt1_0x140c883c0 status=cleaned name=SQ_ServerEntMulti_vec1_flt1_0x140c883c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_vec1_flt1_0x140c883c0(SQVM_SEM* vm)
{
    return SQEnt_VecFloatCallBinding(vm, SQEnt_VecFloatCall_140C23CA0);
}

// @decomp va=0x140d86d30 symbol=SQ_ServerEntMulti_vec1_flt1_0x140d86d30 status=cleaned name=SQ_ServerEntMulti_vec1_flt1_0x140d86d30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_vec1_flt1_0x140d86d30(SQVM_SEM* vm)
{
    return SQEnt_VecFloatCallBinding(vm, SQEnt_VecFloatCall_140D52520);
}

// @decomp va=0x140e6a4b0 symbol=SQ_ServerEntMulti_vec1_flt1_0x140e6a4b0 status=cleaned name=SQ_ServerEntMulti_vec1_flt1_0x140e6a4b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_vec1_flt1_0x140e6a4b0(SQVM_SEM* vm)
{
    return SQEnt_VecFloatCallBinding(vm, SQEnt_VecFloatCall_140BFE760);
}

// @decomp va=0x140c88430 symbol=SQ_ServerEntMulti_vec1_flt3_0x140c88430 status=cleaned name=SQ_ServerEntMulti_vec1_flt3_0x140c88430 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_vec1_flt3_0x140c88430(SQVM_SEM* vm)
{
    return SQEnt_VecFloat3CallBinding(vm, SQEnt_VecFloat3Call_140C23810);
}

// @decomp va=0x140c88540 symbol=SQ_ServerEntMulti_vec1_flt3_0x140c88540 status=cleaned name=SQ_ServerEntMulti_vec1_flt3_0x140c88540 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_vec1_flt3_0x140c88540(SQVM_SEM* vm)
{
    return SQEnt_VecFloat3CallBinding(vm, SQEnt_VecFloat3Call_140C23150);
}

// @decomp va=0x140c885f0 symbol=SQ_ServerEntMulti_vec1_flt3_0x140c885f0 status=cleaned name=SQ_ServerEntMulti_vec1_flt3_0x140c885f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_vec1_flt3_0x140c885f0(SQVM_SEM* vm)
{
    return SQEnt_VecFloat3CallBinding(vm, SQEnt_VecFloat3Call_140C22D50);
}

// @decomp va=0x140e76150 symbol=SQ_ServerEntMulti_vec1_flt3_0x140e76150 status=cleaned name=SQ_ServerEntMulti_vec1_flt3_0x140e76150 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_vec1_flt3_0x140e76150(SQVM_SEM* vm)
{
    return SQEnt_VecFloat3CallBinding(vm, SQEnt_VecFloat3Call_140DB9B90);
}

// @decomp va=0x140c82500 symbol=SQ_ServerEntMulti_gstr1_bool1_0x140c82500 status=cleaned name=SQ_ServerEntMulti_gstr1_bool1_0x140c82500 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_gstr1_bool1_0x140c82500(SQVM_SEM* vm)
{
    return SQWorld_StrBoolCallBinding(vm, SQWorld_StrBoolCall_140C67E40);
}

// @decomp va=0x140c8a1a0 symbol=SQ_ServerEntMulti_gstr1_bool1_0x140c8a1a0 status=cleaned name=SQ_ServerEntMulti_gstr1_bool1_0x140c8a1a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_gstr1_bool1_0x140c8a1a0(SQVM_SEM* vm)
{
    return SQWorld_StrBoolCallBinding(vm, SQWorld_StrBoolCall_140C19900);
}

// @decomp va=0x140c825c0 symbol=SQ_ServerEntMulti_gstr1_int1_0x140c825c0 status=cleaned name=SQ_ServerEntMulti_gstr1_int1_0x140c825c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_gstr1_int1_0x140c825c0(SQVM_SEM* vm)
{
    return SQWorld_StrIntCallBinding(vm, SQWorld_StrIntCall_140C67C40);
}

// @decomp va=0x140c85210 symbol=SQ_ServerEntMulti_gstr1_int1_0x140c85210 status=cleaned name=SQ_ServerEntMulti_gstr1_int1_0x140c85210 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_gstr1_int1_0x140c85210(SQVM_SEM* vm)
{
    return SQWorld_StrIntCallBinding(vm, SQWorld_StrIntCall_140C46D80);
}

// @decomp va=0x140c82550 symbol=SQ_ServerEntMulti_gstr1_flt1_0x140c82550 status=cleaned name=SQ_ServerEntMulti_gstr1_flt1_0x140c82550 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_gstr1_flt1_0x140c82550(SQVM_SEM* vm)
{
    return SQWorld_StrFloatCallBinding(vm, SQWorld_StrFloatCall_140C67D40);
}

// @decomp va=0x140c89f30 symbol=SQ_ServerEntMulti_gstr1_flt1_0x140c89f30 status=cleaned name=SQ_ServerEntMulti_gstr1_flt1_0x140c89f30 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_ServerEntMulti_gstr1_flt1_0x140c89f30(SQVM_SEM* vm)
{
    return SQWorld_StrFloatCallBinding(vm, SQWorld_StrFloatCall_140C19980);
}
