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

u8 sq_getentity_1410586E0(SQVM_CES* vm, void** outEnt);
void* sq_castentity_CES(SQVM_CES* vm, SQObject_CES* slot, void* typeDesc);
void SQ_ReportError_141055B50(void* pHandler, SQVM_CES* vm);

void Ent_Action_1401B3280(void* ent);
void Ent_Action_1404FE494(void* ent);
void Ent_Action_1405A9300(void* ent);
void Ent_Action_1405A9310(void* ent);
void Ent_Action_1405A9370(void* ent);
void Ent_Action_1405A93A0(void* ent);
void Ent_Action_1405A9430(void* ent);
void Ent_Action_1405A9450(void* ent);
void Ent_Action_1405A9B50(void* ent);
void Ent_Action_1405E2EE0(void* ent);
void Ent_Action_1405F54C0(void* ent);
void Ent_Action_1405F5520(void* ent);
void Ent_Action_140617CD0(void* ent);
void Ent_Action_140617D60(void* ent);
void Ent_Action_140619C60(void* ent);
void Ent_Action_140619E30(void* ent);
void Ent_Action_140619E50(void* ent);
void Ent_Action_140619E60(void* ent);
void Ent_Action_1406239B0(void* ent);
void Ent_Action_140623A10(void* ent);
void Ent_Action_140624C50(void* ent);
void Ent_Action_140624CB0(void* ent);
void Ent_Action_140624CE0(void* ent);
void Ent_Action_140624D10(void* ent);
void Ent_Action_140624D40(void* ent);
void Ent_Action_140624DA0(void* ent);
void Ent_Action_140625460(void* ent);
void Ent_Action_140625540(void* ent);
void Ent_Action_140633650(void* ent);
void Ent_Action_14067B3E0(void* ent);
void Ent_Action_14067B3F0(void* ent);
void Ent_Action_14067B480(void* ent);
void Ent_Action_14067B490(void* ent);
void Ent_Action_14067B4B0(void* ent);
void Ent_Action_14067B4C0(void* ent);
void Ent_Action_14067B7C0(void* ent);
void Ent_Action_14067B7E0(void* ent);
void Ent_Action_14067E5F0(void* ent);
void Ent_Action_14067E610(void* ent);
void Ent_Action_140682630(void* ent);
void Ent_Action_140683C70(void* ent);
void Ent_Action_140686460(void* ent);
void Ent_Action_140693BF0(void* ent);
void Ent_Action_140693C10(void* ent);
void Ent_Action_1407C31C0(void* ent);
void Ent_Action_1407C3A50(void* ent);
void Ent_Action_1407CE550(void* ent);
void Ent_Action_1407D0AA0(void* ent);
void Ent_Action_1407D0B80(void* ent);
void Ent_Action_1407D0D00(void* ent);
void Ent_Action_1407D0D60(void* ent);
void Ent_Action_1407D1870(void* ent);
void Ent_Action_1407D18B0(void* ent);
void Ent_Action_1407D1EE0(void* ent);
void Ent_Action_1407D1F10(void* ent);
void Ent_Action_1407D1F40(void* ent);
void Ent_Action_1407D25F0(void* ent);
void Ent_Action_1407D2680(void* ent);
void Ent_Action_1407D26C0(void* ent);
void Ent_Action_1407D26F0(void* ent);
void Ent_Action_1407D2730(void* ent);
void Ent_Action_1407D2760(void* ent);
void Ent_Action_1407D27A0(void* ent);
void Ent_Action_1407D27D0(void* ent);
void Ent_Action_1407D2810(void* ent);
void Ent_Action_1407D2840(void* ent);
void Ent_Action_1407D9AD0(void* ent);
void Ent_Action_1407DA5D0(void* ent);
void Ent_Action_1407DBC90(void* ent);
void Ent_Action_1407DBCA0(void* ent);
void Ent_Action_1407DCA00(void* ent);
void Ent_Action_1407DF5B0(void* ent);
void Ent_Action_1407E18E0(void* ent);
void Ent_Action_140868350(void* ent);
void Ent_Action_140868F80(void* ent);
void Ent_Action_140869060(void* ent);
void Ent_Action_140869390(void* ent);
void Ent_Action_1408693A0(void* ent);
void Ent_Action_1408693E0(void* ent);
void Ent_Action_140869400(void* ent);
void Ent_Action_14086AFA0(void* ent);
void Ent_Action_14086AFF0(void* ent);
void Ent_Action_1408711A0(void* ent);
void Ent_Action_14087A7F0(void* ent);
void Ent_Action_14087A870(void* ent);
void Ent_Action_14088FEC0(void* ent);
void Ent_Action_1408B0C40(void* ent);
void Ent_SetFloat_1405E2F00(void* ent, f32 val);
void Ent_SetFloat_1405FAD00(void* ent, f32 val);
void Ent_SetFloat_140617AE0(void* ent, f32 val);
void Ent_SetFloat_140619CB0(void* ent, f32 val);
void Ent_SetFloat_140619CC0(void* ent, f32 val);
void Ent_SetFloat_140619DB0(void* ent, f32 val);
void Ent_SetFloat_140619DD0(void* ent, f32 val);
void Ent_SetFloat_140619DE0(void* ent, f32 val);
void Ent_SetFloat_140630910(void* ent, f32 val);
void Ent_SetFloat_1406825F0(void* ent, f32 val);
void Ent_SetFloat_14068F8C0(void* ent, f32 val);
void Ent_SetFloat_14068F8D0(void* ent, f32 val);
void Ent_SetFloat_1406D72E0(void* ent, f32 val);
void Ent_SetFloat_1406DE000(void* ent, f32 val);
void Ent_SetFloat_1406DE0D0(void* ent, f32 val);
void Ent_SetFloat_1406DE100(void* ent, f32 val);
void Ent_SetFloat_1406DE130(void* ent, f32 val);
void Ent_SetFloat_1406DE1A0(void* ent, f32 val);
void Ent_SetFloat_1406DE1D0(void* ent, f32 val);
void Ent_SetFloat_1406DE230(void* ent, f32 val);
void Ent_SetFloat_1407C3C50(void* ent, f32 val);
void Ent_SetFloat_1407C9180(void* ent, f32 val);
void Ent_SetFloat_1407C9190(void* ent, f32 val);
void Ent_SetFloat_1407CE500(void* ent, f32 val);
void Ent_SetFloat_1407D47F0(void* ent, f32 val);
void Ent_SetFloat_1407D4810(void* ent, f32 val);
void Ent_SetFloat_1407D4850(void* ent, f32 val);
void Ent_SetFloat_1407D55A0(void* ent, f32 val);
void Ent_SetFloat_1407D5600(void* ent, f32 val);
void Ent_SetFloat_1407D5660(void* ent, f32 val);
void Ent_SetFloat_1407D56A0(void* ent, f32 val);
void Ent_SetFloat_1407D9A70(void* ent, f32 val);
void Ent_SetFloat_1407DBC80(void* ent, f32 val);
void Ent_SetFloat_140864750(void* ent, f32 val);
void Ent_SetFloat_140869120(void* ent, f32 val);
void Ent_SetFloat_140869170(void* ent, f32 val);
void Ent_SetFloat_1408691C0(void* ent, f32 val);
void Ent_SetFloat_14086AF80(void* ent, f32 val);
void Ent_SetFloat_14086AF90(void* ent, f32 val);
void Ent_SetFloat_140871370(void* ent, f32 val);
void Ent_SetFloat_140871390(void* ent, f32 val);
void Ent_SetFloat_14087ABC0(void* ent, f32 val);
void Ent_SetFloat_14087ACF0(void* ent, f32 val);
void Ent_SetInt_1401B3280(void* ent, s32 val);
void Ent_SetInt_140229230(void* ent, s32 val);
void Ent_SetInt_1405B90C0(void* ent, s32 val);
void Ent_SetInt_1405F9DE0(void* ent, s32 val);
void Ent_SetInt_1405F9ED0(void* ent, s32 val);
void Ent_SetInt_1406166B0(void* ent, s32 val);
void Ent_SetInt_140616720(void* ent, s32 val);
void Ent_SetInt_140619CD0(void* ent, s32 val);
void Ent_SetInt_140630960(void* ent, s32 val);
void Ent_SetInt_14067B420(void* ent, s32 val);
void Ent_SetInt_1406D7310(void* ent, s32 val);
void Ent_SetInt_1406DE4B0(void* ent, s32 val);
void Ent_SetInt_1406DE4E0(void* ent, s32 val);
void Ent_SetInt_1406E45C0(void* ent, s32 val);
void Ent_SetInt_1407D4740(void* ent, s32 val);
void Ent_SetInt_1407D4770(void* ent, s32 val);
void Ent_SetInt_1407D47C0(void* ent, s32 val);
void Ent_SetInt_1407D4880(void* ent, s32 val);
void Ent_SetInt_1407D5150(void* ent, s32 val);
void Ent_SetInt_1407D56E0(void* ent, s32 val);
void Ent_SetInt_1407D5720(void* ent, s32 val);
void Ent_SetInt_1407D5760(void* ent, s32 val);
void Ent_SetInt_1407DA5E0(void* ent, s32 val);
void Ent_SetInt_1407DAC50(void* ent, s32 val);
void Ent_SetInt_1407DBC30(void* ent, s32 val);
void Ent_SetInt_1407DBC70(void* ent, s32 val);
void Ent_SetInt_1407DBCB0(void* ent, s32 val);
void Ent_SetInt_140868280(void* ent, s32 val);
void Ent_SetInt_140869360(void* ent, s32 val);
void Ent_SetInt_14087AA20(void* ent, s32 val);
void Ent_SetInt_14087AA40(void* ent, s32 val);
void Ent_SetInt_14087ABE0(void* ent, s32 val);
void Ent_SetInt_1408839D0(void* ent, s32 val);
void Ent_SetInt_140884C90(void* ent, s32 val);
void Ent_SetBool_1405E2C90(void* ent, bool val);
void Ent_SetBool_1405F9F00(void* ent, bool val);
void Ent_SetBool_140616790(void* ent, bool val);
void Ent_SetBool_140623A30(void* ent, bool val);
void Ent_SetBool_1406309B0(void* ent, bool val);
void Ent_SetBool_14067B4D0(void* ent, bool val);
void Ent_SetBool_1406DE200(void* ent, bool val);
void Ent_SetBool_1406DE260(void* ent, bool val);
void Ent_SetBool_1406DE2C0(void* ent, bool val);
void Ent_SetBool_1406E4570(void* ent, bool val);
void Ent_SetBool_1406E4610(void* ent, bool val);
void Ent_SetBool_1407C31B0(void* ent, bool val);
void Ent_SetBool_1407C3300(void* ent, bool val);
void Ent_SetBool_1407D4C00(void* ent, bool val);
void Ent_SetBool_1407D4DB0(void* ent, bool val);
void Ent_SetBool_1407D5210(void* ent, bool val);
void Ent_SetBool_1407D9D00(void* ent, bool val);
void Ent_SetBool_1407D9F10(void* ent, bool val);
void Ent_SetBool_1407DB680(void* ent, bool val);
void Ent_SetBool_1407DB6A0(void* ent, bool val);
void Ent_SetBool_1407DB6C0(void* ent, bool val);
void Ent_SetBool_1407E1910(void* ent, bool val);
void Ent_SetBool_14085E880(void* ent, bool val);
void Ent_SetBool_14085E8A0(void* ent, bool val);
void Ent_SetBool_140864740(void* ent, bool val);
void Ent_SetBool_1408647A0(void* ent, bool val);
void Ent_SetBool_1408686E0(void* ent, bool val);
void Ent_SetBool_140869090(void* ent, bool val);
void Ent_SetBool_140871030(void* ent, bool val);
void Ent_SetBool_14087AA10(void* ent, bool val);
void Ent_SetBool_140890940(void* ent, bool val);
void Ent_SetBool_140890960(void* ent, bool val);
s32 Ent_VMCall_1406093E0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_140611820(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1406D7250(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1406D99C0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407C73E0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407C7720(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407C7B10(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407C7F30(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407C8230(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407CF2B0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407D03E0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407D0590(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407D99A0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407DA2A0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407DA370(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407DC700(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407DC770(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407DC890(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1407DC990(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_140859150(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_14085F3B0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_14085F780(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_140867DE0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_14086B8D0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_14086B8E0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_140883AF0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_140883BE0(void* ent, SQVM_CES* vm);
s32 Ent_VMCall_1408B0B20(void* ent, SQVM_CES* vm);
void Ent_SetEnt_CES(void* ent, void* other);
void Ent_SetVec_1406247D0(void* ent, const Vector* v);
void Ent_SetVec_140624850(void* ent, const Vector* v);
void Ent_SetVec_1406249F0(void* ent, const Vector* v);
void Ent_SetVec_140624A70(void* ent, const Vector* v);
void Ent_SetVec_140624AF0(void* ent, const Vector* v);
void Ent_SetVec_140624BA0(void* ent, const Vector* v);
void Ent_SetVec_140630880(void* ent, const Vector* v);
void Ent_SetVec_1406DE030(void* ent, const Vector* v);
void Ent_SetVec_1406DE070(void* ent, const Vector* v);
void Ent_SetVec_1406DE510(void* ent, const Vector* v);
void Ent_SetVec_1407DF5F0(void* ent, const Vector* v);
void Ent_SetVec_1407DF600(void* ent, const Vector* v);
void Ent_SetVec_1408688E0(void* ent, const Vector* v);
void Ent_SetVec_140868CA0(void* ent, const Vector* v);
void Ent_SetStr_1405E2CB0(void* ent, const char* s);
void Ent_SetStr_1405F9E40(void* ent, const char* s);
void Ent_SetStr_1405FA180(void* ent, const char* s);
void Ent_SetStr_14067B3C0(void* ent, const char* s);
void Ent_SetStr_1407C3380(void* ent, const char* s);
void Ent_SetStr_1407C33B0(void* ent, const char* s);
void Ent_SetStr_1407C3500(void* ent, const char* s);
void Ent_SetStr_1407D6020(void* ent, const char* s);
void Ent_SetStr_1407D60D0(void* ent, const char* s);
void Ent_SetStr_1407D6180(void* ent, const char* s);
void Ent_SetStr_1407DB560(void* ent, const char* s);
void Ent_SetFloat2_1405FC610(void* ent, f32 a, f32 b);
void Ent_SetFloat2_1406335E0(void* ent, f32 a, f32 b);
void Ent_SetFloat2_140633660(void* ent, f32 a, f32 b);
void Ent_SetFloat2_140683E20(void* ent, f32 a, f32 b);
void Ent_SetFloat2_1406E45F0(void* ent, f32 a, f32 b);
void Ent_SetFloat2_1407D1EB0(void* ent, f32 a, f32 b);
void Ent_SetVecFloat3_14088FF10(void* ent, const Vector* v, f32 a, f32 b, f32 c);
void Ent_SetVecFloat3_140890140(void* ent, const Vector* v, f32 a, f32 b, f32 c);
void Ent_SetVecFloat3_1408904C0(void* ent, const Vector* v, f32 a, f32 b, f32 c);
}

static FORCEINLINE s32 SQ_CheckErr_CES(SQVM_CES* vm, s32 retCount)
{
    SQSharedState_CES* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQ_ReportError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQ_CheckErrDyn_CES(SQVM_CES* vm, s32 retCount)
{
    SQSharedState_CES* shared = vm->m_pShared;
    if (shared->m_bHasError != 0)
    {
        SQ_ReportError_141055B50(shared->m_pErrorHandler, vm);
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

template<class Callback>
static FORCEINLINE s32 Ent_VMCallBinding(SQVM_CES* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 ret = callback(ent, vm);
    return SQ_CheckErrDyn_CES(vm, ret);
}

template<class Callback>
static FORCEINLINE s32 Ent_ActionBinding(SQVM_CES* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    callback(ent);
    return SQ_CheckErr_CES(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Ent_SetIntBinding(SQVM_CES* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 val = SQ_ArgToInt_CES(&vm->m_pStackBase[1]);
    callback(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Ent_SetFloatBinding(SQVM_CES* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    f32 val = SQ_ArgToFloat_CES(&vm->m_pStackBase[1]);
    callback(ent, val);
    return SQ_CheckErr_CES(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Ent_SetFloat2Binding(SQVM_CES* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CES* stack = vm->m_pStackBase;
    f32 b = SQ_ArgToFloat_CES(&stack[2]);
    f32 a = SQ_ArgToFloat_CES(&stack[1]);
    callback(ent, a, b);
    return SQ_CheckErr_CES(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Ent_SetBoolBinding(SQVM_CES* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    callback(ent, vm->m_pStackBase[1].m_nInt != 0);
    return SQ_CheckErr_CES(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Ent_SetVecBinding(SQVM_CES* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    callback(ent, (const Vector*)&vm->m_pStackBase[1].m_flVecX);
    return SQ_CheckErr_CES(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Ent_SetStrBinding(SQVM_CES* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    callback(ent, vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CES(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Ent_SetVecFloat3Binding(SQVM_CES* vm, Callback callback)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    SQObject_CES* stack = vm->m_pStackBase;
    f32 c = SQ_ArgToFloat_CES(&stack[4]);
    f32 b = SQ_ArgToFloat_CES(&stack[3]);
    f32 a = SQ_ArgToFloat_CES(&stack[2]);
    callback(ent, (const Vector*)&stack[1].m_flVecX, a, b, c);
    return SQ_CheckErr_CES(vm, 0);
}

extern "C" {

// @decomp va=0x140699290 symbol=SQ_ClientEnt_vm_call_699290 status=cleaned name=sub_140699290 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699290(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407C7F30);
}

// @decomp va=0x1406992e0 symbol=SQ_ClientEnt_vm_call_6992e0 status=cleaned name=sub_1406992e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_6992e0(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407C7B10);
}

// @decomp va=0x140699330 symbol=SQ_ClientEnt_vm_call_699330 status=cleaned name=sub_140699330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699330(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407C8230);
}

// @decomp va=0x140699380 symbol=SQ_ClientEnt_vm_call_699380 status=cleaned name=sub_140699380 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699380(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407C7720);
}

// @decomp va=0x1406994b0 symbol=SQ_ClientEnt_vm_call_6994b0 status=cleaned name=sub_1406994b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_6994b0(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407C73E0);
}

// @decomp va=0x1406998c0 symbol=SQ_ClientEnt_vm_call_6998c0 status=cleaned name=sub_1406998c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_6998c0(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407CF2B0);
}

// @decomp va=0x140699910 symbol=SQ_ClientEnt_vm_call_699910 status=cleaned name=sub_140699910 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699910(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407D03E0);
}

// @decomp va=0x140699a00 symbol=SQ_ClientEnt_vm_call_699a00 status=cleaned name=sub_140699a00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699a00(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407D0590);
}

// @decomp va=0x140699b60 symbol=SQ_ClientEnt_vm_call_699b60 status=cleaned name=sub_140699b60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699b60(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1406093E0);
}

// @decomp va=0x140699d00 symbol=SQ_ClientEnt_vm_call_699d00 status=cleaned name=sub_140699d00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699d00(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407DA2A0);
}

// @decomp va=0x140699d50 symbol=SQ_ClientEnt_vm_call_699d50 status=cleaned name=sub_140699d50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699d50(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407DA370);
}

// @decomp va=0x140699f90 symbol=SQ_ClientEnt_vm_call_699f90 status=cleaned name=sub_140699f90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_699f90(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407D99A0);
}

// @decomp va=0x14069a5c0 symbol=SQ_ClientEnt_vm_call_69a5c0 status=cleaned name=sub_14069a5c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69a5c0(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407DC700);
}

// @decomp va=0x14069a610 symbol=SQ_ClientEnt_vm_call_69a610 status=cleaned name=sub_14069a610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69a610(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407DC770);
}

// @decomp va=0x14069a660 symbol=SQ_ClientEnt_vm_call_69a660 status=cleaned name=sub_14069a660 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69a660(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407DC890);
}

// @decomp va=0x14069a6b0 symbol=SQ_ClientEnt_vm_call_69a6b0 status=cleaned name=sub_14069a6b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69a6b0(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1407DC990);
}

// @decomp va=0x14069a700 symbol=SQ_ClientEnt_vm_call_69a700 status=cleaned name=sub_14069a700 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69a700(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_140611820);
}

// @decomp va=0x14069bac0 symbol=SQ_ClientEnt_vm_call_69bac0 status=cleaned name=sub_14069bac0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69bac0(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_14085F3B0);
}

// @decomp va=0x14069bb10 symbol=SQ_ClientEnt_vm_call_69bb10 status=cleaned name=sub_14069bb10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69bb10(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_14085F780);
}

// @decomp va=0x14069bd50 symbol=SQ_ClientEnt_vm_call_69bd50 status=cleaned name=sub_14069bd50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69bd50(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_140859150);
}

// @decomp va=0x14069be40 symbol=SQ_ClientEnt_vm_call_69be40 status=cleaned name=sub_14069be40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69be40(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_140867DE0);
}

// @decomp va=0x14069c150 symbol=SQ_ClientEnt_vm_call_69c150 status=cleaned name=sub_14069c150 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69c150(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_14086B8D0);
}

// @decomp va=0x14069c1a0 symbol=SQ_ClientEnt_vm_call_69c1a0 status=cleaned name=sub_14069c1a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69c1a0(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_14086B8E0);
}

// @decomp va=0x14069c410 symbol=SQ_ClientEnt_vm_call_69c410 status=cleaned name=sub_14069c410 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69c410(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_140883AF0);
}

// @decomp va=0x14069c460 symbol=SQ_ClientEnt_vm_call_69c460 status=cleaned name=sub_14069c460 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_69c460(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_140883BE0);
}

// @decomp va=0x14069c650 symbol=SQ_ClientEnt_void0_69c650 status=cleaned name=sub_14069c650 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69c650(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140693C10);
}

// @decomp va=0x14069c6a0 symbol=SQ_ClientEnt_void0_69c6a0 status=cleaned name=sub_14069c6a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69c6a0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140693BF0);
}

// @decomp va=0x14069c850 symbol=SQ_ClientEnt_void_int1_69c850 status=cleaned name=sub_14069c850 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_69c850(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_140884C90);
}

// @decomp va=0x14069cb10 symbol=SQ_ClientEnt_void_int1_69cb10 status=cleaned name=sub_14069cb10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_69cb10(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1408839D0);
}

// @decomp va=0x14069ccb0 symbol=SQ_ClientEnt_void_int1_69ccb0 status=cleaned name=sub_14069ccb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_69ccb0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1405B90C0);
}

// @decomp va=0x14069d150 symbol=SQ_ClientEnt_void_flt1_69d150 status=cleaned name=sub_14069d150 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_69d150(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_14068F8D0);
}

