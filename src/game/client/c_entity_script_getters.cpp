#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entity Squirrel native getter bindings (client_entities)
// ---------------------------------------------------------------------------

struct SQString_CEG
{
    u8 pad_00[0x40];
    char m_szText[1]; // +0x40
};

struct SQObject_CEG
{
    u32 m_nType;      // +0x00
    f32 m_flVecX;     // +0x04
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        SQString_CEG* m_pString;
        void* m_pPtr;
    };                // +0x08
};

struct SQSharedState_CEG
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;       // +0x4438
};

struct SQVM_CEG
{
    u8 pad_00[0x58];
    SQObject_CEG* m_pStackBase;   // +0x58
    SQSharedState_CEG* m_pShared; // +0x60
};

extern "C" {
extern u8 g_EntTypeDesc_CEG[];

u8 sq_getentity_1410586E0(SQVM_CEG* vm, void** outEnt);
void* sq_castentity_CEG(SQVM_CEG* vm, SQObject_CEG* slot, void* typeDesc);
void SQ_ReportError_141055B50(void* pHandler, SQVM_CEG* vm);
void sq_pushbool_141061CD0(SQVM_CEG* vm, bool val);
void sq_pushentity_1405A8FB0(SQVM_CEG* vm, void* ent);
void sq_pushentity_1405A90B0(SQVM_CEG* vm, void* ent);
void sq_pushentity_141061D30(SQVM_CEG* vm, void* ent);
void sq_pushstring_141061A50(SQVM_CEG* vm, const char* str, s32 len);
void sq_pushasset_141061B50(SQVM_CEG* vm, const char* str, s32 len);

bool Ent_QueryBool_1401F9930(void* ent);
bool Ent_QueryBool_1403CC20C(void* ent);
bool Ent_QueryBool_1403CC32C(void* ent);
bool Ent_QueryBool_1403CC338(void* ent);
bool Ent_QueryBool_1403CC3B8(void* ent);
bool Ent_QueryBool_1403CC3E4(void* ent);
bool Ent_QueryBool_1403CC5BC(void* ent);
bool Ent_QueryBool_1403CC5E8(void* ent);
bool Ent_QueryBool_1403D05A4(void* ent);
bool Ent_QueryBool_1403D0628(void* ent);
bool Ent_QueryBool_1403D0634(void* ent);
bool Ent_QueryBool_1404C95E0(void* ent);
bool Ent_QueryBool_1404D61B8(void* ent);
bool Ent_QueryBool_1404E1C84(void* ent);
bool Ent_QueryBool_1404E1C9C(void* ent);
bool Ent_QueryBool_1404FE47C(void* ent);
bool Ent_QueryBool_1405A9550(void* ent);
bool Ent_QueryBool_1405A9AF0(void* ent);
bool Ent_QueryBool_1405AA030(void* ent);
bool Ent_QueryBool_1405AA040(void* ent);
bool Ent_QueryBool_1405AA050(void* ent);
bool Ent_QueryBool_1405AA060(void* ent);
bool Ent_QueryBool_1405AA070(void* ent);
bool Ent_QueryBool_1405AA090(void* ent);
bool Ent_QueryBool_1405AA1E0(void* ent);
bool Ent_QueryBool_1405AA210(void* ent);
bool Ent_QueryBool_1405AA240(void* ent);
bool Ent_QueryBool_1405AA260(void* ent);
bool Ent_QueryBool_1405AA2C0(void* ent);
bool Ent_QueryBool_1405AA2D0(void* ent);
bool Ent_QueryBool_1405AA2F0(void* ent);
bool Ent_QueryBool_1405AA320(void* ent);
bool Ent_QueryBool_1405AA380(void* ent);
bool Ent_QueryBool_1405AA390(void* ent);
bool Ent_QueryBool_1405ACD20(void* ent);
bool Ent_QueryBool_1405ACE30(void* ent);
bool Ent_QueryBool_1405ACEC0(void* ent);
bool Ent_QueryBool_1405ACED0(void* ent);
bool Ent_QueryBool_140611970(void* ent);
bool Ent_QueryBool_14061A3C0(void* ent);
bool Ent_QueryBool_14061A3D0(void* ent);
bool Ent_QueryBool_140624430(void* ent);
bool Ent_QueryBool_1406258B0(void* ent);
bool Ent_QueryBool_14063E9C0(void* ent);
bool Ent_QueryBool_14066CE30(void* ent);
bool Ent_QueryBool_14066D670(void* ent);
bool Ent_QueryBool_14067B400(void* ent);
bool Ent_QueryBool_14067B410(void* ent);
bool Ent_QueryBool_14067B4A0(void* ent);
bool Ent_QueryBool_14067B800(void* ent);
bool Ent_QueryBool_14067B810(void* ent);
bool Ent_QueryBool_14067B820(void* ent);
bool Ent_QueryBool_14067B840(void* ent);
bool Ent_QueryBool_14067B850(void* ent);
bool Ent_QueryBool_140693C30(void* ent);
bool Ent_QueryBool_1406BD578(void* ent);
bool Ent_QueryBool_1406BD5CC(void* ent);
bool Ent_QueryBool_1406BD758(void* ent);
bool Ent_QueryBool_1406BD764(void* ent);
bool Ent_QueryBool_1406BD800(void* ent);
bool Ent_QueryBool_1406D7330(void* ent);
bool Ent_QueryBool_1406D9970(void* ent);
bool Ent_QueryBool_1407BE8C0(void* ent);
bool Ent_QueryBool_1407BE8E0(void* ent);
bool Ent_QueryBool_1407BE910(void* ent);
bool Ent_QueryBool_1407BEDF0(void* ent);
bool Ent_QueryBool_1407C1790(void* ent);
bool Ent_QueryBool_1407D1970(void* ent);
bool Ent_QueryBool_1407D1980(void* ent);
bool Ent_QueryBool_1407D1990(void* ent);
bool Ent_QueryBool_1407D19B0(void* ent);
bool Ent_QueryBool_1407D19C0(void* ent);
bool Ent_QueryBool_1407D19D0(void* ent);
bool Ent_QueryBool_1407D19E0(void* ent);
bool Ent_QueryBool_1407D19F0(void* ent);
bool Ent_QueryBool_1407D1A00(void* ent);
bool Ent_QueryBool_1407D1A10(void* ent);
bool Ent_QueryBool_1407D1A20(void* ent);
bool Ent_QueryBool_1407D1A30(void* ent);
bool Ent_QueryBool_1407D1A40(void* ent);
bool Ent_QueryBool_1407D1F90(void* ent);
bool Ent_QueryBool_1407D4C30(void* ent);
bool Ent_QueryBool_1407D4E00(void* ent);
bool Ent_QueryBool_1407D4E10(void* ent);
bool Ent_QueryBool_1407D4F40(void* ent);
bool Ent_QueryBool_1407D93E0(void* ent);
bool Ent_QueryBool_1407D9630(void* ent);
bool Ent_QueryBool_1407D9D20(void* ent);
bool Ent_QueryBool_1407D9D30(void* ent);
bool Ent_QueryBool_1407D9D70(void* ent);
bool Ent_QueryBool_1407DAC40(void* ent);
bool Ent_QueryBool_1407DACE0(void* ent);
bool Ent_QueryBool_1407DD0A0(void* ent);
bool Ent_QueryBool_1407DF5E0(void* ent);
bool Ent_QueryBool_1407F8880(void* ent);
bool Ent_QueryBool_1407F88D0(void* ent);
bool Ent_QueryBool_14085E890(void* ent);
bool Ent_QueryBool_14085E8B0(void* ent);
bool Ent_QueryBool_14085F330(void* ent);
bool Ent_QueryBool_14085FAF0(void* ent);
bool Ent_QueryBool_1408665A0(void* ent);
bool Ent_QueryBool_140866600(void* ent);
bool Ent_QueryBool_140867C60(void* ent);
bool Ent_QueryBool_140868390(void* ent);
bool Ent_QueryBool_1408683A0(void* ent);
bool Ent_QueryBool_140869210(void* ent);
bool Ent_QueryBool_1408692A0(void* ent);
bool Ent_QueryBool_1408692D0(void* ent);
bool Ent_QueryBool_140869300(void* ent);
bool Ent_QueryBool_140869630(void* ent);
bool Ent_QueryBool_140869D50(void* ent);
bool Ent_QueryBool_140869DA0(void* ent);
bool Ent_QueryBool_140869DE0(void* ent);
bool Ent_QueryBool_140869E40(void* ent);
bool Ent_QueryBool_14086B8F0(void* ent);
bool Ent_QueryBool_14086B940(void* ent);
bool Ent_QueryBool_14086BFA0(void* ent);
bool Ent_QueryBool_14086BFB0(void* ent);
bool Ent_QueryBool_14086C610(void* ent);
bool Ent_QueryBool_14086C6B0(void* ent);
bool Ent_QueryBool_140870FF0(void* ent);
bool Ent_QueryBool_140871000(void* ent);
bool Ent_QueryBool_140871080(void* ent);
bool Ent_QueryBool_1408710B0(void* ent);
bool Ent_QueryBool_1408717D0(void* ent);
bool Ent_QueryBool_14087AC00(void* ent);
bool Ent_QueryBool_14087AC60(void* ent);
bool Ent_QueryBool_14087ACA0(void* ent);
bool Ent_QueryBool_1408909B0(void* ent);
void* Ent_QueryPtr_1403CC414(void* ent);
void* Ent_QueryPtr_1405A93D0(void* ent);
void* Ent_QueryPtr_1405A9520(void* ent);
void* Ent_QueryPtr_1405A9590(void* ent);
void* Ent_QueryPtr_1405A95C0(void* ent);
void* Ent_QueryPtr_1405A95F0(void* ent);
void* Ent_QueryPtr_1405A9910(void* ent);
void* Ent_QueryPtr_1405A9930(void* ent);
void* Ent_QueryPtr_1405AA180(void* ent);
void* Ent_QueryPtr_14061F260(void* ent);
void* Ent_QueryPtr_140620960(void* ent);
void* Ent_QueryPtr_140624400(void* ent);
void* Ent_QueryPtr_14063FA80(void* ent);
void* Ent_QueryPtr_14066CF20(void* ent);
void* Ent_QueryPtr_1406782D0(void* ent);
void* Ent_QueryPtr_14067B350(void* ent);
void* Ent_QueryPtr_14067B450(void* ent);
void* Ent_QueryPtr_14067E620(void* ent);
void* Ent_QueryPtr_140681330(void* ent);
void* Ent_QueryPtr_1406CFCF0(void* ent);
void* Ent_QueryPtr_1406D7340(void* ent);
void* Ent_QueryPtr_1406D7370(void* ent);
void* Ent_QueryPtr_1406E44D0(void* ent);
void* Ent_QueryPtr_1407CF3C0(void* ent);
void* Ent_QueryPtr_1407CF3D0(void* ent);
void* Ent_QueryPtr_1407D1E50(void* ent);
void* Ent_QueryPtr_1407D2030(void* ent);
void* Ent_QueryPtr_1407D86E0(void* ent);
void* Ent_QueryPtr_1407D9450(void* ent);
void* Ent_QueryPtr_1407DB980(void* ent);
void* Ent_QueryPtr_1407DBAD0(void* ent);
void* Ent_QueryPtr_1407E1900(void* ent);
void* Ent_QueryPtr_1407F88A0(void* ent);
void* Ent_QueryPtr_140856430(void* ent);
void* Ent_QueryPtr_140856460(void* ent);
void* Ent_QueryPtr_140858E10(void* ent);
void* Ent_QueryPtr_140858E20(void* ent);
void* Ent_QueryPtr_14085E9B0(void* ent);
void* Ent_QueryPtr_14085EF20(void* ent);
void* Ent_QueryPtr_14085F010(void* ent);
void* Ent_QueryPtr_14085F360(void* ent);
void* Ent_QueryPtr_140867F90(void* ent);
void* Ent_QueryPtr_140867FC0(void* ent);
void* Ent_QueryPtr_1408686F0(void* ent);
void* Ent_QueryPtr_140868C20(void* ent);
void* Ent_QueryPtr_140869CB0(void* ent);
void* Ent_QueryPtr_14086B1C0(void* ent);
void* Ent_QueryPtr_14086D0D0(void* ent);
void* Ent_QueryPtr_140870A90(void* ent);
void* Ent_QueryPtr_140870AC0(void* ent);
void* Ent_QueryPtr_140870D60(void* ent);
void* Ent_QueryPtr_14087AC10(void* ent);
void* Ent_QueryPtr_140890980(void* ent);
void* Ent_QueryPtr_140890B70(void* ent);
void* Ent_QueryPtr_1408B0AF0(void* ent);
const char* Ent_QueryStr_1403CC494(void* ent);
const char* Ent_QueryStr_1404D629C(void* ent);
const char* Ent_QueryStr_1405A9970(void* ent);
const char* Ent_QueryStr_1405A9980(void* ent);
const char* Ent_QueryStr_1405AA3A0(void* ent);
const char* Ent_QueryStr_1405AA3B0(void* ent);
const char* Ent_QueryStr_1405ACD60(void* ent);
const char* Ent_QueryStr_1405ACD80(void* ent);
const char* Ent_QueryStr_1405ACDA0(void* ent);
const char* Ent_QueryStr_1405ACDC0(void* ent);
const char* Ent_QueryStr_1405B90F0(void* ent);
const char* Ent_QueryStr_1405DDA70(void* ent);
const char* Ent_QueryStr_1405DDAB0(void* ent);
const char* Ent_QueryStr_140620900(void* ent);
const char* Ent_QueryStr_14066D5A0(void* ent);
const char* Ent_QueryStr_14066D600(void* ent);
const char* Ent_QueryStr_14066D620(void* ent);
const char* Ent_QueryStr_14066D650(void* ent);
const char* Ent_QueryStr_1406861A0(void* ent);
const char* Ent_QueryStr_1406861D0(void* ent);
const char* Ent_QueryStr_140686200(void* ent);
const char* Ent_QueryStr_140686230(void* ent);
const char* Ent_QueryStr_140686240(void* ent);
const char* Ent_QueryStr_1407BED80(void* ent);
const char* Ent_QueryStr_1407C8860(void* ent);
const char* Ent_QueryStr_1407D6540(void* ent);
const char* Ent_QueryStr_1407D8710(void* ent);
const char* Ent_QueryStr_1407D9440(void* ent);
const char* Ent_QueryStr_1407DB550(void* ent);
const char* Ent_QueryStr_1407DB670(void* ent);
const char* Ent_QueryStr_140867C90(void* ent);
const char* Ent_QueryStr_140867D40(void* ent);
const char* Ent_QueryStr_1408717A0(void* ent);
const char* Ent_QueryStr_14087A590(void* ent);
const char* Ent_QueryStr_14087A740(void* ent);
const char* Ent_QueryStr_1408839F0(void* ent);
void* Ent_QueryPtrByInt_1407C4A70(void* ent, s32 idx);
void* Ent_QueryPtrByInt_1407C4B20(void* ent, s32 idx);
void* Ent_QueryPtrByInt_1407C4C80(void* ent, s32 idx);
void* Ent_QueryPtrByInt_1407C4C90(void* ent, s32 idx);
void* Ent_QueryPtrByInt_1407C4CA0(void* ent, s32 idx);
void* Ent_QueryPtrByInt_1407CF250(void* ent, s32 idx);
void* Ent_QueryPtrByInt_1407CF480(void* ent, s32 idx);
void* Ent_QueryPtrByInt_1407CF4B0(void* ent, s32 idx);
void* Ent_QueryPtrByInt_1407CF790(void* ent, s32 idx);
void* Ent_QueryPtrByInt_1407D0380(void* ent, s32 idx);
void* Ent_QueryPtrByInt_1407D0510(void* ent, s32 idx);
void* Ent_QueryPtrByInt_140875D80(void* ent, s32 idx);
void* Ent_QueryPtrByInt_14087A5B0(void* ent, s32 idx);
bool Ent_QueryBoolByInt_140619C70(void* ent, s32 idx);
bool Ent_QueryBoolByInt_14066F9A0(void* ent, s32 idx);
bool Ent_QueryBoolByInt_1407CE9B0(void* ent, s32 idx);
bool Ent_QueryBoolByInt_1407D5090(void* ent, s32 idx);
bool Ent_QueryBoolByInt_1407D50D0(void* ent, s32 idx);
bool Ent_QueryBoolByInt_1407D5780(void* ent, s32 idx);
bool Ent_QueryBoolByInt_1407DC840(void* ent, s32 idx);
bool Ent_QueryBoolByInt_14086E7A0(void* ent, s32 idx);
bool Ent_QueryBoolByInt_14086E7B0(void* ent, s32 idx);
bool Ent_QueryBoolByInt_14086E7C0(void* ent, s32 idx);
bool Ent_QueryBoolByInt_14086E7D0(void* ent, s32 idx);
bool Ent_QueryBoolByInt_14087AA60(void* ent, s32 idx);
const char** Ent_QueryAsset_1405ACE40(void* ent, const char** outStr);
const char** Ent_QueryAsset_1407D6040(void* ent, const char** outStr);
const char** Ent_QueryAsset_1407D60F0(void* ent, const char** outStr);
const char** Ent_QueryAsset_1407D61A0(void* ent, const char** outStr);
const char** Ent_QueryAsset_1407D9CC0(void* ent, const char** outStr);
const char** Ent_QueryAsset_140867C70(void* ent, const char** outStr);
const char** Ent_QueryAsset_140867CB0(void* ent, const char** outStr);
const char** Ent_QueryAsset_140867D60(void* ent, const char** outStr);
bool Ent_QueryBoolByStr_1407BEF50(void* ent, const char* str);
bool Ent_QueryBoolByStr_1407C7640(void* ent, const char* str);
bool Ent_QueryBoolByStr_1407C76B0(void* ent, const char* str);
bool Ent_QueryBoolByStr_1407D65A0(void* ent, const char* str);
bool Ent_QueryBoolByStr_1407DBFE0(void* ent, const char* str);
bool Ent_QueryBoolByStr_1407DCC30(void* ent, const char* str);
bool Ent_QueryBoolByStr_140859020(void* ent, const char* str);
bool Ent_QueryBoolByStr_140867E00(void* ent, const char* str);
bool Ent_QueryBoolByStr_14086EAB0(void* ent, const char* str);
bool Ent_QueryBoolByStr_140871770(void* ent, const char* str);
const char* Ent_QueryStrByInt_1407CB070(void* ent, s32 idx);
const char* Ent_QueryStrByInt_1407CE310(void* ent, s32 idx);
const char* Ent_QueryStrByInt_140875DE0(void* ent, s32 idx);
const char* Ent_QueryStrByInt_14087A750(void* ent, s32 idx);
bool Ent_QueryBoolByEnt_CEG(void* ent, void* other);
}