// @decomp va=0x14069d1c0 symbol=SQ_ClientEnt_void_flt1_69d1c0 status=cleaned name=sub_14069d1c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_69d1c0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_14068F8C0);
}

// @decomp va=0x14069d6b0 symbol=SQ_ClientEnt_void_flt1_69d6b0 status=cleaned name=sub_14069d6b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_69d6b0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140871390);
}

// @decomp va=0x14069d720 symbol=SQ_ClientEnt_void_flt1_69d720 status=cleaned name=sub_14069d720 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_69d720(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140871370);
}

// @decomp va=0x14069dc80 symbol=SQ_ClientEnt_void_flt2_69dc80 status=cleaned name=sub_14069dc80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_69dc80(SQVM_CES* vm)
{
    return Ent_SetFloat2Binding(vm, Ent_SetFloat2_140683E20);
}

// @decomp va=0x14069dd80 symbol=SQ_ClientEnt_void0_69dd80 status=cleaned name=sub_14069dd80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69dd80(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140683C70);
}

// @decomp va=0x14069ec10 symbol=SQ_ClientEnt_void0_69ec10 status=cleaned name=sub_14069ec10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69ec10(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1404FE494);
}

// @decomp va=0x14069f890 symbol=SQ_ClientEnt_void_bool1_69f890 status=cleaned name=sub_14069f890 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_69f890(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1408647A0);
}

// @decomp va=0x14069f960 symbol=SQ_ClientEnt_void_flt1_69f960 status=cleaned name=sub_14069f960 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_69f960(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140864750);
}

// @decomp va=0x14069f9d0 symbol=SQ_ClientEnt_void_bool1_69f9d0 status=cleaned name=sub_14069f9d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_69f9d0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_140864740);
}

// @decomp va=0x14069fa30 symbol=SQ_ClientEnt_void0_69fa30 status=cleaned name=sub_14069fa30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69fa30(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14067E610);
}

// @decomp va=0x14069fa80 symbol=SQ_ClientEnt_void0_69fa80 status=cleaned name=sub_14069fa80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69fa80(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14067E5F0);
}

// @decomp va=0x14069fb40 symbol=SQ_ClientEnt_void0_69fb40 status=cleaned name=sub_14069fb40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69fb40(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14086AFF0);
}

// @decomp va=0x14069fb90 symbol=SQ_ClientEnt_void0_69fb90 status=cleaned name=sub_14069fb90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_69fb90(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14086AFA0);
}

// @decomp va=0x1406a05d0 symbol=SQ_ClientEnt_void0_6a05d0 status=cleaned name=sub_1406a05d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a05d0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140869400);
}

// @decomp va=0x1406a0620 symbol=SQ_ClientEnt_void0_6a0620 status=cleaned name=sub_1406a0620 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a0620(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1408693E0);
}