static FORCEINLINE s32 SQ_CheckErr_CEG(SQVM_CEG* vm, s32 retCount)
{
    SQSharedState_CEG* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQ_ReportError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQ_ArgToInt_CEG(const SQObject_CEG* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

template<class Query>
static FORCEINLINE s32 SQ_QueryStr(SQVM_CEG* vm, Query query)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    sq_pushstring_141061A50(vm, query(ent), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

template<class Query>
static FORCEINLINE s32 SQ_QueryBool(SQVM_CEG* vm, Query query)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    sq_pushbool_141061CD0(vm, query(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

template<class Query, class Push>
static FORCEINLINE s32 SQ_QueryPtr(SQVM_CEG* vm, Query query, Push push)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    push(vm, query(ent));
    return SQ_CheckErr_CEG(vm, 1);
}

template<class Query>
static FORCEINLINE s32 SQ_QueryBoolByStr(SQVM_CEG* vm, Query query)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    const char* s = vm->m_pStackBase[1].m_pString->m_szText;
    sq_pushbool_141061CD0(vm, query(ent, s));
    return SQ_CheckErr_CEG(vm, 1);
}

template<class Query>
static FORCEINLINE s32 SQ_QueryBoolByInt(SQVM_CEG* vm, Query query)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushbool_141061CD0(vm, query(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

template<class Query>
static FORCEINLINE s32 SQ_QueryAsset(SQVM_CEG* vm, Query query)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    const char* outStr;
    const char** pStr = query(ent, &outStr);
    sq_pushasset_141061B50(vm, *pStr, -1);
    return SQ_CheckErr_CEG(vm, 1);
}

template<class Query, class Push>
static FORCEINLINE s32 SQ_QueryPtrByInt(SQVM_CEG* vm, Query query, Push push)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    push(vm, query(ent, idx));
    return SQ_CheckErr_CEG(vm, 1);
}

template<class Query>
static FORCEINLINE s32 SQ_QueryStrByInt(SQVM_CEG* vm, Query query)
{
    void* ent;
    if (!sq_getentity_1410586E0(vm, &ent))
        return -1;
    s32 idx = SQ_ArgToInt_CEG(&vm->m_pStackBase[1]);
    sq_pushstring_141061A50(vm, query(ent, idx), -1);
    return SQ_CheckErr_CEG(vm, 1);
}

extern "C" {

// @decomp va=0x14069c560 symbol=SQ_ClientEnt_str0_69c560 status=cleaned name=sub_14069c560 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_69c560(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1405B90F0);
}

// @decomp va=0x14069c5f0 symbol=SQ_ClientEnt_bool0_69c5f0 status=cleaned name=sub_14069c5f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69c5f0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140693C30);
}

// @decomp va=0x14069c9d0 symbol=SQ_ClientEnt_str0_69c9d0 status=cleaned name=sub_14069c9d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_69c9d0(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1408839F0);
}

// @decomp va=0x14069d440 symbol=SQ_ClientEnt_bool0_69d440 status=cleaned name=sub_14069d440 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69d440(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140867C60);
}