// @decomp va=0x1406a09c0 symbol=SQ_ClientEnt_void_flt1_6a09c0 status=cleaned name=sub_1406a09c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a09c0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1408691C0);
}

// @decomp va=0x1406a0a30 symbol=SQ_ClientEnt_void_flt1_6a0a30 status=cleaned name=sub_1406a0a30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a0a30(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140869170);
}

// @decomp va=0x1406a0aa0 symbol=SQ_ClientEnt_void_flt1_6a0aa0 status=cleaned name=sub_1406a0aa0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a0aa0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140869120);
}

// @decomp va=0x1406a0bc0 symbol=SQ_ClientEnt_void_bool1_6a0bc0 status=cleaned name=sub_1406a0bc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a0bc0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_140869090);
}

// @decomp va=0x1406a0c20 symbol=SQ_ClientEnt_void0_6a0c20 status=cleaned name=sub_1406a0c20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a0c20(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140869060);
}

// @decomp va=0x1406a0c70 symbol=SQ_ClientEnt_void0_6a0c70 status=cleaned name=sub_1406a0c70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a0c70(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140868F80);
}

// @decomp va=0x1406a0d90 symbol=SQ_ClientEnt_void_vec1_6a0d90 status=cleaned name=sub_1406a0d90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6a0d90(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_1408688E0);
}

// @decomp va=0x1406a0ec0 symbol=SQ_ClientEnt_void_vec1_6a0ec0 status=cleaned name=sub_1406a0ec0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6a0ec0(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_140868CA0);
}

// @decomp va=0x1406a10b0 symbol=SQ_ClientEnt_void0_6a10b0 status=cleaned name=sub_1406a10b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a10b0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1408693A0);
}

// @decomp va=0x1406a1100 symbol=SQ_ClientEnt_void0_6a1100 status=cleaned name=sub_1406a1100 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a1100(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140869390);
}

// @decomp va=0x1406a11b0 symbol=SQ_ClientEnt_void_bool1_6a11b0 status=cleaned name=sub_1406a11b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a11b0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_14085E8A0);
}

// @decomp va=0x1406a1270 symbol=SQ_ClientEnt_void_bool1_6a1270 status=cleaned name=sub_1406a1270 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a1270(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_14085E880);
}

// @decomp va=0x1406a1380 symbol=SQ_ClientEnt_void_int1_6a1380 status=cleaned name=sub_1406a1380 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a1380(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_140869360);
}

// @decomp va=0x1406a1450 symbol=SQ_ClientEnt_void_bool1_6a1450 status=cleaned name=sub_1406a1450 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a1450(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1408686E0);
}

// @decomp va=0x1406a15f0 symbol=SQ_ClientEnt_void0_6a15f0 status=cleaned name=sub_1406a15f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a15f0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140868350);
}

// @decomp va=0x1406a1640 symbol=SQ_ClientEnt_void_int1_6a1640 status=cleaned name=sub_1406a1640 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a1640(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_140868280);
}

// @decomp va=0x1406a19a0 symbol=SQ_ClientEnt_void0_6a19a0 status=cleaned name=sub_1406a19a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a19a0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140686460);
}

// @decomp va=0x1406a19f0 symbol=SQ_ClientEnt_void0_6a19f0 status=cleaned name=sub_1406a19f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a19f0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1408711A0);
}

// @decomp va=0x1406a1c50 symbol=SQ_ClientEnt_void_bool1_6a1c50 status=cleaned name=sub_1406a1c50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a1c50(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_140871030);
}

// @decomp va=0x1406a2b00 symbol=SQ_ClientEnt_void0_6a2b00 status=cleaned name=sub_1406a2b00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2b00(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D1870);
}

// @decomp va=0x1406a2b50 symbol=SQ_ClientEnt_void0_6a2b50 status=cleaned name=sub_1406a2b50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2b50(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D18B0);
}

// @decomp va=0x1406a2ba0 symbol=SQ_ClientEnt_void0_6a2ba0 status=cleaned name=sub_1406a2ba0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2ba0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D0D60);
}

// @decomp va=0x1406a2bf0 symbol=SQ_ClientEnt_void0_6a2bf0 status=cleaned name=sub_1406a2bf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2bf0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D0D00);
}

// @decomp va=0x1406a2d00 symbol=SQ_ClientEnt_void0_6a2d00 status=cleaned name=sub_1406a2d00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2d00(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D0B80);
}

// @decomp va=0x1406a2da0 symbol=SQ_ClientEnt_void0_6a2da0 status=cleaned name=sub_1406a2da0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2da0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D0AA0);
}

// @decomp va=0x1406a2df0 symbol=SQ_ClientEnt_void0_6a2df0 status=cleaned name=sub_1406a2df0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2df0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14067B7E0);
}

// @decomp va=0x1406a2e40 symbol=SQ_ClientEnt_void0_6a2e40 status=cleaned name=sub_1406a2e40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a2e40(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14067B7C0);
}

// @decomp va=0x1406a2ff0 symbol=SQ_ClientEnt_void_flt1_6a2ff0 status=cleaned name=sub_1406a2ff0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a2ff0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_14086AF90);
}

// @decomp va=0x1406a3060 symbol=SQ_ClientEnt_void_flt1_6a3060 status=cleaned name=sub_1406a3060 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a3060(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_14086AF80);
}

// @decomp va=0x1406a3db0 symbol=SQ_ClientEnt_void0_6a3db0 status=cleaned name=sub_1406a3db0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a3db0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140682630);
}

// @decomp va=0x1406a3e80 symbol=SQ_ClientEnt_void_flt1_6a3e80 status=cleaned name=sub_1406a3e80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a3e80(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1406825F0);
}

// @decomp va=0x1406a5330 symbol=SQ_ClientEnt_void_int1_6a5330 status=cleaned name=sub_1406a5330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a5330(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_14067B420);
}

// @decomp va=0x1406a5460 symbol=SQ_ClientEnt_void_bool1_6a5460 status=cleaned name=sub_1406a5460 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a5460(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_14067B4D0);
}

// @decomp va=0x1406a54c0 symbol=SQ_ClientEnt_void0_6a54c0 status=cleaned name=sub_1406a54c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a54c0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14067B4C0);
}

// @decomp va=0x1406a5510 symbol=SQ_ClientEnt_void0_6a5510 status=cleaned name=sub_1406a5510 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a5510(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14067B4B0);
}

// @decomp va=0x1406a5670 symbol=SQ_ClientEnt_void0_6a5670 status=cleaned name=sub_1406a5670 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a5670(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14067B490);
}

// @decomp va=0x1406a56c0 symbol=SQ_ClientEnt_void0_6a56c0 status=cleaned name=sub_1406a56c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a56c0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14067B480);
}

// @decomp va=0x1406a5770 symbol=SQ_ClientEnt_void0_6a5770 status=cleaned name=sub_1406a5770 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a5770(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14067B3F0);
}

// @decomp va=0x1406a57c0 symbol=SQ_ClientEnt_void0_6a57c0 status=cleaned name=sub_1406a57c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a57c0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14067B3E0);
}

// @decomp va=0x1406a5810 symbol=SQ_ClientEnt_void_str1_6a5810 status=cleaned name=sub_1406a5810 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6a5810(SQVM_CES* vm)
{
    return Ent_SetStrBinding(vm, Ent_SetStr_14067B3C0);
}

// @decomp va=0x1406a61c0 symbol=SQ_ClientEnt_void_flt2_6a61c0 status=cleaned name=sub_1406a61c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_6a61c0(SQVM_CES* vm)
{
    return Ent_SetFloat2Binding(vm, Ent_SetFloat2_140633660);
}

// @decomp va=0x1406a6250 symbol=SQ_ClientEnt_void0_6a6250 status=cleaned name=sub_1406a6250 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a6250(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140633650);
}

// @decomp va=0x1406a62a0 symbol=SQ_ClientEnt_void_flt2_6a62a0 status=cleaned name=sub_1406a62a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_6a62a0(SQVM_CES* vm)
{
    return Ent_SetFloat2Binding(vm, Ent_SetFloat2_1406335E0);
}

// @decomp va=0x1406a6330 symbol=SQ_ClientEnt_void_bool1_6a6330 status=cleaned name=sub_1406a6330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a6330(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1406309B0);
}

// @decomp va=0x1406a6390 symbol=SQ_ClientEnt_void_int1_6a6390 status=cleaned name=sub_1406a6390 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a6390(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_140630960);
}

// @decomp va=0x1406a6400 symbol=SQ_ClientEnt_void_flt1_6a6400 status=cleaned name=sub_1406a6400 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a6400(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140630910);
}

// @decomp va=0x1406a6470 symbol=SQ_ClientEnt_void_vec1_6a6470 status=cleaned name=sub_1406a6470 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6a6470(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_140630880);
}

// @decomp va=0x1406a6d30 symbol=SQ_ClientEnt_void0_6a6d30 status=cleaned name=sub_1406a6d30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a6d30(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407DCA00);
}

// @decomp va=0x1406a6e00 symbol=SQ_ClientEnt_void0_6a6e00 status=cleaned name=sub_1406a6e00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a6e00(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140625540);
}

// @decomp va=0x1406a6e50 symbol=SQ_ClientEnt_void0_6a6e50 status=cleaned name=sub_1406a6e50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a6e50(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140625460);
}

// @decomp va=0x1406a6f00 symbol=SQ_ClientEnt_void_bool1_6a6f00 status=cleaned name=sub_1406a6f00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a6f00(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1407D4C00);
}

// @decomp va=0x1406a6fc0 symbol=SQ_ClientEnt_void_int1_6a6fc0 status=cleaned name=sub_1406a6fc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a6fc0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407DBCB0);
}

// @decomp va=0x1406a7030 symbol=SQ_ClientEnt_void0_6a7030 status=cleaned name=sub_1406a7030 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a7030(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407DBCA0);
}

// @decomp va=0x1406a7080 symbol=SQ_ClientEnt_void0_6a7080 status=cleaned name=sub_1406a7080 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a7080(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407DBC90);
}

// @decomp va=0x1406a70d0 symbol=SQ_ClientEnt_void_flt1_6a70d0 status=cleaned name=sub_1406a70d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a70d0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407DBC80);
}

// @decomp va=0x1406a7140 symbol=SQ_ClientEnt_void_int1_6a7140 status=cleaned name=sub_1406a7140 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a7140(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407DBC70);
}

// @decomp va=0x1406a71b0 symbol=SQ_ClientEnt_void_int1_6a71b0 status=cleaned name=sub_1406a71b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a71b0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407DBC30);
}

// @decomp va=0x1406a7530 symbol=SQ_ClientEnt_void_bool1_6a7530 status=cleaned name=sub_1406a7530 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a7530(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1407DB6C0);
}

// @decomp va=0x1406a7590 symbol=SQ_ClientEnt_void_bool1_6a7590 status=cleaned name=sub_1406a7590 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a7590(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1407DB6A0);
}

// @decomp va=0x1406a75f0 symbol=SQ_ClientEnt_void_bool1_6a75f0 status=cleaned name=sub_1406a75f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a75f0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1407DB680);
}

// @decomp va=0x1406a7860 symbol=SQ_ClientEnt_void0_6a7860 status=cleaned name=sub_1406a7860 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a7860(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140617CD0);
}

// @decomp va=0x1406a78b0 symbol=SQ_ClientEnt_void0_6a78b0 status=cleaned name=sub_1406a78b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a78b0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140617D60);
}

// @decomp va=0x1406a7aa0 symbol=SQ_ClientEnt_void_flt1_6a7aa0 status=cleaned name=sub_1406a7aa0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a7aa0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140617AE0);
}

// @decomp va=0x1406a7bd0 symbol=SQ_ClientEnt_void_bool1_6a7bd0 status=cleaned name=sub_1406a7bd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a7bd0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_140623A30);
}

// @decomp va=0x1406a7c30 symbol=SQ_ClientEnt_void0_6a7c30 status=cleaned name=sub_1406a7c30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a7c30(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140623A10);
}

// @decomp va=0x1406a7c80 symbol=SQ_ClientEnt_void0_6a7c80 status=cleaned name=sub_1406a7c80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a7c80(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1406239B0);
}

// @decomp va=0x1406a8010 symbol=SQ_ClientEnt_void0_6a8010 status=cleaned name=sub_1406a8010 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a8010(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140619E60);
}

// @decomp va=0x1406a8060 symbol=SQ_ClientEnt_void0_6a8060 status=cleaned name=sub_1406a8060 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a8060(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140619E50);
}

// @decomp va=0x1406a8130 symbol=SQ_ClientEnt_void_int1_6a8130 status=cleaned name=sub_1406a8130 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a8130(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407D5760);
}

// @decomp va=0x1406a81a0 symbol=SQ_ClientEnt_void_int1_6a81a0 status=cleaned name=sub_1406a81a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a81a0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407D5720);
}

// @decomp va=0x1406a8210 symbol=SQ_ClientEnt_void_int1_6a8210 status=cleaned name=sub_1406a8210 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a8210(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407D56E0);
}

// @decomp va=0x1406a8280 symbol=SQ_ClientEnt_void0_6a8280 status=cleaned name=sub_1406a8280 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a8280(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140619E30);
}

// @decomp va=0x1406a8350 symbol=SQ_ClientEnt_void0_6a8350 status=cleaned name=sub_1406a8350 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a8350(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140619C60);
}

// @decomp va=0x1406a8570 symbol=SQ_ClientEnt_void_flt1_6a8570 status=cleaned name=sub_1406a8570 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8570(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140619DE0);
}

// @decomp va=0x1406a85e0 symbol=SQ_ClientEnt_void_flt1_6a85e0 status=cleaned name=sub_1406a85e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a85e0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140619DD0);
}

// @decomp va=0x1406a8650 symbol=SQ_ClientEnt_void_flt1_6a8650 status=cleaned name=sub_1406a8650 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8650(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140619DB0);
}

// @decomp va=0x1406a86c0 symbol=SQ_ClientEnt_void_int1_6a86c0 status=cleaned name=sub_1406a86c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a86c0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_140619CD0);
}

// @decomp va=0x1406a8730 symbol=SQ_ClientEnt_void_flt1_6a8730 status=cleaned name=sub_1406a8730 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8730(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140619CC0);
}

// @decomp va=0x1406a87a0 symbol=SQ_ClientEnt_void_flt1_6a87a0 status=cleaned name=sub_1406a87a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a87a0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_140619CB0);
}

// @decomp va=0x1406a8810 symbol=SQ_ClientEnt_void_flt1_6a8810 status=cleaned name=sub_1406a8810 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8810(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407D56A0);
}

// @decomp va=0x1406a8880 symbol=SQ_ClientEnt_void_flt1_6a8880 status=cleaned name=sub_1406a8880 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8880(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407D5660);
}

// @decomp va=0x1406a88f0 symbol=SQ_ClientEnt_void_flt1_6a88f0 status=cleaned name=sub_1406a88f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a88f0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407D5600);
}

// @decomp va=0x1406a8960 symbol=SQ_ClientEnt_void_flt1_6a8960 status=cleaned name=sub_1406a8960 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6a8960(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407D55A0);
}

// @decomp va=0x1406a8b50 symbol=SQ_ClientEnt_void_bool1_6a8b50 status=cleaned name=sub_1406a8b50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a8b50(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1407D5210);
}

// @decomp va=0x1406a8bb0 symbol=SQ_ClientEnt_void_int1_6a8bb0 status=cleaned name=sub_1406a8bb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a8bb0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407D5150);
}

// @decomp va=0x1406a8c20 symbol=SQ_ClientEnt_void0_6a8c20 status=cleaned name=sub_1406a8c20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a8c20(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1401B3280);
}

// @decomp va=0x1406a94a0 symbol=SQ_ClientEnt_void_bool1_6a94a0 status=cleaned name=sub_1406a94a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a94a0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1407D4DB0);
}