// @decomp va=0x14069d790 symbol=SQ_ClientEnt_str0_69d790 status=cleaned name=sub_14069d790 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_69d790(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1408717A0);
}

// @decomp va=0x14069d820 symbol=SQ_ClientEnt_ptr0_69d820 status=cleaned name=sub_14069d820 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69d820(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140870D60, sq_pushentity_1405A90B0);
}

// @decomp va=0x14069db60 symbol=SQ_ClientEnt_str0_69db60 status=cleaned name=sub_14069db60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_69db60(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1405AA3B0);
}

// @decomp va=0x14069dbf0 symbol=SQ_ClientEnt_str0_69dbf0 status=cleaned name=sub_14069dbf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_69dbf0(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1405AA3A0);
}

// @decomp va=0x14069e0f0 symbol=SQ_ClientEnt_bool_str1_69e0f0 status=cleaned name=sub_14069e0f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_69e0f0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByStr(vm, Ent_QueryBoolByStr_14086EAB0);
}

// @decomp va=0x14069e2c0 symbol=SQ_ClientEnt_bool_int1_69e2c0 status=cleaned name=sub_14069e2c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_69e2c0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_14086E7D0);
}

// @decomp va=0x14069e340 symbol=SQ_ClientEnt_bool_int1_69e340 status=cleaned name=sub_14069e340 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_69e340(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_14086E7C0);
}

// @decomp va=0x14069e3c0 symbol=SQ_ClientEnt_bool_int1_69e3c0 status=cleaned name=sub_14069e3c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_69e3c0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_14086E7B0);
}

// @decomp va=0x14069e440 symbol=SQ_ClientEnt_bool_int1_69e440 status=cleaned name=sub_14069e440 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_69e440(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_14086E7A0);
}

// @decomp va=0x14069e5c0 symbol=SQ_ClientEnt_bool0_69e5c0 status=cleaned name=sub_14069e5c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69e5c0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA320);
}

// @decomp va=0x14069e620 symbol=SQ_ClientEnt_bool0_69e620 status=cleaned name=sub_14069e620 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69e620(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA2F0);
}

// @decomp va=0x14069e730 symbol=SQ_ClientEnt_bool0_69e730 status=cleaned name=sub_14069e730 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69e730(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA2D0);
}

// @decomp va=0x14069e790 symbol=SQ_ClientEnt_bool0_69e790 status=cleaned name=sub_14069e790 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69e790(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA2C0);
}

// @decomp va=0x14069e950 symbol=SQ_ClientEnt_ptr0_69e950 status=cleaned name=sub_14069e950 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69e950(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14086D0D0, sq_pushentity_1405A90B0);
}

// @decomp va=0x14069ea90 symbol=SQ_ClientEnt_bool0_69ea90 status=cleaned name=sub_14069ea90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ea90(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1408717D0);
}

// @decomp va=0x14069eaf0 symbol=SQ_ClientEnt_bool0_69eaf0 status=cleaned name=sub_14069eaf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69eaf0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA260);
}

// @decomp va=0x14069eb50 symbol=SQ_ClientEnt_bool0_69eb50 status=cleaned name=sub_14069eb50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69eb50(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA240);
}

// @decomp va=0x14069ebb0 symbol=SQ_ClientEnt_bool0_69ebb0 status=cleaned name=sub_14069ebb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ebb0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1404FE47C);
}

// @decomp va=0x14069ecd0 symbol=SQ_ClientEnt_bool0_69ecd0 status=cleaned name=sub_14069ecd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ecd0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140869630);
}

// @decomp va=0x14069ed30 symbol=SQ_ClientEnt_bool0_69ed30 status=cleaned name=sub_14069ed30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ed30(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14086BFA0);
}

// @decomp va=0x14069ed90 symbol=SQ_ClientEnt_bool0_69ed90 status=cleaned name=sub_14069ed90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ed90(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14086BFB0);
}

// @decomp va=0x14069edf0 symbol=SQ_ClientEnt_bool0_69edf0 status=cleaned name=sub_14069edf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69edf0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14086B940);
}

// @decomp va=0x14069f110 symbol=SQ_ClientEnt_bool0_69f110 status=cleaned name=sub_14069f110 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69f110(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA210);
}

// @decomp va=0x14069f2d0 symbol=SQ_ClientEnt_bool0_69f2d0 status=cleaned name=sub_14069f2d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69f2d0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA1E0);
}

// @decomp va=0x14069f330 symbol=SQ_ClientEnt_bool_int1_69f330 status=cleaned name=sub_14069f330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_69f330(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_14066F9A0);
}

// @decomp va=0x14069f5c0 symbol=SQ_ClientEnt_ptr0_69f5c0 status=cleaned name=sub_14069f5c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69f5c0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1405AA180, sq_pushentity_1405A90B0);
}

// @decomp va=0x14069f830 symbol=SQ_ClientEnt_ptr0_69f830 status=cleaned name=sub_14069f830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69f830(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14086B1C0, sq_pushentity_1405A90B0);
}

// @decomp va=0x14069fe10 symbol=SQ_ClientEnt_ptr0_69fe10 status=cleaned name=sub_14069fe10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69fe10(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140870AC0, sq_pushentity_1405A90B0);
}