// @decomp va=0x1406a9bb0 symbol=SQ_ClientEnt_void_bool1_6a9bb0 status=cleaned name=sub_1406a9bb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6a9bb0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_140616790);
}

// @decomp va=0x1406a9c10 symbol=SQ_ClientEnt_void0_6a9c10 status=cleaned name=sub_1406a9c10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a9c10(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1405A9310);
}

// @decomp va=0x1406a9c60 symbol=SQ_ClientEnt_void0_6a9c60 status=cleaned name=sub_1406a9c60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6a9c60(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1405A9300);
}

// @decomp va=0x1406a9cb0 symbol=SQ_ClientEnt_void_int1_6a9cb0 status=cleaned name=sub_1406a9cb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a9cb0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_140616720);
}

// @decomp va=0x1406a9d20 symbol=SQ_ClientEnt_void_int1_6a9d20 status=cleaned name=sub_1406a9d20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6a9d20(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1406166B0);
}

// @decomp va=0x1406aa010 symbol=SQ_ClientEnt_void_int1_6aa010 status=cleaned name=sub_1406aa010 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6aa010(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407DAC50);
}

// @decomp va=0x1406aa080 symbol=SQ_ClientEnt_void_bool1_6aa080 status=cleaned name=sub_1406aa080 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6aa080(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1407D9F10);
}

// @decomp va=0x1406aa270 symbol=SQ_ClientEnt_void0_6aa270 status=cleaned name=sub_1406aa270 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa270(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140624DA0);
}

// @decomp va=0x1406aa2c0 symbol=SQ_ClientEnt_void0_6aa2c0 status=cleaned name=sub_1406aa2c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa2c0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140624D40);
}

// @decomp va=0x1406aa310 symbol=SQ_ClientEnt_void0_6aa310 status=cleaned name=sub_1406aa310 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa310(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140624D10);
}

// @decomp va=0x1406aa360 symbol=SQ_ClientEnt_void0_6aa360 status=cleaned name=sub_1406aa360 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa360(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140624CE0);
}

// @decomp va=0x1406aa3b0 symbol=SQ_ClientEnt_void0_6aa3b0 status=cleaned name=sub_1406aa3b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa3b0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140624CB0);
}

// @decomp va=0x1406aa400 symbol=SQ_ClientEnt_void0_6aa400 status=cleaned name=sub_1406aa400 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa400(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_140624C50);
}

// @decomp va=0x1406aa4b0 symbol=SQ_ClientEnt_void0_6aa4b0 status=cleaned name=sub_1406aa4b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa4b0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1405A9450);
}

// @decomp va=0x1406aa500 symbol=SQ_ClientEnt_void0_6aa500 status=cleaned name=sub_1406aa500 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aa500(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1405A9430);
}

// @decomp va=0x1406aa550 symbol=SQ_ClientEnt_void_bool1_6aa550 status=cleaned name=sub_1406aa550 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6aa550(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1407D9D00);
}

// @decomp va=0x1406aaff0 symbol=SQ_ClientEnt_void_str1_6aaff0 status=cleaned name=sub_1406aaff0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6aaff0(SQVM_CES* vm)
{
    return Ent_SetStrBinding(vm, Ent_SetStr_1407D6180);
}

// @decomp va=0x1406ab0e0 symbol=SQ_ClientEnt_void_str1_6ab0e0 status=cleaned name=sub_1406ab0e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6ab0e0(SQVM_CES* vm)
{
    return Ent_SetStrBinding(vm, Ent_SetStr_1407D60D0);
}

// @decomp va=0x1406ab1d0 symbol=SQ_ClientEnt_void_str1_6ab1d0 status=cleaned name=sub_1406ab1d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6ab1d0(SQVM_CES* vm)
{
    return Ent_SetStrBinding(vm, Ent_SetStr_1407D6020);
}

// @decomp va=0x1406ab230 symbol=SQ_ClientEnt_void0_6ab230 status=cleaned name=sub_1406ab230 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ab230(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D9AD0);
}

// @decomp va=0x1406ab280 symbol=SQ_ClientEnt_void_flt1_6ab280 status=cleaned name=sub_1406ab280 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6ab280(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407D9A70);
}

// @decomp va=0x1406ab4a0 symbol=SQ_ClientEnt_void_str1_6ab4a0 status=cleaned name=sub_1406ab4a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6ab4a0(SQVM_CES* vm)
{
    return Ent_SetStrBinding(vm, Ent_SetStr_1407DB560);
}

// @decomp va=0x1406ac1f0 symbol=SQ_ClientEnt_void_vec1_6ac1f0 status=cleaned name=sub_1406ac1f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6ac1f0(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_140624850);
}

// @decomp va=0x1406ac250 symbol=SQ_ClientEnt_void_vec1_6ac250 status=cleaned name=sub_1406ac250 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6ac250(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_1406247D0);
}

// @decomp va=0x1406ac450 symbol=SQ_ClientEnt_void_vec1_6ac450 status=cleaned name=sub_1406ac450 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6ac450(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_140624BA0);
}

// @decomp va=0x1406ac4b0 symbol=SQ_ClientEnt_void_vec1_6ac4b0 status=cleaned name=sub_1406ac4b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6ac4b0(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_140624AF0);
}

// @decomp va=0x1406ac760 symbol=SQ_ClientEnt_void0_6ac760 status=cleaned name=sub_1406ac760 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ac760(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1405A93A0);
}

// @decomp va=0x1406ac7b0 symbol=SQ_ClientEnt_void0_6ac7b0 status=cleaned name=sub_1406ac7b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ac7b0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1405A9370);
}

// @decomp va=0x1406ac980 symbol=SQ_ClientEnt_void_int1_6ac980 status=cleaned name=sub_1406ac980 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ac980(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407DA5E0);
}

// @decomp va=0x1406ac9f0 symbol=SQ_ClientEnt_void0_6ac9f0 status=cleaned name=sub_1406ac9f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ac9f0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407DA5D0);
}

// @decomp va=0x1406aca40 symbol=SQ_ClientEnt_void_vec1_6aca40 status=cleaned name=sub_1406aca40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6aca40(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_140624A70);
}

// @decomp va=0x1406acaa0 symbol=SQ_ClientEnt_void_vec1_6acaa0 status=cleaned name=sub_1406acaa0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_6acaa0(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_1406249F0);
}

// @decomp va=0x1406ace10 symbol=SQ_ClientEnt_void_int1_6ace10 status=cleaned name=sub_1406ace10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ace10(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407D4880);
}

// @decomp va=0x1406ace80 symbol=SQ_ClientEnt_void_flt1_6ace80 status=cleaned name=sub_1406ace80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6ace80(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407D4850);
}

// @decomp va=0x1406acfa0 symbol=SQ_ClientEnt_void_flt1_6acfa0 status=cleaned name=sub_1406acfa0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6acfa0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407D4810);
}

// @decomp va=0x1406ad0c0 symbol=SQ_ClientEnt_void_flt1_6ad0c0 status=cleaned name=sub_1406ad0c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6ad0c0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407D47F0);
}

// @decomp va=0x1406ad1e0 symbol=SQ_ClientEnt_void_int1_6ad1e0 status=cleaned name=sub_1406ad1e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ad1e0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407D47C0);
}

// @decomp va=0x1406ad380 symbol=SQ_ClientEnt_void_int1_6ad380 status=cleaned name=sub_1406ad380 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ad380(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407D4770);
}

// @decomp va=0x1406ad3f0 symbol=SQ_ClientEnt_void_int1_6ad3f0 status=cleaned name=sub_1406ad3f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ad3f0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1407D4740);
}

// @decomp va=0x1406ad7a0 symbol=SQ_ClientEnt_void0_6ad7a0 status=cleaned name=sub_1406ad7a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ad7a0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D1F40);
}

// @decomp va=0x1406ad7f0 symbol=SQ_ClientEnt_void0_6ad7f0 status=cleaned name=sub_1406ad7f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ad7f0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D1F10);
}

// @decomp va=0x1406ad840 symbol=SQ_ClientEnt_void0_6ad840 status=cleaned name=sub_1406ad840 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ad840(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D1EE0);
}

// @decomp va=0x1406ad890 symbol=SQ_ClientEnt_void_flt2_6ad890 status=cleaned name=sub_1406ad890 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_6ad890(SQVM_CES* vm)
{
    return Ent_SetFloat2Binding(vm, Ent_SetFloat2_1407D1EB0);
}