// @decomp va=0x14069fe70 symbol=SQ_ClientEnt_ptr0_69fe70 status=cleaned name=sub_14069fe70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_69fe70(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140870A90, sq_pushentity_1405A90B0);
}

// @decomp va=0x14069fed0 symbol=SQ_ClientEnt_bool0_69fed0 status=cleaned name=sub_14069fed0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69fed0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140869E40);
}

// @decomp va=0x14069ff30 symbol=SQ_ClientEnt_bool0_69ff30 status=cleaned name=sub_14069ff30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ff30(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140869DE0);
}

// @decomp va=0x14069ff90 symbol=SQ_ClientEnt_bool0_69ff90 status=cleaned name=sub_14069ff90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69ff90(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140869DA0);
}

// @decomp va=0x14069fff0 symbol=SQ_ClientEnt_bool0_69fff0 status=cleaned name=sub_14069fff0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_69fff0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140869D50);
}

// @decomp va=0x1406a0050 symbol=SQ_ClientEnt_ptr0_6a0050 status=cleaned name=sub_1406a0050 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a0050(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140858E20, sq_pushentity_141061D30);
}

// @decomp va=0x1406a00b0 symbol=SQ_ClientEnt_ptr0_6a00b0 status=cleaned name=sub_1406a00b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a00b0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140858E10, sq_pushentity_141061D30);
}

// @decomp va=0x1406a0710 symbol=SQ_ClientEnt_ptr0_6a0710 status=cleaned name=sub_1406a0710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a0710(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140681330, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a0840 symbol=SQ_ClientEnt_bool0_6a0840 status=cleaned name=sub_1406a0840 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a0840(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140869300);
}

// @decomp va=0x1406a08a0 symbol=SQ_ClientEnt_bool0_6a08a0 status=cleaned name=sub_1406a08a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a08a0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1408692D0);
}

// @decomp va=0x1406a0900 symbol=SQ_ClientEnt_bool0_6a0900 status=cleaned name=sub_1406a0900 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a0900(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1408692A0);
}

// @decomp va=0x1406a0960 symbol=SQ_ClientEnt_bool0_6a0960 status=cleaned name=sub_1406a0960 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a0960(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140869210);
}

// @decomp va=0x1406a0f20 symbol=SQ_ClientEnt_ptr0_6a0f20 status=cleaned name=sub_1406a0f20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a0f20(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140868C20, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a1150 symbol=SQ_ClientEnt_bool0_6a1150 status=cleaned name=sub_1406a1150 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1150(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14085E8B0);
}

// @decomp va=0x1406a1210 symbol=SQ_ClientEnt_bool0_6a1210 status=cleaned name=sub_1406a1210 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1210(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14085E890);
}

// @decomp va=0x1406a13f0 symbol=SQ_ClientEnt_ptr0_6a13f0 status=cleaned name=sub_1406a13f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a13f0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1408686F0, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a1530 symbol=SQ_ClientEnt_bool0_6a1530 status=cleaned name=sub_1406a1530 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1530(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1408683A0);
}

// @decomp va=0x1406a1590 symbol=SQ_ClientEnt_bool0_6a1590 status=cleaned name=sub_1406a1590 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1590(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140868390);
}

// @decomp va=0x1406a16b0 symbol=SQ_ClientEnt_bool0_6a16b0 status=cleaned name=sub_1406a16b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a16b0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14086B8F0);
}

// @decomp va=0x1406a1710 symbol=SQ_ClientEnt_bool0_6a1710 status=cleaned name=sub_1406a1710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1710(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1404C95E0);
}

// @decomp va=0x1406a1770 symbol=SQ_ClientEnt_bool0_6a1770 status=cleaned name=sub_1406a1770 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1770(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14066CE30);
}

// @decomp va=0x1406a1830 symbol=SQ_ClientEnt_ptr0_6a1830 status=cleaned name=sub_1406a1830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a1830(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14066CF20, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a1940 symbol=SQ_ClientEnt_bool0_6a1940 status=cleaned name=sub_1406a1940 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1940(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA090);
}

// @decomp va=0x1406a1ac0 symbol=SQ_ClientEnt_bool0_6a1ac0 status=cleaned name=sub_1406a1ac0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1ac0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1408710B0);
}

// @decomp va=0x1406a1bf0 symbol=SQ_ClientEnt_bool0_6a1bf0 status=cleaned name=sub_1406a1bf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1bf0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140871080);
}

// @decomp va=0x1406a1f70 symbol=SQ_ClientEnt_bool0_6a1f70 status=cleaned name=sub_1406a1f70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1f70(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140871000);
}

// @decomp va=0x1406a1fd0 symbol=SQ_ClientEnt_bool0_6a1fd0 status=cleaned name=sub_1406a1fd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a1fd0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140870FF0);
}

// @decomp va=0x1406a22f0 symbol=SQ_ClientEnt_bool0_6a22f0 status=cleaned name=sub_1406a22f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a22f0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA390);
}

// @decomp va=0x1406a2350 symbol=SQ_ClientEnt_bool0_6a2350 status=cleaned name=sub_1406a2350 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2350(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14086C6B0);
}

// @decomp va=0x1406a23b0 symbol=SQ_ClientEnt_bool0_6a23b0 status=cleaned name=sub_1406a23b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a23b0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14086C610);
}

// @decomp va=0x1406a2410 symbol=SQ_ClientEnt_bool0_6a2410 status=cleaned name=sub_1406a2410 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2410(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA070);
}

// @decomp va=0x1406a2470 symbol=SQ_ClientEnt_bool0_6a2470 status=cleaned name=sub_1406a2470 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2470(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA060);
}

// @decomp va=0x1406a24d0 symbol=SQ_ClientEnt_bool0_6a24d0 status=cleaned name=sub_1406a24d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a24d0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA050);
}

// @decomp va=0x1406a2530 symbol=SQ_ClientEnt_bool0_6a2530 status=cleaned name=sub_1406a2530 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2530(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA040);
}

// @decomp va=0x1406a2590 symbol=SQ_ClientEnt_bool0_6a2590 status=cleaned name=sub_1406a2590 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2590(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA030);
}

// @decomp va=0x1406a25f0 symbol=SQ_ClientEnt_bool0_6a25f0 status=cleaned name=sub_1406a25f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a25f0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140866600);
}

// @decomp va=0x1406a2650 symbol=SQ_ClientEnt_bool0_6a2650 status=cleaned name=sub_1406a2650 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2650(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1408665A0);
}

// @decomp va=0x1406a26b0 symbol=SQ_ClientEnt_ptr0_6a26b0 status=cleaned name=sub_1406a26b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a26b0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14085E9B0, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a2710 symbol=SQ_ClientEnt_bool0_6a2710 status=cleaned name=sub_1406a2710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2710(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14067B850);
}

// @decomp va=0x1406a2770 symbol=SQ_ClientEnt_bool0_6a2770 status=cleaned name=sub_1406a2770 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2770(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14067B840);
}

// @decomp va=0x1406a27d0 symbol=SQ_ClientEnt_bool0_6a27d0 status=cleaned name=sub_1406a27d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a27d0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14067B810);
}

// @decomp va=0x1406a2830 symbol=SQ_ClientEnt_bool0_6a2830 status=cleaned name=sub_1406a2830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2830(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14067B800);
}

// @decomp va=0x1406a2890 symbol=SQ_ClientEnt_bool0_6a2890 status=cleaned name=sub_1406a2890 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a2890(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14067B820);
}

// @decomp va=0x1406a3150 symbol=SQ_ClientEnt_ptr0_6a3150 status=cleaned name=sub_1406a3150 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a3150(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140867FC0, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a31b0 symbol=SQ_ClientEnt_ptr0_6a31b0 status=cleaned name=sub_1406a31b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a31b0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140867F90, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a32c0 symbol=SQ_ClientEnt_ptr0_6a32c0 status=cleaned name=sub_1406a32c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a32c0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14067B450, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a3750 symbol=SQ_ClientEnt_bool_str1_6a3750 status=cleaned name=sub_1406a3750 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6a3750(SQVM_CEG* vm)
{
    return SQ_QueryBoolByStr(vm, Ent_QueryBoolByStr_140867E00);
}

// @decomp va=0x1406a37c0 symbol=SQ_ClientEnt_str0_6a37c0 status=cleaned name=sub_1406a37c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a37c0(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_140867C90);
}

// @decomp va=0x1406a3850 symbol=SQ_ClientEnt_str0_6a3850 status=cleaned name=sub_1406a3850 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a3850(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_140867D40);
}

// @decomp va=0x1406a38e0 symbol=SQ_ClientEnt_asset0_6a38e0 status=cleaned name=sub_1406a38e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6a38e0(SQVM_CEG* vm)
{
    return SQ_QueryAsset(vm, Ent_QueryAsset_140867CB0);
}

// @decomp va=0x1406a3970 symbol=SQ_ClientEnt_asset0_6a3970 status=cleaned name=sub_1406a3970 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6a3970(SQVM_CEG* vm)
{
    return SQ_QueryAsset(vm, Ent_QueryAsset_140867C70);
}

// @decomp va=0x1406a3a00 symbol=SQ_ClientEnt_asset0_6a3a00 status=cleaned name=sub_1406a3a00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6a3a00(SQVM_CEG* vm)
{
    return SQ_QueryAsset(vm, Ent_QueryAsset_140867D60);
}

// @decomp va=0x1406a3bc0 symbol=SQ_ClientEnt_bool_str1_6a3bc0 status=cleaned name=sub_1406a3bc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6a3bc0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByStr(vm, Ent_QueryBoolByStr_140859020);
}

// @decomp va=0x1406a3c30 symbol=SQ_ClientEnt_ptr0_6a3c30 status=cleaned name=sub_1406a3c30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a3c30(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140856460, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a3d40 symbol=SQ_ClientEnt_bool_str1_6a3d40 status=cleaned name=sub_1406a3d40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6a3d40(SQVM_CEG* vm)
{
    return SQ_QueryBoolByStr(vm, Ent_QueryBoolByStr_140871770);
}

// @decomp va=0x1406a3f70 symbol=SQ_ClientEnt_str0_6a3f70 status=cleaned name=sub_1406a3f70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a3f70(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_140686240);
}

// @decomp va=0x1406a4000 symbol=SQ_ClientEnt_str0_6a4000 status=cleaned name=sub_1406a4000 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4000(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_140686230);
}

// @decomp va=0x1406a4090 symbol=SQ_ClientEnt_str0_6a4090 status=cleaned name=sub_1406a4090 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4090(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_140686200);
}

// @decomp va=0x1406a4120 symbol=SQ_ClientEnt_str0_6a4120 status=cleaned name=sub_1406a4120 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4120(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1406861D0);
}

// @decomp va=0x1406a41b0 symbol=SQ_ClientEnt_str0_6a41b0 status=cleaned name=sub_1406a41b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a41b0(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1406861A0);
}

// @decomp va=0x1406a43a0 symbol=SQ_ClientEnt_bool0_6a43a0 status=cleaned name=sub_1406a43a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a43a0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14085FAF0);
}

// @decomp va=0x1406a4970 symbol=SQ_ClientEnt_ptr0_6a4970 status=cleaned name=sub_1406a4970 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a4970(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140856430, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a49d0 symbol=SQ_ClientEnt_bool0_6a49d0 status=cleaned name=sub_1406a49d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a49d0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14066D670);
}

// @decomp va=0x1406a4a30 symbol=SQ_ClientEnt_str0_6a4a30 status=cleaned name=sub_1406a4a30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4a30(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_14066D650);
}

// @decomp va=0x1406a4ac0 symbol=SQ_ClientEnt_str0_6a4ac0 status=cleaned name=sub_1406a4ac0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4ac0(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_14066D620);
}

// @decomp va=0x1406a4b50 symbol=SQ_ClientEnt_str0_6a4b50 status=cleaned name=sub_1406a4b50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4b50(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_14066D5A0);
}

// @decomp va=0x1406a4be0 symbol=SQ_ClientEnt_str0_6a4be0 status=cleaned name=sub_1406a4be0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6a4be0(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_14066D600);
}

// @decomp va=0x1406a4c70 symbol=SQ_ClientEnt_ptr0_6a4c70 status=cleaned name=sub_1406a4c70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a4c70(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14085F360, sq_pushentity_141061D30);
}

// @decomp va=0x1406a4cd0 symbol=SQ_ClientEnt_bool0_6a4cd0 status=cleaned name=sub_1406a4cd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a4cd0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14085F330);
}

// @decomp va=0x1406a4e20 symbol=SQ_ClientEnt_ptr0_6a4e20 status=cleaned name=sub_1406a4e20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a4e20(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14085F010, sq_pushentity_141061D30);
}

// @decomp va=0x1406a4e80 symbol=SQ_ClientEnt_ptr0_6a4e80 status=cleaned name=sub_1406a4e80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a4e80(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14085EF20, sq_pushentity_141061D30);
}

// @decomp va=0x1406a52d0 symbol=SQ_ClientEnt_ptr0_6a52d0 status=cleaned name=sub_1406a52d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a52d0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14067E620, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a53a0 symbol=SQ_ClientEnt_bool0_6a53a0 status=cleaned name=sub_1406a53a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a53a0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14067B410);
}

// @decomp va=0x1406a5400 symbol=SQ_ClientEnt_bool0_6a5400 status=cleaned name=sub_1406a5400 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a5400(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405AA380);
}

// @decomp va=0x1406a5610 symbol=SQ_ClientEnt_bool0_6a5610 status=cleaned name=sub_1406a5610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a5610(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14067B4A0);
}

// @decomp va=0x1406a5710 symbol=SQ_ClientEnt_bool0_6a5710 status=cleaned name=sub_1406a5710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a5710(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14067B400);
}

// @decomp va=0x1406a5870 symbol=SQ_ClientEnt_bool0_6a5870 status=cleaned name=sub_1406a5870 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a5870(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1401F9930);
}

// @decomp va=0x1406a5c10 symbol=SQ_ClientEnt_ptr0_6a5c10 status=cleaned name=sub_1406a5c10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a5c10(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14067B350, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a5d40 symbol=SQ_ClientEnt_ptr0_6a5d40 status=cleaned name=sub_1406a5d40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a5d40(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1406782D0, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a5da0 symbol=SQ_ClientEnt_ptr0_6a5da0 status=cleaned name=sub_1406a5da0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a5da0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140869CB0, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a5f50 symbol=SQ_ClientEnt_ptr0_6a5f50 status=cleaned name=sub_1406a5f50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a5f50(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14063FA80, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a6110 symbol=SQ_ClientEnt_bool0_6a6110 status=cleaned name=sub_1406a6110 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a6110(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14063E9C0);
}

// @decomp va=0x1406a68d0 symbol=SQ_ClientEnt_bool0_6a68d0 status=cleaned name=sub_1406a68d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a68d0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407DD0A0);
}

// @decomp va=0x1406a6be0 symbol=SQ_ClientEnt_bool_str1_6a6be0 status=cleaned name=sub_1406a6be0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6a6be0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByStr(vm, Ent_QueryBoolByStr_1407DCC30);
}

// @decomp va=0x1406a6c50 symbol=SQ_ClientEnt_bool0_6a6c50 status=cleaned name=sub_1406a6c50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a6c50(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140611970);
}

// @decomp va=0x1406a6d80 symbol=SQ_ClientEnt_bool_int1_6a6d80 status=cleaned name=sub_1406a6d80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6a6d80(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_1407DC840);
}

// @decomp va=0x1406a6ea0 symbol=SQ_ClientEnt_bool0_6a6ea0 status=cleaned name=sub_1406a6ea0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a6ea0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D4C30);
}

// @decomp va=0x1406a72d0 symbol=SQ_ClientEnt_ptr0_6a72d0 status=cleaned name=sub_1406a72d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a72d0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1407DBAD0, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a7330 symbol=SQ_ClientEnt_ptr0_6a7330 status=cleaned name=sub_1406a7330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a7330(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1407DB980, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a80b0 symbol=SQ_ClientEnt_bool_int1_6a80b0 status=cleaned name=sub_1406a80b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6a80b0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_1407D5780);
}

// @decomp va=0x1406a82d0 symbol=SQ_ClientEnt_bool_int1_6a82d0 status=cleaned name=sub_1406a82d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6a82d0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_140619C70);
}

// @decomp va=0x1406a8c70 symbol=SQ_ClientEnt_bool_int1_6a8c70 status=cleaned name=sub_1406a8c70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6a8c70(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_1407D50D0);
}

// @decomp va=0x1406a8cf0 symbol=SQ_ClientEnt_bool_int1_6a8cf0 status=cleaned name=sub_1406a8cf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6a8cf0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_1407D5090);
}

// @decomp va=0x1406a9170 symbol=SQ_ClientEnt_bool0_6a9170 status=cleaned name=sub_1406a9170 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9170(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D4F40);
}

// @decomp va=0x1406a93e0 symbol=SQ_ClientEnt_bool0_6a93e0 status=cleaned name=sub_1406a93e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a93e0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D4E10);
}

// @decomp va=0x1406a9440 symbol=SQ_ClientEnt_bool0_6a9440 status=cleaned name=sub_1406a9440 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9440(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D4E00);
}

// @decomp va=0x1406a96d0 symbol=SQ_ClientEnt_bool0_6a96d0 status=cleaned name=sub_1406a96d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a96d0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1403CC5E8);
}

// @decomp va=0x1406a9730 symbol=SQ_ClientEnt_bool0_6a9730 status=cleaned name=sub_1406a9730 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9730(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1403CC3E4);
}

// @decomp va=0x1406a9790 symbol=SQ_ClientEnt_bool0_6a9790 status=cleaned name=sub_1406a9790 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9790(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1403CC3B8);
}

// @decomp va=0x1406a97f0 symbol=SQ_ClientEnt_bool0_6a97f0 status=cleaned name=sub_1406a97f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a97f0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1403CC5BC);
}