// @decomp va=0x1406aded0 symbol=SQ_ClientEnt_void0_6aded0 status=cleaned name=sub_1406aded0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6aded0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D2840);
}

// @decomp va=0x1406adf20 symbol=SQ_ClientEnt_void0_6adf20 status=cleaned name=sub_1406adf20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6adf20(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D2810);
}

// @decomp va=0x1406adf70 symbol=SQ_ClientEnt_void0_6adf70 status=cleaned name=sub_1406adf70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6adf70(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D27D0);
}

// @decomp va=0x1406adfc0 symbol=SQ_ClientEnt_void0_6adfc0 status=cleaned name=sub_1406adfc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6adfc0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D27A0);
}

// @decomp va=0x1406ae010 symbol=SQ_ClientEnt_void0_6ae010 status=cleaned name=sub_1406ae010 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae010(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D2760);
}

// @decomp va=0x1406ae060 symbol=SQ_ClientEnt_void0_6ae060 status=cleaned name=sub_1406ae060 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae060(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D2730);
}

// @decomp va=0x1406ae0b0 symbol=SQ_ClientEnt_void0_6ae0b0 status=cleaned name=sub_1406ae0b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae0b0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D26F0);
}

// @decomp va=0x1406ae100 symbol=SQ_ClientEnt_void0_6ae100 status=cleaned name=sub_1406ae100 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae100(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D26C0);
}

// @decomp va=0x1406ae150 symbol=SQ_ClientEnt_void0_6ae150 status=cleaned name=sub_1406ae150 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae150(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D2680);
}

// @decomp va=0x1406ae1a0 symbol=SQ_ClientEnt_void0_6ae1a0 status=cleaned name=sub_1406ae1a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6ae1a0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407D25F0);
}

// @decomp va=0x1406ae750 symbol=SQ_ClientEnt_void_int1_6ae750 status=cleaned name=sub_1406ae750 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6ae750(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_140229230);
}

// @decomp va=0x1406aef00 symbol=SQ_ClientEnt_void_flt1_6aef00 status=cleaned name=sub_1406aef00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6aef00(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1405FAD00);
}

// @decomp va=0x1406af020 symbol=SQ_ClientEnt_void0_6af020 status=cleaned name=sub_1406af020 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6af020(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1405A9B50);
}

// @decomp va=0x1406af120 symbol=SQ_ClientEnt_void_flt1_6af120 status=cleaned name=sub_1406af120 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6af120(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407C9190);
}

// @decomp va=0x1406af240 symbol=SQ_ClientEnt_void_flt1_6af240 status=cleaned name=sub_1406af240 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6af240(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407C9180);
}

// @decomp va=0x1406af2b0 symbol=SQ_ClientEnt_void_flt1_6af2b0 status=cleaned name=sub_1406af2b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6af2b0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407CE500);
}

// @decomp va=0x1406af3d0 symbol=SQ_ClientEnt_void_bool1_6af3d0 status=cleaned name=sub_1406af3d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6af3d0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1405F9F00);
}

// @decomp va=0x1406af4a0 symbol=SQ_ClientEnt_void_flt2_6af4a0 status=cleaned name=sub_1406af4a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_6af4a0(SQVM_CES* vm)
{
    return Ent_SetFloat2Binding(vm, Ent_SetFloat2_1405FC610);
}

// @decomp va=0x1406af830 symbol=SQ_ClientEnt_void0_6af830 status=cleaned name=sub_1406af830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6af830(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1405F5520);
}

// @decomp va=0x1406af880 symbol=SQ_ClientEnt_void0_6af880 status=cleaned name=sub_1406af880 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6af880(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1405F54C0);
}

// @decomp va=0x1406af8d0 symbol=SQ_ClientEnt_void0_6af8d0 status=cleaned name=sub_1406af8d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6af8d0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407CE550);
}

// @decomp va=0x1406af920 symbol=SQ_ClientEnt_void_bool1_6af920 status=cleaned name=sub_1406af920 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6af920(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1407C31B0);
}

// @decomp va=0x1406afa30 symbol=SQ_ClientEnt_void_flt1_6afa30 status=cleaned name=sub_1406afa30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6afa30(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1407C3C50);
}

// @decomp va=0x1406afb10 symbol=SQ_ClientEnt_void0_6afb10 status=cleaned name=sub_1406afb10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6afb10(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407C3A50);
}

// @decomp va=0x1406afd30 symbol=SQ_ClientEnt_void_str1_6afd30 status=cleaned name=sub_1406afd30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6afd30(SQVM_CES* vm)
{
    return Ent_SetStrBinding(vm, Ent_SetStr_1407C3380);
}

// @decomp va=0x1406afd90 symbol=SQ_ClientEnt_void_bool1_6afd90 status=cleaned name=sub_1406afd90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6afd90(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1407C3300);
}

// @decomp va=0x1406afdf0 symbol=SQ_ClientEnt_void0_6afdf0 status=cleaned name=sub_1406afdf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6afdf0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407C31C0);
}

// @decomp va=0x1406afed0 symbol=SQ_ClientEnt_void_str1_6afed0 status=cleaned name=sub_1406afed0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6afed0(SQVM_CES* vm)
{
    return Ent_SetStrBinding(vm, Ent_SetStr_1407C3500);
}

// @decomp va=0x1406aff30 symbol=SQ_ClientEnt_void_str1_6aff30 status=cleaned name=sub_1406aff30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6aff30(SQVM_CES* vm)
{
    return Ent_SetStrBinding(vm, Ent_SetStr_1407C33B0);
}

// @decomp va=0x1406aff90 symbol=SQ_ClientEnt_void_str1_6aff90 status=cleaned name=sub_1406aff90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6aff90(SQVM_CES* vm)
{
    return Ent_SetStrBinding(vm, Ent_SetStr_1405FA180);
}

// @decomp va=0x1406b0720 symbol=SQ_ClientEnt_void_int1_6b0720 status=cleaned name=sub_1406b0720 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6b0720(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1401B3280);
}

// @decomp va=0x1406b0840 symbol=SQ_ClientEnt_void_int1_6b0840 status=cleaned name=sub_1406b0840 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6b0840(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1405F9ED0);
}

// @decomp va=0x1406b08b0 symbol=SQ_ClientEnt_void_str1_6b08b0 status=cleaned name=sub_1406b08b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6b08b0(SQVM_CES* vm)
{
    return Ent_SetStrBinding(vm, Ent_SetStr_1405F9E40);
}

// @decomp va=0x1406b0bd0 symbol=SQ_ClientEnt_void_int1_6b0bd0 status=cleaned name=sub_1406b0bd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_6b0bd0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1405F9DE0);
}

// @decomp va=0x1406b1230 symbol=SQ_ClientEnt_void_flt1_6b1230 status=cleaned name=sub_1406b1230 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_6b1230(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1405E2F00);
}

// @decomp va=0x1406b12a0 symbol=SQ_ClientEnt_void0_6b12a0 status=cleaned name=sub_1406b12a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_6b12a0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1405E2EE0);
}

// @decomp va=0x1406b1350 symbol=SQ_ClientEnt_void_str1_6b1350 status=cleaned name=sub_1406b1350 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_str1_6b1350(SQVM_CES* vm)
{
    return Ent_SetStrBinding(vm, Ent_SetStr_1405E2CB0);
}

// @decomp va=0x1406b13b0 symbol=SQ_ClientEnt_void_bool1_6b13b0 status=cleaned name=sub_1406b13b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_6b13b0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1405E2C90);
}

// @decomp va=0x140709d90 symbol=SQ_ClientEnt_vm_call_709d90 status=cleaned name=sub_140709d90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_709d90(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1406D7250);
}

// @decomp va=0x140709de0 symbol=SQ_ClientEnt_vm_call_709de0 status=cleaned name=sub_140709de0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_709de0(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1406D99C0);
}

// @decomp va=0x140709e30 symbol=SQ_ClientEnt_vm_call_709e30 status=cleaned name=sub_140709e30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_vm_call_709e30(SQVM_CES* vm)
{
    return Ent_VMCallBinding(vm, Ent_VMCall_1408B0B20);
}

// @decomp va=0x14070ba20 symbol=SQ_ClientEnt_void_bool1_70ba20 status=cleaned name=sub_14070ba20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_70ba20(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1406E4610);
}