// @decomp va=0x1406a9850 symbol=SQ_ClientEnt_bool0_6a9850 status=cleaned name=sub_1406a9850 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9850(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1403D0634);
}

// @decomp va=0x1406a98b0 symbol=SQ_ClientEnt_bool0_6a98b0 status=cleaned name=sub_1406a98b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a98b0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1404D61B8);
}

// @decomp va=0x1406a9910 symbol=SQ_ClientEnt_bool0_6a9910 status=cleaned name=sub_1406a9910 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9910(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1406BD578);
}

// @decomp va=0x1406a9970 symbol=SQ_ClientEnt_bool0_6a9970 status=cleaned name=sub_1406a9970 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9970(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1403D05A4);
}

// @decomp va=0x1406a99d0 symbol=SQ_ClientEnt_bool0_6a99d0 status=cleaned name=sub_1406a99d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a99d0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1403D0628);
}

// @decomp va=0x1406a9a30 symbol=SQ_ClientEnt_bool0_6a9a30 status=cleaned name=sub_1406a9a30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9a30(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1406BD800);
}

// @decomp va=0x1406a9a90 symbol=SQ_ClientEnt_bool0_6a9a90 status=cleaned name=sub_1406a9a90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9a90(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D9D70);
}

// @decomp va=0x1406a9af0 symbol=SQ_ClientEnt_ptr0_6a9af0 status=cleaned name=sub_1406a9af0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6a9af0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1405A9520, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406a9b50 symbol=SQ_ClientEnt_bool0_6a9b50 status=cleaned name=sub_1406a9b50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9b50(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D9D30);
}

// @decomp va=0x1406a9ef0 symbol=SQ_ClientEnt_bool0_6a9ef0 status=cleaned name=sub_1406a9ef0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9ef0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407DACE0);
}

// @decomp va=0x1406a9f50 symbol=SQ_ClientEnt_bool0_6a9f50 status=cleaned name=sub_1406a9f50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9f50(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1406258B0);
}

// @decomp va=0x1406a9fb0 symbol=SQ_ClientEnt_bool0_6a9fb0 status=cleaned name=sub_1406a9fb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6a9fb0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407DAC40);
}

// @decomp va=0x1406aa1e0 symbol=SQ_ClientEnt_asset0_6aa1e0 status=cleaned name=sub_1406aa1e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6aa1e0(SQVM_CEG* vm)
{
    return SQ_QueryAsset(vm, Ent_QueryAsset_1407D9CC0);
}

// @decomp va=0x1406aa450 symbol=SQ_ClientEnt_bool0_6aa450 status=cleaned name=sub_1406aa450 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa450(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D9D20);
}

// @decomp va=0x1406aa5b0 symbol=SQ_ClientEnt_ptr0_6aa5b0 status=cleaned name=sub_1406aa5b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aa5b0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1405A9930, sq_pushentity_141061D30);
}

// @decomp va=0x1406aa610 symbol=SQ_ClientEnt_ptr0_6aa610 status=cleaned name=sub_1406aa610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aa610(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1405A9910, sq_pushentity_141061D30);
}

// @decomp va=0x1406aa670 symbol=SQ_ClientEnt_bool0_6aa670 status=cleaned name=sub_1406aa670 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa670(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1406BD5CC);
}

// @decomp va=0x1406aa6d0 symbol=SQ_ClientEnt_bool0_6aa6d0 status=cleaned name=sub_1406aa6d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa6d0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1403CC338);
}

// @decomp va=0x1406aa730 symbol=SQ_ClientEnt_bool0_6aa730 status=cleaned name=sub_1406aa730 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa730(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1406BD758);
}

// @decomp va=0x1406aa790 symbol=SQ_ClientEnt_bool0_6aa790 status=cleaned name=sub_1406aa790 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa790(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405A9550);
}

// @decomp va=0x1406aa7f0 symbol=SQ_ClientEnt_bool0_6aa7f0 status=cleaned name=sub_1406aa7f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa7f0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1406BD764);
}

// @decomp va=0x1406aa850 symbol=SQ_ClientEnt_bool0_6aa850 status=cleaned name=sub_1406aa850 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aa850(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1403CC32C);
}

// @decomp va=0x1406aa8b0 symbol=SQ_ClientEnt_ptr0_6aa8b0 status=cleaned name=sub_1406aa8b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aa8b0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140624400, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406aa9e0 symbol=SQ_ClientEnt_str0_6aa9e0 status=cleaned name=sub_1406aa9e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6aa9e0(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1407D9440);
}

// @decomp va=0x1406aaa70 symbol=SQ_ClientEnt_ptr0_6aaa70 status=cleaned name=sub_1406aaa70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aaa70(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1407D9450, sq_pushentity_1405A8FB0);
}

// @decomp va=0x1406aaad0 symbol=SQ_ClientEnt_bool0_6aaad0 status=cleaned name=sub_1406aaad0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6aaad0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D93E0);
}

// @decomp va=0x1406aaca0 symbol=SQ_ClientEnt_bool_str1_6aaca0 status=cleaned name=sub_1406aaca0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6aaca0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByStr(vm, Ent_QueryBoolByStr_1407D65A0);
}

// @decomp va=0x1406aad10 symbol=SQ_ClientEnt_str0_6aad10 status=cleaned name=sub_1406aad10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6aad10(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1407D6540);
}

// @decomp va=0x1406aaf60 symbol=SQ_ClientEnt_asset0_6aaf60 status=cleaned name=sub_1406aaf60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6aaf60(SQVM_CEG* vm)
{
    return SQ_QueryAsset(vm, Ent_QueryAsset_1407D61A0);
}

// @decomp va=0x1406ab050 symbol=SQ_ClientEnt_asset0_6ab050 status=cleaned name=sub_1406ab050 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6ab050(SQVM_CEG* vm)
{
    return SQ_QueryAsset(vm, Ent_QueryAsset_1407D60F0);
}

// @decomp va=0x1406ab140 symbol=SQ_ClientEnt_asset0_6ab140 status=cleaned name=sub_1406ab140 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6ab140(SQVM_CEG* vm)
{
    return SQ_QueryAsset(vm, Ent_QueryAsset_1407D6040);
}

// @decomp va=0x1406ab2f0 symbol=SQ_ClientEnt_str0_6ab2f0 status=cleaned name=sub_1406ab2f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab2f0(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1405A9980);
}

// @decomp va=0x1406ab410 symbol=SQ_ClientEnt_str0_6ab410 status=cleaned name=sub_1406ab410 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab410(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1407DB670);
}

// @decomp va=0x1406ab500 symbol=SQ_ClientEnt_str0_6ab500 status=cleaned name=sub_1406ab500 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab500(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1407DB550);
}

// @decomp va=0x1406ab590 symbol=SQ_ClientEnt_str0_6ab590 status=cleaned name=sub_1406ab590 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab590(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1405A9970);
}

// @decomp va=0x1406ab620 symbol=SQ_ClientEnt_str0_6ab620 status=cleaned name=sub_1406ab620 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab620(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1403CC494);
}

// @decomp va=0x1406ab6b0 symbol=SQ_ClientEnt_ptr0_6ab6b0 status=cleaned name=sub_1406ab6b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ab6b0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140620960, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406ab710 symbol=SQ_ClientEnt_str0_6ab710 status=cleaned name=sub_1406ab710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab710(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_140620900);
}

// @decomp va=0x1406ab7a0 symbol=SQ_ClientEnt_str0_6ab7a0 status=cleaned name=sub_1406ab7a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ab7a0(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1404D629C);
}

// @decomp va=0x1406ab830 symbol=SQ_ClientEnt_bool_str1_6ab830 status=cleaned name=sub_1406ab830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6ab830(SQVM_CEG* vm)
{
    return SQ_QueryBoolByStr(vm, Ent_QueryBoolByStr_1407DBFE0);
}

// @decomp va=0x1406abab0 symbol=SQ_ClientEnt_bool0_6abab0 status=cleaned name=sub_1406abab0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6abab0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D9630);
}

// @decomp va=0x1406ac000 symbol=SQ_ClientEnt_ptr0_6ac000 status=cleaned name=sub_1406ac000 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ac000(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1405A95F0, sq_pushentity_141061D30);
}

// @decomp va=0x1406ac060 symbol=SQ_ClientEnt_ptr0_6ac060 status=cleaned name=sub_1406ac060 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ac060(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1405A95C0, sq_pushentity_141061D30);
}

// @decomp va=0x1406ac0c0 symbol=SQ_ClientEnt_ptr0_6ac0c0 status=cleaned name=sub_1406ac0c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ac0c0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1405A9590, sq_pushentity_141061D30);
}

// @decomp va=0x1406ac670 symbol=SQ_ClientEnt_str0_6ac670 status=cleaned name=sub_1406ac670 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6ac670(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1407D8710);
}

// @decomp va=0x1406ac700 symbol=SQ_ClientEnt_ptr0_6ac700 status=cleaned name=sub_1406ac700 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ac700(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1407D86E0, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406acbd0 symbol=SQ_ClientEnt_ptr0_6acbd0 status=cleaned name=sub_1406acbd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6acbd0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1405A93D0, sq_pushentity_141061D30);
}

// @decomp va=0x1406acc30 symbol=SQ_ClientEnt_bool0_6acc30 status=cleaned name=sub_1406acc30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6acc30(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14061A3D0);
}

// @decomp va=0x1406acc90 symbol=SQ_ClientEnt_bool0_6acc90 status=cleaned name=sub_1406acc90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6acc90(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14061A3C0);
}

// @decomp va=0x1406accf0 symbol=SQ_ClientEnt_ptr0_6accf0 status=cleaned name=sub_1406accf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6accf0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14061F260, sq_pushentity_141061D30);
}

// @decomp va=0x1406acd50 symbol=SQ_ClientEnt_ptr0_6acd50 status=cleaned name=sub_1406acd50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6acd50(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1403CC414, sq_pushentity_141061D30);
}

// @decomp va=0x1406acdb0 symbol=SQ_ClientEnt_bool0_6acdb0 status=cleaned name=sub_1406acdb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6acdb0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_140624430);
}

// @decomp va=0x1406ad5e0 symbol=SQ_ClientEnt_ptr0_6ad5e0 status=cleaned name=sub_1406ad5e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ad5e0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1407D2030, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406ad920 symbol=SQ_ClientEnt_bool0_6ad920 status=cleaned name=sub_1406ad920 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ad920(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D1F90);
}

// @decomp va=0x1406ad980 symbol=SQ_ClientEnt_ptr0_6ad980 status=cleaned name=sub_1406ad980 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6ad980(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1407D1E50, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406ad9e0 symbol=SQ_ClientEnt_bool0_6ad9e0 status=cleaned name=sub_1406ad9e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ad9e0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1404E1C84);
}

// @decomp va=0x1406ada40 symbol=SQ_ClientEnt_bool0_6ada40 status=cleaned name=sub_1406ada40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ada40(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1404E1C9C);
}

// @decomp va=0x1406ae1f0 symbol=SQ_ClientEnt_bool0_6ae1f0 status=cleaned name=sub_1406ae1f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae1f0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D1A40);
}

// @decomp va=0x1406ae250 symbol=SQ_ClientEnt_bool0_6ae250 status=cleaned name=sub_1406ae250 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae250(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D1A30);
}

// @decomp va=0x1406ae2b0 symbol=SQ_ClientEnt_bool0_6ae2b0 status=cleaned name=sub_1406ae2b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae2b0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D1A20);
}

// @decomp va=0x1406ae310 symbol=SQ_ClientEnt_bool0_6ae310 status=cleaned name=sub_1406ae310 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae310(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D1A10);
}

// @decomp va=0x1406ae370 symbol=SQ_ClientEnt_bool0_6ae370 status=cleaned name=sub_1406ae370 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae370(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D1A00);
}

// @decomp va=0x1406ae3d0 symbol=SQ_ClientEnt_bool0_6ae3d0 status=cleaned name=sub_1406ae3d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae3d0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D19F0);
}

// @decomp va=0x1406ae430 symbol=SQ_ClientEnt_bool0_6ae430 status=cleaned name=sub_1406ae430 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae430(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D19E0);
}

// @decomp va=0x1406ae490 symbol=SQ_ClientEnt_bool0_6ae490 status=cleaned name=sub_1406ae490 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae490(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D19D0);
}

// @decomp va=0x1406ae4f0 symbol=SQ_ClientEnt_bool0_6ae4f0 status=cleaned name=sub_1406ae4f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae4f0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D19C0);
}

// @decomp va=0x1406ae550 symbol=SQ_ClientEnt_bool0_6ae550 status=cleaned name=sub_1406ae550 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae550(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D19B0);
}

// @decomp va=0x1406ae5b0 symbol=SQ_ClientEnt_bool0_6ae5b0 status=cleaned name=sub_1406ae5b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae5b0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D1990);
}

// @decomp va=0x1406ae610 symbol=SQ_ClientEnt_bool0_6ae610 status=cleaned name=sub_1406ae610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae610(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D1980);
}

// @decomp va=0x1406ae670 symbol=SQ_ClientEnt_bool0_6ae670 status=cleaned name=sub_1406ae670 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6ae670(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407D1970);
}

// @decomp va=0x1406ae6d0 symbol=SQ_ClientEnt_bool_int1_6ae6d0 status=cleaned name=sub_1406ae6d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_6ae6d0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_1407CE9B0);
}

// @decomp va=0x1406ae970 symbol=SQ_ClientEnt_ptr_int1_6ae970 status=cleaned name=sub_1406ae970 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6ae970(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_1407CF790, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406aea80 symbol=SQ_ClientEnt_ptr_int1_6aea80 status=cleaned name=sub_1406aea80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6aea80(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_1407D0380, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406aeb00 symbol=SQ_ClientEnt_ptr_int1_6aeb00 status=cleaned name=sub_1406aeb00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6aeb00(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_1407D0510, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406aeb80 symbol=SQ_ClientEnt_ptr_int1_6aeb80 status=cleaned name=sub_1406aeb80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6aeb80(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_1407CF4B0, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406aec00 symbol=SQ_ClientEnt_ptr_int1_6aec00 status=cleaned name=sub_1406aec00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6aec00(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_1407CF480, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406aec80 symbol=SQ_ClientEnt_ptr0_6aec80 status=cleaned name=sub_1406aec80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aec80(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1407CF3D0, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406aece0 symbol=SQ_ClientEnt_ptr0_6aece0 status=cleaned name=sub_1406aece0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_6aece0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1407CF3C0, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406aed40 symbol=SQ_ClientEnt_ptr_int1_6aed40 status=cleaned name=sub_1406aed40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6aed40(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_1407CF250, sq_pushentity_1405A90B0);
}

// @decomp va=0x1406afb60 symbol=SQ_ClientEnt_bool_str1_6afb60 status=cleaned name=sub_1406afb60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6afb60(SQVM_CEG* vm)
{
    return SQ_QueryBoolByStr(vm, Ent_QueryBoolByStr_1407C76B0);
}

// @decomp va=0x1406afbd0 symbol=SQ_ClientEnt_bool_str1_6afbd0 status=cleaned name=sub_1406afbd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6afbd0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByStr(vm, Ent_QueryBoolByStr_1407C7640);
}

// @decomp va=0x1406afc40 symbol=SQ_ClientEnt_bool0_6afc40 status=cleaned name=sub_1406afc40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6afc40(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407C1790);
}

// @decomp va=0x1406afe40 symbol=SQ_ClientEnt_str0_6afe40 status=cleaned name=sub_1406afe40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6afe40(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1407C8860);
}

// @decomp va=0x1406b0220 symbol=SQ_ClientEnt_str_int1_6b0220 status=cleaned name=sub_1406b0220 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str_int1_6b0220(SQVM_CEG* vm)
{
    return SQ_QueryStrByInt(vm, Ent_QueryStrByInt_1407CB070);
}

// @decomp va=0x1406b09d0 symbol=SQ_ClientEnt_str_int1_6b09d0 status=cleaned name=sub_1406b09d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str_int1_6b09d0(SQVM_CEG* vm)
{
    return SQ_QueryStrByInt(vm, Ent_QueryStrByInt_1407CE310);
}

// @decomp va=0x1406b0d00 symbol=SQ_ClientEnt_bool0_6b0d00 status=cleaned name=sub_1406b0d00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b0d00(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1403CC20C);
}

// @decomp va=0x1406b0e50 symbol=SQ_ClientEnt_ptr_int1_6b0e50 status=cleaned name=sub_1406b0e50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6b0e50(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_1407C4CA0, sq_pushentity_141061D30);
}

// @decomp va=0x1406b0ed0 symbol=SQ_ClientEnt_ptr_int1_6b0ed0 status=cleaned name=sub_1406b0ed0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6b0ed0(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_1407C4C90, sq_pushentity_141061D30);
}

// @decomp va=0x1406b0f50 symbol=SQ_ClientEnt_ptr_int1_6b0f50 status=cleaned name=sub_1406b0f50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6b0f50(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_1407C4C80, sq_pushentity_141061D30);
}

// @decomp va=0x1406b0fd0 symbol=SQ_ClientEnt_ptr_int1_6b0fd0 status=cleaned name=sub_1406b0fd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6b0fd0(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_1407C4B20, sq_pushentity_141061D30);
}

// @decomp va=0x1406b1050 symbol=SQ_ClientEnt_ptr_int1_6b1050 status=cleaned name=sub_1406b1050 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_6b1050(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_1407C4A70, sq_pushentity_141061D30);
}

// @decomp va=0x1406b10d0 symbol=SQ_ClientEnt_bool0_6b10d0 status=cleaned name=sub_1406b10d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b10d0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405A9AF0);
}

// @decomp va=0x1406b16c0 symbol=SQ_ClientEnt_bool_str1_6b16c0 status=cleaned name=sub_1406b16c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_str1_6b16c0(SQVM_CEG* vm)
{
    return SQ_QueryBoolByStr(vm, Ent_QueryBoolByStr_1407BEF50);
}