// @decomp va=0x14070ba80 symbol=SQ_ClientEnt_void_flt2_70ba80 status=cleaned name=sub_14070ba80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt2_70ba80(SQVM_CES* vm)
{
    return Ent_SetFloat2Binding(vm, Ent_SetFloat2_1406E45F0);
}

// @decomp va=0x14070bb10 symbol=SQ_ClientEnt_void_int1_70bb10 status=cleaned name=sub_14070bb10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_70bb10(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1406E45C0);
}

// @decomp va=0x14070bb80 symbol=SQ_ClientEnt_void_bool1_70bb80 status=cleaned name=sub_14070bb80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_70bb80(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1406E4570);
}

// @decomp va=0x14070be10 symbol=SQ_ClientEnt_void0_70be10 status=cleaned name=sub_14070be10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_70be10(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1408B0C40);
}

// @decomp va=0x14070bf90 symbol=SQ_ClientEnt_void_flt1_70bf90 status=cleaned name=sub_14070bf90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70bf90(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1406DE0D0);
}

// @decomp va=0x14070c000 symbol=SQ_ClientEnt_void_vec1_70c000 status=cleaned name=sub_14070c000 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_70c000(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_1406DE510);
}

// @decomp va=0x14070c060 symbol=SQ_ClientEnt_void_int1_70c060 status=cleaned name=sub_14070c060 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_70c060(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1406DE4E0);
}

// @decomp va=0x14070c0d0 symbol=SQ_ClientEnt_void_int1_70c0d0 status=cleaned name=sub_14070c0d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_70c0d0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1406DE4B0);
}

// @decomp va=0x14070c140 symbol=SQ_ClientEnt_void_bool1_70c140 status=cleaned name=sub_14070c140 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_70c140(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1406DE260);
}

// @decomp va=0x14070c1a0 symbol=SQ_ClientEnt_void_bool1_70c1a0 status=cleaned name=sub_14070c1a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_70c1a0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1406DE2C0);
}

// @decomp va=0x14070c200 symbol=SQ_ClientEnt_void_flt1_70c200 status=cleaned name=sub_14070c200 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c200(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1406DE230);
}

// @decomp va=0x14070c270 symbol=SQ_ClientEnt_void_bool1_70c270 status=cleaned name=sub_14070c270 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_70c270(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1406DE200);
}

// @decomp va=0x14070c2d0 symbol=SQ_ClientEnt_void_flt1_70c2d0 status=cleaned name=sub_14070c2d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c2d0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1406DE1D0);
}

// @decomp va=0x14070c340 symbol=SQ_ClientEnt_void_flt1_70c340 status=cleaned name=sub_14070c340 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c340(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1406DE1A0);
}

// @decomp va=0x14070c3b0 symbol=SQ_ClientEnt_void_flt1_70c3b0 status=cleaned name=sub_14070c3b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c3b0(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1406DE130);
}

// @decomp va=0x14070c420 symbol=SQ_ClientEnt_void_flt1_70c420 status=cleaned name=sub_14070c420 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c420(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1406DE100);
}

// @decomp va=0x14070c490 symbol=SQ_ClientEnt_void_flt1_70c490 status=cleaned name=sub_14070c490 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70c490(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1406DE000);
}

// @decomp va=0x14070c500 symbol=SQ_ClientEnt_void_vec1_70c500 status=cleaned name=sub_14070c500 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_70c500(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_1406DE030);
}

// @decomp va=0x14070c560 symbol=SQ_ClientEnt_void_vec1_70c560 status=cleaned name=sub_14070c560 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_70c560(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_1406DE070);
}

// @decomp va=0x14070c870 symbol=SQ_ClientEnt_void_int1_70c870 status=cleaned name=sub_14070c870 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_70c870(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_1406D7310);
}

// @decomp va=0x14070ca40 symbol=SQ_ClientEnt_void_flt1_70ca40 status=cleaned name=sub_14070ca40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_70ca40(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_1406D72E0);
}

// @decomp va=0x140849ea0 symbol=SQ_ClientEnt_void_bool1_849ea0 status=cleaned name=sub_140849ea0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_849ea0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_1407E1910);
}

// @decomp va=0x140849f60 symbol=SQ_ClientEnt_void0_849f60 status=cleaned name=sub_140849f60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_849f60(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407E18E0);
}

// @decomp va=0x14084a330 symbol=SQ_ClientEnt_void_vec1_84a330 status=cleaned name=sub_14084a330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_84a330(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_1407DF600);
}

// @decomp va=0x14084a390 symbol=SQ_ClientEnt_void_vec1_84a390 status=cleaned name=sub_14084a390 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec1_84a390(SQVM_CES* vm)
{
    return Ent_SetVecBinding(vm, Ent_SetVec_1407DF5F0);
}

// @decomp va=0x14084a450 symbol=SQ_ClientEnt_void0_84a450 status=cleaned name=sub_14084a450 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_84a450(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_1407DF5B0);
}

// @decomp va=0x1408fbc20 symbol=SQ_ClientEnt_void_bool1_8fbc20 status=cleaned name=sub_1408fbc20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_8fbc20(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_140890960);
}

// @decomp va=0x1408fbc80 symbol=SQ_ClientEnt_void_bool1_8fbc80 status=cleaned name=sub_1408fbc80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_8fbc80(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_140890940);
}

// @decomp va=0x1408fbd50 symbol=SQ_ClientEnt_void_vec_flt3_8fbd50 status=cleaned name=sub_1408fbd50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec_flt3_8fbd50(SQVM_CES* vm)
{
    return Ent_SetVecFloat3Binding(vm, Ent_SetVecFloat3_1408904C0);
}

// @decomp va=0x1408fbe60 symbol=SQ_ClientEnt_void_vec_flt3_8fbe60 status=cleaned name=sub_1408fbe60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec_flt3_8fbe60(SQVM_CES* vm)
{
    return Ent_SetVecFloat3Binding(vm, Ent_SetVecFloat3_140890140);
}

// @decomp va=0x1408fbf10 symbol=SQ_ClientEnt_void_vec_flt3_8fbf10 status=cleaned name=sub_1408fbf10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_vec_flt3_8fbf10(SQVM_CES* vm)
{
    return Ent_SetVecFloat3Binding(vm, Ent_SetVecFloat3_14088FF10);
}

// @decomp va=0x1408fbfc0 symbol=SQ_ClientEnt_void0_8fbfc0 status=cleaned name=sub_1408fbfc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_8fbfc0(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14088FEC0);
}

// @decomp va=0x1408fc580 symbol=SQ_ClientEnt_void_flt1_8fc580 status=cleaned name=sub_1408fc580 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_8fc580(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_14087ACF0);
}

// @decomp va=0x1408fc8f0 symbol=SQ_ClientEnt_void_int1_8fc8f0 status=cleaned name=sub_1408fc8f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_8fc8f0(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_14087ABE0);
}

// @decomp va=0x1408fcc20 symbol=SQ_ClientEnt_void_flt1_8fcc20 status=cleaned name=sub_1408fcc20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_flt1_8fcc20(SQVM_CES* vm)
{
    return Ent_SetFloatBinding(vm, Ent_SetFloat_14087ABC0);
}

// @decomp va=0x1408fcd10 symbol=SQ_ClientEnt_void_int1_8fcd10 status=cleaned name=sub_1408fcd10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_8fcd10(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_14087AA40);
}

// @decomp va=0x1408fcd80 symbol=SQ_ClientEnt_void_int1_8fcd80 status=cleaned name=sub_1408fcd80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_int1_8fcd80(SQVM_CES* vm)
{
    return Ent_SetIntBinding(vm, Ent_SetInt_14087AA20);
}

// @decomp va=0x1408fcdf0 symbol=SQ_ClientEnt_void_bool1_8fcdf0 status=cleaned name=sub_1408fcdf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void_bool1_8fcdf0(SQVM_CES* vm)
{
    return Ent_SetBoolBinding(vm, Ent_SetBool_14087AA10);
}

// @decomp va=0x1408fcf00 symbol=SQ_ClientEnt_void0_8fcf00 status=cleaned name=sub_1408fcf00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_8fcf00(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14087A870);
}

// @decomp va=0x1408fcf50 symbol=SQ_ClientEnt_void0_8fcf50 status=cleaned name=sub_1408fcf50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_void0_8fcf50(SQVM_CES* vm)
{
    return Ent_ActionBinding(vm, Ent_Action_14087A7F0);
}

} // extern "C"