// @decomp va=0x1406b19a0 symbol=SQ_ClientEnt_bool0_6b19a0 status=cleaned name=sub_1406b19a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b19a0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407BEDF0);
}

// @decomp va=0x1406b1a00 symbol=SQ_ClientEnt_bool0_6b1a00 status=cleaned name=sub_1406b1a00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b1a00(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405ACED0);
}

// @decomp va=0x1406b1a60 symbol=SQ_ClientEnt_bool0_6b1a60 status=cleaned name=sub_1406b1a60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b1a60(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405ACEC0);
}

// @decomp va=0x1406b1ac0 symbol=SQ_ClientEnt_bool0_6b1ac0 status=cleaned name=sub_1406b1ac0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b1ac0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405ACE30);
}

// @decomp va=0x1406b1b20 symbol=SQ_ClientEnt_asset0_6b1b20 status=cleaned name=sub_1406b1b20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_asset0_6b1b20(SQVM_CEG* vm)
{
    return SQ_QueryAsset(vm, Ent_QueryAsset_1405ACE40);
}

// @decomp va=0x1406b1f50 symbol=SQ_ClientEnt_str0_6b1f50 status=cleaned name=sub_1406b1f50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b1f50(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1405ACDC0);
}

// @decomp va=0x1406b1fe0 symbol=SQ_ClientEnt_str0_6b1fe0 status=cleaned name=sub_1406b1fe0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b1fe0(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1405ACDA0);
}

// @decomp va=0x1406b2070 symbol=SQ_ClientEnt_str0_6b2070 status=cleaned name=sub_1406b2070 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b2070(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1405ACD80);
}

// @decomp va=0x1406b2100 symbol=SQ_ClientEnt_str0_6b2100 status=cleaned name=sub_1406b2100 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b2100(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1405ACD60);
}

// @decomp va=0x1406b2240 symbol=SQ_ClientEnt_str0_6b2240 status=cleaned name=sub_1406b2240 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b2240(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1407BED80);
}

// @decomp va=0x1406b22d0 symbol=SQ_ClientEnt_bool0_6b22d0 status=cleaned name=sub_1406b22d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b22d0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407BE8C0);
}

// @decomp va=0x1406b2330 symbol=SQ_ClientEnt_bool0_6b2330 status=cleaned name=sub_1406b2330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b2330(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407BE910);
}

// @decomp va=0x1406b2390 symbol=SQ_ClientEnt_bool0_6b2390 status=cleaned name=sub_1406b2390 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b2390(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407BE8E0);
}

// @decomp va=0x1406b24a0 symbol=SQ_ClientEnt_bool0_6b24a0 status=cleaned name=sub_1406b24a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_6b24a0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1405ACD20);
}

// @decomp va=0x1406b2500 symbol=SQ_ClientEnt_str0_6b2500 status=cleaned name=sub_1406b2500 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b2500(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1405DDA70);
}

// @decomp va=0x1406b2640 symbol=SQ_ClientEnt_str0_6b2640 status=cleaned name=sub_1406b2640 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_6b2640(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_1405DDAB0);
}

// @decomp va=0x14070bbe0 symbol=SQ_ClientEnt_ptr0_70bbe0 status=cleaned name=sub_14070bbe0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_70bbe0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1406E44D0, sq_pushentity_1405A8FB0);
}

// @decomp va=0x14070be60 symbol=SQ_ClientEnt_ptr0_70be60 status=cleaned name=sub_14070be60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_70be60(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1408B0AF0, sq_pushentity_1405A90B0);
}

// @decomp va=0x14070c640 symbol=SQ_ClientEnt_bool0_70c640 status=cleaned name=sub_14070c640 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_70c640(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1406D9970);
}

// @decomp va=0x14070c6a0 symbol=SQ_ClientEnt_ptr0_70c6a0 status=cleaned name=sub_14070c6a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_70c6a0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1406D7370, sq_pushentity_1405A90B0);
}

// @decomp va=0x14070c700 symbol=SQ_ClientEnt_ptr0_70c700 status=cleaned name=sub_14070c700 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_70c700(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1406D7340, sq_pushentity_1405A90B0);
}

// @decomp va=0x14070c760 symbol=SQ_ClientEnt_bool0_70c760 status=cleaned name=sub_14070c760 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_70c760(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1406D7330);
}

// @decomp va=0x14070cb60 symbol=SQ_ClientEnt_ptr0_70cb60 status=cleaned name=sub_14070cb60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_70cb60(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1406CFCF0, sq_pushentity_1405A90B0);
}

// @decomp va=0x140849c90 symbol=SQ_ClientEnt_ptr0_849c90 status=cleaned name=sub_140849c90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_849c90(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1407F88A0, sq_pushentity_1405A90B0);
}

// @decomp va=0x140849cf0 symbol=SQ_ClientEnt_bool0_849cf0 status=cleaned name=sub_140849cf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_849cf0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407F8880);
}

// @decomp va=0x140849d50 symbol=SQ_ClientEnt_bool0_849d50 status=cleaned name=sub_140849d50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_849d50(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407F88D0);
}

// @decomp va=0x140849f00 symbol=SQ_ClientEnt_ptr0_849f00 status=cleaned name=sub_140849f00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_849f00(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_1407E1900, sq_pushentity_1405A90B0);
}

// @decomp va=0x14084a3f0 symbol=SQ_ClientEnt_bool0_84a3f0 status=cleaned name=sub_14084a3f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_84a3f0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1407DF5E0);
}

// @decomp va=0x1408fb9b0 symbol=SQ_ClientEnt_ptr0_8fb9b0 status=cleaned name=sub_1408fb9b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_8fb9b0(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140890B70, sq_pushentity_1405A90B0);
}

// @decomp va=0x1408fc010 symbol=SQ_ClientEnt_bool0_8fc010 status=cleaned name=sub_1408fc010 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_8fc010(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_1408909B0);
}

// @decomp va=0x1408fc070 symbol=SQ_ClientEnt_ptr0_8fc070 status=cleaned name=sub_1408fc070 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_8fc070(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_140890980, sq_pushentity_1405A90B0);
}

// @decomp va=0x1408fc6a0 symbol=SQ_ClientEnt_bool0_8fc6a0 status=cleaned name=sub_1408fc6a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_8fc6a0(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14087ACA0);
}

// @decomp va=0x1408fc700 symbol=SQ_ClientEnt_bool0_8fc700 status=cleaned name=sub_1408fc700 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_8fc700(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14087AC60);
}

// @decomp va=0x1408fc830 symbol=SQ_ClientEnt_ptr0_8fc830 status=cleaned name=sub_1408fc830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr0_8fc830(SQVM_CEG* vm)
{
    return SQ_QueryPtr(vm, Ent_QueryPtr_14087AC10, sq_pushentity_1405A90B0);
}

// @decomp va=0x1408fc890 symbol=SQ_ClientEnt_bool0_8fc890 status=cleaned name=sub_1408fc890 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool0_8fc890(SQVM_CEG* vm)
{
    return SQ_QueryBool(vm, Ent_QueryBool_14087AC00);
}

// @decomp va=0x1408fcc90 symbol=SQ_ClientEnt_bool_int1_8fcc90 status=cleaned name=sub_1408fcc90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_bool_int1_8fcc90(SQVM_CEG* vm)
{
    return SQ_QueryBoolByInt(vm, Ent_QueryBoolByInt_14087AA60);
}

// @decomp va=0x1408fd050 symbol=SQ_ClientEnt_str0_8fd050 status=cleaned name=sub_1408fd050 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_8fd050(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_14087A590);
}

// @decomp va=0x1408fd240 symbol=SQ_ClientEnt_str_int1_8fd240 status=cleaned name=sub_1408fd240 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str_int1_8fd240(SQVM_CEG* vm)
{
    return SQ_QueryStrByInt(vm, Ent_QueryStrByInt_14087A750);
}

// @decomp va=0x1408fd610 symbol=SQ_ClientEnt_ptr_int1_8fd610 status=cleaned name=sub_1408fd610 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_8fd610(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_14087A5B0, sq_pushentity_1405A90B0);
}

// @decomp va=0x1408fd690 symbol=SQ_ClientEnt_str0_8fd690 status=cleaned name=sub_1408fd690 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str0_8fd690(SQVM_CEG* vm)
{
    return SQ_QueryStr(vm, Ent_QueryStr_14087A740);
}

// @decomp va=0x1408fd7d0 symbol=SQ_ClientEnt_str_int1_8fd7d0 status=cleaned name=sub_1408fd7d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_str_int1_8fd7d0(SQVM_CEG* vm)
{
    return SQ_QueryStrByInt(vm, Ent_QueryStrByInt_140875DE0);
}

// @decomp va=0x1408fd870 symbol=SQ_ClientEnt_ptr_int1_8fd870 status=cleaned name=sub_1408fd870 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientEnt_ptr_int1_8fd870(SQVM_CEG* vm)
{
    return SQ_QueryPtrByInt(vm, Ent_QueryPtrByInt_140875D80, sq_pushentity_1405A90B0);
}

} // extern "C"
