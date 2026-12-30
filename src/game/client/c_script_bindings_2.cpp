#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client global Squirrel script native bindings (client_entities)
// ---------------------------------------------------------------------------

struct SQString_CSB2
{
    u8 pad_00[0x40];
    char m_szText[1]; // +0x40
};

struct SQObject_CSB2
{
    u32 m_nType;      // +0x00
    u32 pad_04;
    union
    {
        s32 m_nInt;
        f32 m_flFloat;
        SQString_CSB2* m_pString;
        void* m_pPtr;
    };                // +0x08
};

struct SQSharedState_CSB2
{
    u8 pad_00[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8 pad_4430[0x08];
    s32 m_bHasError;       // +0x4438
};

struct SQVM_CSB2
{
    u8 pad_00[0x58];
    SQObject_CSB2* m_pStackBase;   // +0x58
    SQSharedState_CSB2* m_pShared; // +0x60
};

struct ConVarParent_CSB2
{
    u8 pad_00[0x58];
    const char* m_pszString; // +0x58
    u8 pad_60[0x0c];
    s32 m_nValue;            // +0x6c
};

struct ConVarRef_CSB2
{
    u8 pad_00[0x18];
    u32 m_nFlags;              // +0x18
    u8 pad_1c[0x0c];
    ConVarParent_CSB2* m_pParent; // +0x28
};

extern "C" {
extern u8 g_EntTypeDesc_CSB2[];
extern ConVarParent_CSB2* g_pConVarBool_1422D8D78;
extern ConVarParent_CSB2* g_pConVarBool_1422DB4E8;
extern ConVarParent_CSB2* g_pConVarBool_1422DB878;
extern ConVarParent_CSB2* g_pConVarBool_1422E7FE8;
extern ConVarParent_CSB2* g_pConVarBool_142319C48;
extern ConVarParent_CSB2* g_pConVarBool_14238F138;
extern u32 g_nConVarFlags_141742478;
extern u32 g_nConVarFlags_141742E58;
extern u32 g_nConVarFlags_141744AF8;
extern u32 g_nConVarFlags_141840448;
extern ConVarParent_CSB2* g_pConVarStrParent_141742488;
extern ConVarParent_CSB2* g_pConVarStrParent_141742E68;
extern ConVarParent_CSB2* g_pConVarStrParent_141744B08;
extern ConVarParent_CSB2* g_pConVarStrParent_141840458;

void SQ_ReportError_141055B50(void* pHandler, SQVM_CSB2* vm);
void sq_pushbool_141061CD0(SQVM_CSB2* vm, bool val);
void sq_pushbool_int_141061CD0(SQVM_CSB2* vm, s32 val);
void sq_pushstring_141061A50(SQVM_CSB2* vm, const char* str, s32 len);
void* sq_castentity_CSB2(SQVM_CSB2* vm, SQObject_CSB2* slot, void* typeDesc);

s32 Global_VMCall_1407214D0(SQVM_CSB2* vm);
s32 Global_VMCall_1407216E0(SQVM_CSB2* vm);
s32 Global_VMCall_140722290(SQVM_CSB2* vm);
s32 Global_VMCall_140722A20(SQVM_CSB2* vm);
s32 Global_VMCall_140772E70(SQVM_CSB2* vm);
s32 Global_VMCall_140773120(SQVM_CSB2* vm);
s32 Global_VMCall_140773A60(SQVM_CSB2* vm);
s32 Global_VMCall_140774080(SQVM_CSB2* vm);
s32 Global_VMCall_1407844C0(SQVM_CSB2* vm);
s32 Global_VMCall_140784730(SQVM_CSB2* vm);
s32 Global_VMCall_140784980(SQVM_CSB2* vm);
s32 Global_VMCall_140787900(SQVM_CSB2* vm);
s32 Global_VMCall_140787C70(SQVM_CSB2* vm);
s32 Global_VMCall_140787E80(SQVM_CSB2* vm);
s32 Global_VMCall_140788490(SQVM_CSB2* vm);
s32 Global_VMCall_140788730(SQVM_CSB2* vm);
s32 Global_VMCall_140789A90(SQVM_CSB2* vm);
s32 Global_VMCall_140789F80(SQVM_CSB2* vm);
s32 Global_VMCall_14078A5A0(SQVM_CSB2* vm);
s32 Global_VMCall_14078AD40(SQVM_CSB2* vm);
s32 Global_VMCall_14078B680(SQVM_CSB2* vm);
s32 Global_VMCall_14078C120(SQVM_CSB2* vm);
s32 Global_VMCall_14078C740(SQVM_CSB2* vm);
s32 Global_VMCall_14078DCA0(SQVM_CSB2* vm);
s32 Global_VMCall_14078E070(SQVM_CSB2* vm);
s32 Global_VMCall_14078EA40(SQVM_CSB2* vm);
s32 Global_VMCall_14078FCD0(SQVM_CSB2* vm);
s32 Global_VMCall_1407F19A0(SQVM_CSB2* vm);
s32 Global_VMCall_1407F1C60(SQVM_CSB2* vm);
s32 Global_VMCall_140888E50(SQVM_CSB2* vm);
s32 Global_VMCall_140889680(SQVM_CSB2* vm);
s32 Global_VMCall_1408B2A90(SQVM_CSB2* vm);
s32 Global_VMCall_1408B2F50(SQVM_CSB2* vm);
s32 Global_VMCall_1408B3120(SQVM_CSB2* vm);
s32 Global_VMCall_1408B45A0(SQVM_CSB2* vm);
s32 Global_VMCall_1408B4D30(SQVM_CSB2* vm);
s32 Global_VMCall_1408B5450(SQVM_CSB2* vm);
s32 Global_VMCall_1408B5990(SQVM_CSB2* vm);
s32 Global_VMCall_1408B6040(SQVM_CSB2* vm);
s32 Global_VMCall_1408B6790(SQVM_CSB2* vm);
s32 Global_VMCall_1408B7020(SQVM_CSB2* vm);
s32 Global_VMCall_1408B7360(SQVM_CSB2* vm);
s32 Global_VMCall_1408B7680(SQVM_CSB2* vm);
s32 Global_VMCall_1408B7C90(SQVM_CSB2* vm);
s32 Global_VMCall_1408B7E20(SQVM_CSB2* vm);
s32 Global_VMCall_1408B8010(SQVM_CSB2* vm);
s32 Global_VMCall_1408B81C0(SQVM_CSB2* vm);
s32 Global_VMCall_1408B9A10(SQVM_CSB2* vm);
s32 Global_VMCall_1408BA4D0(SQVM_CSB2* vm);
s32 Global_VMCall_1408CB790(SQVM_CSB2* vm);
s32 Global_VMCall_1408CB910(SQVM_CSB2* vm);
s32 Global_VMCall_1408CBA90(SQVM_CSB2* vm);
s32 Global_VMCall_1408CC270(SQVM_CSB2* vm);
s32 Global_VMCall_1408CD110(SQVM_CSB2* vm);
s32 Global_VMCall_1408CD2C0(SQVM_CSB2* vm);
s32 Global_VMCall_1408CD510(SQVM_CSB2* vm);
s32 Global_VMCall_1408CD840(SQVM_CSB2* vm);
s32 Global_VMCall_1408CDC00(SQVM_CSB2* vm);
s32 Global_VMCall_1408CE770(SQVM_CSB2* vm);
s32 Global_VMCall_1408D5450(SQVM_CSB2* vm);
s32 Global_VMCall_1408D5630(SQVM_CSB2* vm);
s32 Global_VMCall_1408D5FA0(SQVM_CSB2* vm);
s32 Global_VMCall_1408EBC50(SQVM_CSB2* vm);
s32 Global_VMCall_1408EBF00(SQVM_CSB2* vm);
s32 Global_VMCall_1408EC1C0(SQVM_CSB2* vm);
s32 Global_VMCall_1408EC480(SQVM_CSB2* vm);
s32 Global_VMCall_1408EC740(SQVM_CSB2* vm);
s32 Global_VMCall_140A16470(SQVM_CSB2* vm);
void Global_OptObjCall_140786CD0(SQObject_CSB2* pSlot);
void Global_OptObjCall_140786D80(SQObject_CSB2* pSlot);
void Global_OptObjCall_140786FF0(SQObject_CSB2* pSlot);
void Global_OptObjCall_140788E20(SQObject_CSB2* pSlot);
void Global_OptObjCall_140788F70(SQObject_CSB2* pSlot);
void Global_OptObjCall_140789010(SQObject_CSB2* pSlot);
void Global_OptObjCall_140789110(SQObject_CSB2* pSlot);
void Global_OptObjCall_1407891B0(SQObject_CSB2* pSlot);
void Global_OptObjCall_140789350(SQObject_CSB2* pSlot);
void Global_OptObjCall_140789430(SQObject_CSB2* pSlot);
void* Global_OptObjLookup_1407861B0(SQObject_CSB2* pSlot);
void Global_ObjAction_1409A1370(void* pObj);
void Global_ObjAction_1409A18B0(void* pObj);
void Global_ObjAction_1409ACE00(void* pObj);
void Global_ObjAction_1409AD2F0(void* pObj);
void Global_ObjAction_1409ADC20(void* pObj);
void Global_ObjAction_1409AEA80(void* pObj);
void Global_VoidCall_140241F30();
void Global_VoidCall_14033CE20();
void Global_VoidCall_14033CFA0();
void Global_VoidCall_14033D030();
void Global_VoidCall_1406F4D50();
void Global_VoidCall_140770D70();
void Global_VoidCall_140784DE0();
void Global_VoidCall_140789E00();
void Global_VoidCall_14082D120();
void Global_VoidCall_14082D1C0();
void Global_VoidCall_14087FD70();
bool Global_BoolQuery_140752AB0();
bool Global_BoolQuery_1407714B0();
bool Global_BoolQuery_140772630();
bool Global_BoolQuery_140772700();
bool Global_BoolQuery_140772B60();
bool Global_BoolQuery_14077F710();
bool Global_BoolQuery_14082D260();
bool Global_BoolQuery_14082D300();
void Global_IntCall_140246150(s32 val);
void Global_IntCall_1407FA660(s32 val);
void Global_IntCall_1407FA750(s32 val);
void Global_IntCall_1407FA8D0(s32 val);
void Global_IntCall_1407FA9C0(s32 val);
void Global_IntCall_1407FAAD0(s32 val);
void Global_IntCall_1407FAE30(s32 val);
const char* Global_StrQuery_1407874C0();
const char* Global_StrQuery_1407895B0();
const char* Global_StrQuery_140789660();
const char* Global_StrQuery_14078C480();
const char* Global_StrQuery_14082C600();
const char* Global_StrQuery_14082D400();
const char* Global_StrQuery_1408B1A70();
void Global_StrCall_140645320(const char* str);
void Global_StrCall_140701660(const char* str);
void Global_StrCall_140772C40(const char* str);
void Global_StrCall_1407A0170(const char* str);
void Global_StrCall_14082CFD0(const char* str);
void Global_StrCall_14082D070(const char* str);
void Global_StrCall_140C45B60(const char* str);
void Global_EntCall_CSB2(void* ent);
}

static FORCEINLINE s32 SQ_CheckErr_CSB2(SQVM_CSB2* vm, s32 retCount)
{
    SQSharedState_CSB2* shared = vm->m_pShared;
    if (shared->m_bHasError == 0)
        return retCount;
    SQ_ReportError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

static FORCEINLINE s32 SQ_CheckErrDyn_CSB2(SQVM_CSB2* vm, s32 retCount)
{
    SQSharedState_CSB2* shared = vm->m_pShared;
    if (shared->m_bHasError != 0)
    {
        SQ_ReportError_141055B50(shared->m_pErrorHandler, vm);
        return -1;
    }
    return retCount;
}

static FORCEINLINE s32 SQ_ArgToInt_CSB2(const SQObject_CSB2* arg)
{
    return (arg->m_nType == 0x5000002u) ? arg->m_nInt : (s32)arg->m_flFloat;
}

template<class Callback>
static FORCEINLINE s32 Global_StrCallBinding(SQVM_CSB2* vm, Callback callback)
{
    callback(vm->m_pStackBase[1].m_pString->m_szText);
    return SQ_CheckErr_CSB2(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Global_VMCallBinding(SQVM_CSB2* vm, Callback callback)
{
    s32 ret = callback(vm);
    return SQ_CheckErrDyn_CSB2(vm, ret);
}

template<class Callback>
static FORCEINLINE s32 Global_StrQueryBinding(SQVM_CSB2* vm, Callback callback)
{
    const char* s = callback();
    sq_pushstring_141061A50(vm, s, -1);
    return SQ_CheckErr_CSB2(vm, 1);
}

template<class Callback>
static FORCEINLINE s32 Global_VoidCallBinding(SQVM_CSB2* vm, Callback callback)
{
    callback();
    return SQ_CheckErr_CSB2(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Global_IntCallBinding(SQVM_CSB2* vm, Callback callback)
{
    s32 val = SQ_ArgToInt_CSB2(&vm->m_pStackBase[1]);
    callback(val);
    return SQ_CheckErr_CSB2(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Global_OptObjCallBinding(SQVM_CSB2* vm, Callback callback)
{
    SQObject_CSB2 slot = vm->m_pStackBase[1];
    callback(slot.m_nType == 0x1000001u ? nullptr : &slot);
    return SQ_CheckErr_CSB2(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Global_ObjActionBinding(SQVM_CSB2* vm, Callback callback)
{
    SQObject_CSB2 slot = vm->m_pStackBase[1];
    void* pObj = Global_OptObjLookup_1407861B0(slot.m_nType == 0x1000001u ? nullptr : &slot);
    if (pObj)
        callback(pObj);
    return SQ_CheckErr_CSB2(vm, 0);
}

template<class Callback>
static FORCEINLINE s32 Global_BoolQueryBinding(SQVM_CSB2* vm, Callback callback)
{
    sq_pushbool_141061CD0(vm, callback());
    return SQ_CheckErr_CSB2(vm, 1);
}

extern "C" {

// @decomp va=0x14070b640 symbol=SQ_ClientGlobal_str1_70b640 status=cleaned name=sub_14070b640 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str1_70b640(SQVM_CSB2* vm)
{
    return Global_StrCallBinding(vm, Global_StrCall_140701660);
}

// @decomp va=0x1407a2ff0 symbol=SQ_ClientGlobal_vm_call_7a2ff0 status=cleaned name=sub_1407a2ff0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a2ff0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140774080);
}

// @decomp va=0x1407a3070 symbol=SQ_ClientGlobal_vm_call_7a3070 status=cleaned name=sub_1407a3070 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a3070(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140772E70);
}

// @decomp va=0x1407a30b0 symbol=SQ_ClientGlobal_vm_call_7a30b0 status=cleaned name=sub_1407a30b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a30b0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140773120);
}

// @decomp va=0x1407a4430 symbol=SQ_ClientGlobal_vm_call_7a4430 status=cleaned name=sub_1407a4430 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a4430(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1407214D0);
}

// @decomp va=0x1407a4470 symbol=SQ_ClientGlobal_vm_call_7a4470 status=cleaned name=sub_1407a4470 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a4470(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1407216E0);
}

// @decomp va=0x1407a5330 symbol=SQ_ClientGlobal_vm_call_7a5330 status=cleaned name=sub_1407a5330 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a5330(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140722290);
}

// @decomp va=0x1407a5ce0 symbol=SQ_ClientGlobal_vm_call_7a5ce0 status=cleaned name=sub_1407a5ce0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a5ce0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140773A60);
}

// @decomp va=0x1407a6710 symbol=SQ_ClientGlobal_vm_call_7a6710 status=cleaned name=sub_1407a6710 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a6710(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1407844C0);
}

// @decomp va=0x1407a6750 symbol=SQ_ClientGlobal_vm_call_7a6750 status=cleaned name=sub_1407a6750 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a6750(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140784730);
}

// @decomp va=0x1407a6790 symbol=SQ_ClientGlobal_vm_call_7a6790 status=cleaned name=sub_1407a6790 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a6790(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140784980);
}

// @decomp va=0x1407a7020 symbol=SQ_ClientGlobal_vm_call_7a7020 status=cleaned name=sub_1407a7020 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7020(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140787900);
}

// @decomp va=0x1407a7060 symbol=SQ_ClientGlobal_vm_call_7a7060 status=cleaned name=sub_1407a7060 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7060(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140787C70);
}

// @decomp va=0x1407a70a0 symbol=SQ_ClientGlobal_vm_call_7a70a0 status=cleaned name=sub_1407a70a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a70a0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140787E80);
}

// @decomp va=0x1407a70e0 symbol=SQ_ClientGlobal_vm_call_7a70e0 status=cleaned name=sub_1407a70e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a70e0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140788490);
}

// @decomp va=0x1407a7120 symbol=SQ_ClientGlobal_vm_call_7a7120 status=cleaned name=sub_1407a7120 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7120(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140788730);
}

// @decomp va=0x1407a72f0 symbol=SQ_ClientGlobal_vm_call_7a72f0 status=cleaned name=sub_1407a72f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a72f0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140789A90);
}

// @decomp va=0x1407a7480 symbol=SQ_ClientGlobal_vm_call_7a7480 status=cleaned name=sub_1407a7480 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7480(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140789F80);
}

// @decomp va=0x1407a74c0 symbol=SQ_ClientGlobal_vm_call_7a74c0 status=cleaned name=sub_1407a74c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a74c0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_14078A5A0);
}

// @decomp va=0x1407a7500 symbol=SQ_ClientGlobal_vm_call_7a7500 status=cleaned name=sub_1407a7500 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7500(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_14078AD40);
}

// @decomp va=0x1407a7540 symbol=SQ_ClientGlobal_vm_call_7a7540 status=cleaned name=sub_1407a7540 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7540(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_14078C740);
}

// @decomp va=0x1407a7580 symbol=SQ_ClientGlobal_vm_call_7a7580 status=cleaned name=sub_1407a7580 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7580(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_14078B680);
}

// @decomp va=0x1407a7690 symbol=SQ_ClientGlobal_vm_call_7a7690 status=cleaned name=sub_1407a7690 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7690(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_14078C120);
}

// @decomp va=0x1407a77f0 symbol=SQ_ClientGlobal_vm_call_7a77f0 status=cleaned name=sub_1407a77f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a77f0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_14078E070);
}

// @decomp va=0x1407a7830 symbol=SQ_ClientGlobal_vm_call_7a7830 status=cleaned name=sub_1407a7830 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7830(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_14078EA40);
}

// @decomp va=0x1407a7870 symbol=SQ_ClientGlobal_vm_call_7a7870 status=cleaned name=sub_1407a7870 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7870(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_14078FCD0);
}

// @decomp va=0x1407a7b60 symbol=SQ_ClientGlobal_vm_call_7a7b60 status=cleaned name=sub_1407a7b60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7b60(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_14078DCA0);
}

// @decomp va=0x1407a7c30 symbol=SQ_ClientGlobal_vm_call_7a7c30 status=cleaned name=sub_1407a7c30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_7a7c30(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140722A20);
}

// @decomp va=0x1407a8110 symbol=SQ_ClientGlobal_str1_7a8110 status=cleaned name=sub_1407a8110 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str1_7a8110(SQVM_CSB2* vm)
{
    return Global_StrCallBinding(vm, Global_StrCall_1407A0170);
}

// @decomp va=0x1407a97c0 symbol=SQ_ClientGlobal_str0_7a97c0 status=cleaned name=sub_1407a97c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str0_7a97c0(SQVM_CSB2* vm)
{
    return Global_StrQueryBinding(vm, Global_StrQuery_14078C480);
}

// @decomp va=0x1407aa720 symbol=SQ_ClientGlobal_str0_7aa720 status=cleaned name=sub_1407aa720 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str0_7aa720(SQVM_CSB2* vm)
{
    return Global_StrQueryBinding(vm, Global_StrQuery_1407895B0);
}

// @decomp va=0x1407aa820 symbol=SQ_ClientGlobal_void0_7aa820 status=cleaned name=sub_1407aa820 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_void0_7aa820(SQVM_CSB2* vm)
{
    return Global_VoidCallBinding(vm, Global_VoidCall_140789E00);
}

// @decomp va=0x1407ab010 symbol=SQ_ClientGlobal_void0_7ab010 status=cleaned name=sub_1407ab010 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_void0_7ab010(SQVM_CSB2* vm)
{
    return Global_VoidCallBinding(vm, Global_VoidCall_1406F4D50);
}

// @decomp va=0x1407ab050 symbol=SQ_ClientGlobal_str0_7ab050 status=cleaned name=sub_1407ab050 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str0_7ab050(SQVM_CSB2* vm)
{
    return Global_StrQueryBinding(vm, Global_StrQuery_140789660);
}

// @decomp va=0x1407ab6b0 symbol=SQ_ClientGlobal_int1_7ab6b0 status=cleaned name=sub_1407ab6b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_int1_7ab6b0(SQVM_CSB2* vm)
{
    return Global_IntCallBinding(vm, Global_IntCall_140246150);
}

// @decomp va=0x1407ab760 symbol=SQ_ClientGlobal_cvar_bool_7ab760 status=cleaned name=sub_1407ab760 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_cvar_bool_7ab760(SQVM_CSB2* vm)
{
    sq_pushbool_int_141061CD0(vm, g_pConVarBool_1422D8D78->m_nValue != 0);
    return SQ_CheckErr_CSB2(vm, 1);
}

// @decomp va=0x1407ab7b0 symbol=SQ_ClientGlobal_cvar_bool_7ab7b0 status=cleaned name=sub_1407ab7b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_cvar_bool_7ab7b0(SQVM_CSB2* vm)
{
    sq_pushbool_int_141061CD0(vm, g_pConVarBool_1422DB4E8->m_nValue != 0);
    return SQ_CheckErr_CSB2(vm, 1);
}

// @decomp va=0x1407ab880 symbol=SQ_ClientGlobal_cvar_bool_7ab880 status=cleaned name=sub_1407ab880 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_cvar_bool_7ab880(SQVM_CSB2* vm)
{
    sq_pushbool_int_141061CD0(vm, g_pConVarBool_1422DB878->m_nValue != 0);
    return SQ_CheckErr_CSB2(vm, 1);
}

// @decomp va=0x1407abc70 symbol=SQ_ClientGlobal_optobj_void_7abc70 status=cleaned name=sub_1407abc70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_void_7abc70(SQVM_CSB2* vm)
{
    return Global_OptObjCallBinding(vm, Global_OptObjCall_140789430);
}

// @decomp va=0x1407abce0 symbol=SQ_ClientGlobal_optobj_void_7abce0 status=cleaned name=sub_1407abce0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_void_7abce0(SQVM_CSB2* vm)
{
    return Global_OptObjCallBinding(vm, Global_OptObjCall_140789350);
}

// @decomp va=0x1407abdd0 symbol=SQ_ClientGlobal_optobj_void_7abdd0 status=cleaned name=sub_1407abdd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_void_7abdd0(SQVM_CSB2* vm)
{
    return Global_OptObjCallBinding(vm, Global_OptObjCall_1407891B0);
}

// @decomp va=0x1407abec0 symbol=SQ_ClientGlobal_optobj_void_7abec0 status=cleaned name=sub_1407abec0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_void_7abec0(SQVM_CSB2* vm)
{
    return Global_OptObjCallBinding(vm, Global_OptObjCall_140789110);
}

// @decomp va=0x1407ac050 symbol=SQ_ClientGlobal_optobj_void_7ac050 status=cleaned name=sub_1407ac050 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_void_7ac050(SQVM_CSB2* vm)
{
    return Global_OptObjCallBinding(vm, Global_OptObjCall_140789010);
}

// @decomp va=0x1407ac0c0 symbol=SQ_ClientGlobal_optobj_act_7ac0c0 status=cleaned name=sub_1407ac0c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_act_7ac0c0(SQVM_CSB2* vm)
{
    return Global_ObjActionBinding(vm, Global_ObjAction_1409AD2F0);
}

// @decomp va=0x1407ac140 symbol=SQ_ClientGlobal_optobj_void_7ac140 status=cleaned name=sub_1407ac140 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_void_7ac140(SQVM_CSB2* vm)
{
    return Global_OptObjCallBinding(vm, Global_OptObjCall_140788F70);
}

// @decomp va=0x1407ac1b0 symbol=SQ_ClientGlobal_optobj_act_7ac1b0 status=cleaned name=sub_1407ac1b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_act_7ac1b0(SQVM_CSB2* vm)
{
    return Global_ObjActionBinding(vm, Global_ObjAction_1409AEA80);
}

// @decomp va=0x1407ac230 symbol=SQ_ClientGlobal_optobj_act_7ac230 status=cleaned name=sub_1407ac230 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_act_7ac230(SQVM_CSB2* vm)
{
    return Global_ObjActionBinding(vm, Global_ObjAction_1409ACE00);
}

// @decomp va=0x1407ac2b0 symbol=SQ_ClientGlobal_optobj_act_7ac2b0 status=cleaned name=sub_1407ac2b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_act_7ac2b0(SQVM_CSB2* vm)
{
    return Global_ObjActionBinding(vm, Global_ObjAction_1409ADC20);
}

// @decomp va=0x1407ac3c0 symbol=SQ_ClientGlobal_optobj_void_7ac3c0 status=cleaned name=sub_1407ac3c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_void_7ac3c0(SQVM_CSB2* vm)
{
    return Global_OptObjCallBinding(vm, Global_OptObjCall_140788E20);
}

// @decomp va=0x1407ac4b0 symbol=SQ_ClientGlobal_optobj_act_7ac4b0 status=cleaned name=sub_1407ac4b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_act_7ac4b0(SQVM_CSB2* vm)
{
    return Global_ObjActionBinding(vm, Global_ObjAction_1409A18B0);
}

// @decomp va=0x1407ac530 symbol=SQ_ClientGlobal_optobj_act_7ac530 status=cleaned name=sub_1407ac530 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_act_7ac530(SQVM_CSB2* vm)
{
    return Global_ObjActionBinding(vm, Global_ObjAction_1409A1370);
}

// @decomp va=0x1407acbd0 symbol=SQ_ClientGlobal_str0_7acbd0 status=cleaned name=sub_1407acbd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str0_7acbd0(SQVM_CSB2* vm)
{
    return Global_StrQueryBinding(vm, Global_StrQuery_1407874C0);
}

// @decomp va=0x1407ace30 symbol=SQ_ClientGlobal_cvar_str_7ace30 status=cleaned name=sub_1407ace30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_cvar_str_7ace30(SQVM_CSB2* vm)
{
    const char* pszVal;
    if (g_nConVarFlags_141840448 & 0x1000u)
        pszVal = "FCVAR_NEVER_AS_STRING";
    else
    {
        const char* s = g_pConVarStrParent_141840458->m_pszString;
        pszVal = s ? s : "";
    }
    sq_pushstring_141061A50(vm, pszVal, -1);
    return SQ_CheckErr_CSB2(vm, 1);
}

// @decomp va=0x1407aceb0 symbol=SQ_ClientGlobal_cvar_str_7aceb0 status=cleaned name=sub_1407aceb0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_cvar_str_7aceb0(SQVM_CSB2* vm)
{
    const char* pszVal;
    if (g_nConVarFlags_141742478 & 0x1000u)
        pszVal = "FCVAR_NEVER_AS_STRING";
    else
    {
        const char* s = g_pConVarStrParent_141742488->m_pszString;
        pszVal = s ? s : "";
    }
    sq_pushstring_141061A50(vm, pszVal, -1);
    return SQ_CheckErr_CSB2(vm, 1);
}

// @decomp va=0x1407acf30 symbol=SQ_ClientGlobal_cvar_str_7acf30 status=cleaned name=sub_1407acf30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_cvar_str_7acf30(SQVM_CSB2* vm)
{
    const char* pszVal;
    if (g_nConVarFlags_141742E58 & 0x1000u)
        pszVal = "FCVAR_NEVER_AS_STRING";
    else
    {
        const char* s = g_pConVarStrParent_141742E68->m_pszString;
        pszVal = s ? s : "";
    }
    sq_pushstring_141061A50(vm, pszVal, -1);
    return SQ_CheckErr_CSB2(vm, 1);
}

// @decomp va=0x1407ad6b0 symbol=SQ_ClientGlobal_str1_7ad6b0 status=cleaned name=sub_1407ad6b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str1_7ad6b0(SQVM_CSB2* vm)
{
    return Global_StrCallBinding(vm, Global_StrCall_140C45B60);
}

// @decomp va=0x1407adaf0 symbol=SQ_ClientGlobal_optobj_void_7adaf0 status=cleaned name=sub_1407adaf0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_void_7adaf0(SQVM_CSB2* vm)
{
    return Global_OptObjCallBinding(vm, Global_OptObjCall_140786FF0);
}

// @decomp va=0x1407add60 symbol=SQ_ClientGlobal_optobj_void_7add60 status=cleaned name=sub_1407add60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_void_7add60(SQVM_CSB2* vm)
{
    return Global_OptObjCallBinding(vm, Global_OptObjCall_140786D80);
}

// @decomp va=0x1407addd0 symbol=SQ_ClientGlobal_optobj_void_7addd0 status=cleaned name=sub_1407addd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_optobj_void_7addd0(SQVM_CSB2* vm)
{
    return Global_OptObjCallBinding(vm, Global_OptObjCall_140786CD0);
}

// @decomp va=0x1407adfa0 symbol=SQ_ClientGlobal_void0_7adfa0 status=cleaned name=sub_1407adfa0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_void0_7adfa0(SQVM_CSB2* vm)
{
    return Global_VoidCallBinding(vm, Global_VoidCall_14033D030);
}

// @decomp va=0x1407ae0b0 symbol=SQ_ClientGlobal_void0_7ae0b0 status=cleaned name=sub_1407ae0b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_void0_7ae0b0(SQVM_CSB2* vm)
{
    return Global_VoidCallBinding(vm, Global_VoidCall_14033CFA0);
}

// @decomp va=0x1407ae0f0 symbol=SQ_ClientGlobal_void0_7ae0f0 status=cleaned name=sub_1407ae0f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_void0_7ae0f0(SQVM_CSB2* vm)
{
    return Global_VoidCallBinding(vm, Global_VoidCall_14033CE20);
}

// @decomp va=0x1407ae310 symbol=SQ_ClientGlobal_void0_7ae310 status=cleaned name=sub_1407ae310 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_void0_7ae310(SQVM_CSB2* vm)
{
    return Global_VoidCallBinding(vm, Global_VoidCall_140784DE0);
}

// @decomp va=0x1407aed00 symbol=SQ_ClientGlobal_bool0_7aed00 status=cleaned name=sub_1407aed00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_bool0_7aed00(SQVM_CSB2* vm)
{
    return Global_BoolQueryBinding(vm, Global_BoolQuery_14077F710);
}

// @decomp va=0x1407aed50 symbol=SQ_ClientGlobal_void0_7aed50 status=cleaned name=sub_1407aed50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_void0_7aed50(SQVM_CSB2* vm)
{
    return Global_VoidCallBinding(vm, Global_VoidCall_140241F30);
}

// @decomp va=0x1407aee30 symbol=SQ_ClientGlobal_cvar_str_7aee30 status=cleaned name=sub_1407aee30 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_cvar_str_7aee30(SQVM_CSB2* vm)
{
    const char* pszVal;
    if (g_nConVarFlags_141744AF8 & 0x1000u)
        pszVal = "FCVAR_NEVER_AS_STRING";
    else
    {
        const char* s = g_pConVarStrParent_141744B08->m_pszString;
        pszVal = s ? s : "";
    }
    sq_pushstring_141061A50(vm, pszVal, -1);
    return SQ_CheckErr_CSB2(vm, 1);
}

// @decomp va=0x1407af7e0 symbol=SQ_ClientGlobal_bool0_7af7e0 status=cleaned name=sub_1407af7e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_bool0_7af7e0(SQVM_CSB2* vm)
{
    return Global_BoolQueryBinding(vm, Global_BoolQuery_1407714B0);
}

// @decomp va=0x1407afd90 symbol=SQ_ClientGlobal_str1_7afd90 status=cleaned name=sub_1407afd90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str1_7afd90(SQVM_CSB2* vm)
{
    return Global_StrCallBinding(vm, Global_StrCall_140772C40);
}

// @decomp va=0x1407afde0 symbol=SQ_ClientGlobal_bool0_7afde0 status=cleaned name=sub_1407afde0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_bool0_7afde0(SQVM_CSB2* vm)
{
    return Global_BoolQueryBinding(vm, Global_BoolQuery_140772B60);
}

// @decomp va=0x1407b0a70 symbol=SQ_ClientGlobal_bool0_7b0a70 status=cleaned name=sub_1407b0a70 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_bool0_7b0a70(SQVM_CSB2* vm)
{
    return Global_BoolQueryBinding(vm, Global_BoolQuery_140772630);
}

// @decomp va=0x1407b0bc0 symbol=SQ_ClientGlobal_bool0_7b0bc0 status=cleaned name=sub_1407b0bc0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_bool0_7b0bc0(SQVM_CSB2* vm)
{
    return Global_BoolQueryBinding(vm, Global_BoolQuery_140772700);
}

// @decomp va=0x1407b24f0 symbol=SQ_ClientGlobal_bool0_7b24f0 status=cleaned name=sub_1407b24f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_bool0_7b24f0(SQVM_CSB2* vm)
{
    return Global_BoolQueryBinding(vm, Global_BoolQuery_140752AB0);
}

// @decomp va=0x140841ff0 symbol=SQ_ClientGlobal_vm_call_841ff0 status=cleaned name=sub_140841ff0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_841ff0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1407F19A0);
}

// @decomp va=0x140842030 symbol=SQ_ClientGlobal_vm_call_842030 status=cleaned name=sub_140842030 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_842030(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1407F1C60);
}

// @decomp va=0x140844a40 symbol=SQ_ClientGlobal_cvar_bool_844a40 status=cleaned name=sub_140844a40 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_cvar_bool_844a40(SQVM_CSB2* vm)
{
    sq_pushbool_int_141061CD0(vm, g_pConVarBool_142319C48->m_nValue != 0);
    return SQ_CheckErr_CSB2(vm, 1);
}

// @decomp va=0x140844a90 symbol=SQ_ClientGlobal_cvar_bool_844a90 status=cleaned name=sub_140844a90 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_cvar_bool_844a90(SQVM_CSB2* vm)
{
    sq_pushbool_int_141061CD0(vm, g_pConVarBool_1422E7FE8->m_nValue != 0);
    return SQ_CheckErr_CSB2(vm, 1);
}

// @decomp va=0x140846190 symbol=SQ_ClientGlobal_str0_846190 status=cleaned name=sub_140846190 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str0_846190(SQVM_CSB2* vm)
{
    return Global_StrQueryBinding(vm, Global_StrQuery_14082D400);
}

// @decomp va=0x140847900 symbol=SQ_ClientGlobal_str1_847900 status=cleaned name=sub_140847900 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str1_847900(SQVM_CSB2* vm)
{
    return Global_StrCallBinding(vm, Global_StrCall_14082D070);
}

// @decomp va=0x140847950 symbol=SQ_ClientGlobal_bool0_847950 status=cleaned name=sub_140847950 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_bool0_847950(SQVM_CSB2* vm)
{
    return Global_BoolQueryBinding(vm, Global_BoolQuery_14082D260);
}

// @decomp va=0x1408479a0 symbol=SQ_ClientGlobal_void0_8479a0 status=cleaned name=sub_1408479a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_void0_8479a0(SQVM_CSB2* vm)
{
    return Global_VoidCallBinding(vm, Global_VoidCall_14082D1C0);
}

// @decomp va=0x1408479e0 symbol=SQ_ClientGlobal_void0_8479e0 status=cleaned name=sub_1408479e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_void0_8479e0(SQVM_CSB2* vm)
{
    return Global_VoidCallBinding(vm, Global_VoidCall_14082D120);
}

// @decomp va=0x140847a20 symbol=SQ_ClientGlobal_str1_847a20 status=cleaned name=sub_140847a20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str1_847a20(SQVM_CSB2* vm)
{
    return Global_StrCallBinding(vm, Global_StrCall_14082CFD0);
}

// @decomp va=0x1408480e0 symbol=SQ_ClientGlobal_str0_8480e0 status=cleaned name=sub_1408480e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str0_8480e0(SQVM_CSB2* vm)
{
    return Global_StrQueryBinding(vm, Global_StrQuery_14082C600);
}

// @decomp va=0x140848320 symbol=SQ_ClientGlobal_bool0_848320 status=cleaned name=sub_140848320 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_bool0_848320(SQVM_CSB2* vm)
{
    return Global_BoolQueryBinding(vm, Global_BoolQuery_14082D300);
}

// @decomp va=0x140848ee0 symbol=SQ_ClientGlobal_str1_848ee0 status=cleaned name=sub_140848ee0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str1_848ee0(SQVM_CSB2* vm)
{
    return Global_StrCallBinding(vm, Global_StrCall_140645320);
}

// @decomp va=0x140849270 symbol=SQ_ClientGlobal_int1_849270 status=cleaned name=sub_140849270 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_int1_849270(SQVM_CSB2* vm)
{
    return Global_IntCallBinding(vm, Global_IntCall_1407FAE30);
}

// @decomp va=0x140849350 symbol=SQ_ClientGlobal_int1_849350 status=cleaned name=sub_140849350 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_int1_849350(SQVM_CSB2* vm)
{
    return Global_IntCallBinding(vm, Global_IntCall_1407FAAD0);
}

// @decomp va=0x1408493b0 symbol=SQ_ClientGlobal_int1_8493b0 status=cleaned name=sub_1408493b0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_int1_8493b0(SQVM_CSB2* vm)
{
    return Global_IntCallBinding(vm, Global_IntCall_1407FA9C0);
}

// @decomp va=0x140849410 symbol=SQ_ClientGlobal_int1_849410 status=cleaned name=sub_140849410 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_int1_849410(SQVM_CSB2* vm)
{
    return Global_IntCallBinding(vm, Global_IntCall_1407FA8D0);
}

// @decomp va=0x1408494e0 symbol=SQ_ClientGlobal_int1_8494e0 status=cleaned name=sub_1408494e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_int1_8494e0(SQVM_CSB2* vm)
{
    return Global_IntCallBinding(vm, Global_IntCall_1407FA750);
}

// @decomp va=0x140849540 symbol=SQ_ClientGlobal_int1_849540 status=cleaned name=sub_140849540 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_int1_849540(SQVM_CSB2* vm)
{
    return Global_IntCallBinding(vm, Global_IntCall_1407FA660);
}

// @decomp va=0x1408ebbd0 symbol=SQ_ClientGlobal_vm_call_8ebbd0 status=cleaned name=sub_1408ebbd0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ebbd0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140888E50);
}

// @decomp va=0x1408ebc10 symbol=SQ_ClientGlobal_vm_call_8ebc10 status=cleaned name=sub_1408ebc10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ebc10(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140889680);
}

// @decomp va=0x1408ebec0 symbol=SQ_ClientGlobal_vm_call_8ebec0 status=cleaned name=sub_1408ebec0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ebec0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408EBC50);
}

// @decomp va=0x1408ec180 symbol=SQ_ClientGlobal_vm_call_8ec180 status=cleaned name=sub_1408ec180 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ec180(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408EBF00);
}

// @decomp va=0x1408ec440 symbol=SQ_ClientGlobal_vm_call_8ec440 status=cleaned name=sub_1408ec440 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ec440(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408EC1C0);
}

// @decomp va=0x1408ec700 symbol=SQ_ClientGlobal_vm_call_8ec700 status=cleaned name=sub_1408ec700 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ec700(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408EC480);
}

// @decomp va=0x1408ec9c0 symbol=SQ_ClientGlobal_vm_call_8ec9c0 status=cleaned name=sub_1408ec9c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ec9c0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408EC740);
}

// @decomp va=0x1408ed4e0 symbol=SQ_ClientGlobal_vm_call_8ed4e0 status=cleaned name=sub_1408ed4e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ed4e0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B7020);
}

// @decomp va=0x1408ed5a0 symbol=SQ_ClientGlobal_vm_call_8ed5a0 status=cleaned name=sub_1408ed5a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ed5a0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B7680);
}

// @decomp va=0x1408ed5e0 symbol=SQ_ClientGlobal_vm_call_8ed5e0 status=cleaned name=sub_1408ed5e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ed5e0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B7360);
}

// @decomp va=0x1408ed740 symbol=SQ_ClientGlobal_vm_call_8ed740 status=cleaned name=sub_1408ed740 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ed740(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B6040);
}

// @decomp va=0x1408ed950 symbol=SQ_ClientGlobal_vm_call_8ed950 status=cleaned name=sub_1408ed950 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ed950(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B45A0);
}

// @decomp va=0x1408ed990 symbol=SQ_ClientGlobal_vm_call_8ed990 status=cleaned name=sub_1408ed990 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ed990(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B6790);
}

// @decomp va=0x1408ed9d0 symbol=SQ_ClientGlobal_vm_call_8ed9d0 status=cleaned name=sub_1408ed9d0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ed9d0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B4D30);
}

// @decomp va=0x1408eda10 symbol=SQ_ClientGlobal_vm_call_8eda10 status=cleaned name=sub_1408eda10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8eda10(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B5450);
}

// @decomp va=0x1408eda50 symbol=SQ_ClientGlobal_vm_call_8eda50 status=cleaned name=sub_1408eda50 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8eda50(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B5990);
}

// @decomp va=0x1408edc20 symbol=SQ_ClientGlobal_vm_call_8edc20 status=cleaned name=sub_1408edc20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8edc20(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B7C90);
}

// @decomp va=0x1408edc60 symbol=SQ_ClientGlobal_vm_call_8edc60 status=cleaned name=sub_1408edc60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8edc60(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B7E20);
}

// @decomp va=0x1408edca0 symbol=SQ_ClientGlobal_vm_call_8edca0 status=cleaned name=sub_1408edca0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8edca0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B8010);
}

// @decomp va=0x1408edce0 symbol=SQ_ClientGlobal_vm_call_8edce0 status=cleaned name=sub_1408edce0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8edce0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B81C0);
}

// @decomp va=0x1408edd20 symbol=SQ_ClientGlobal_vm_call_8edd20 status=cleaned name=sub_1408edd20 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8edd20(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B9A10);
}

// @decomp va=0x1408edd60 symbol=SQ_ClientGlobal_vm_call_8edd60 status=cleaned name=sub_1408edd60 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8edd60(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408BA4D0);
}

// @decomp va=0x1408ee7a0 symbol=SQ_ClientGlobal_vm_call_8ee7a0 status=cleaned name=sub_1408ee7a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ee7a0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_140A16470);
}

// @decomp va=0x1408eea80 symbol=SQ_ClientGlobal_vm_call_8eea80 status=cleaned name=sub_1408eea80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8eea80(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B2A90);
}

// @decomp va=0x1408eeac0 symbol=SQ_ClientGlobal_vm_call_8eeac0 status=cleaned name=sub_1408eeac0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8eeac0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B2F50);
}

// @decomp va=0x1408eeb00 symbol=SQ_ClientGlobal_vm_call_8eeb00 status=cleaned name=sub_1408eeb00 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8eeb00(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408B3120);
}

// @decomp va=0x1408ef5a0 symbol=SQ_ClientGlobal_vm_call_8ef5a0 status=cleaned name=sub_1408ef5a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ef5a0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408CB790);
}

// @decomp va=0x1408ef8f0 symbol=SQ_ClientGlobal_vm_call_8ef8f0 status=cleaned name=sub_1408ef8f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8ef8f0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408CB910);
}

// @decomp va=0x1408f0090 symbol=SQ_ClientGlobal_vm_call_8f0090 status=cleaned name=sub_1408f0090 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8f0090(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408CBA90);
}

// @decomp va=0x1408f02e0 symbol=SQ_ClientGlobal_vm_call_8f02e0 status=cleaned name=sub_1408f02e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8f02e0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408CD510);
}

// @decomp va=0x1408f0320 symbol=SQ_ClientGlobal_vm_call_8f0320 status=cleaned name=sub_1408f0320 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8f0320(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408CD840);
}

// @decomp va=0x1408f0360 symbol=SQ_ClientGlobal_vm_call_8f0360 status=cleaned name=sub_1408f0360 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8f0360(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408CD110);
}

// @decomp va=0x1408f03a0 symbol=SQ_ClientGlobal_vm_call_8f03a0 status=cleaned name=sub_1408f03a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8f03a0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408CD2C0);
}

// @decomp va=0x1408f0520 symbol=SQ_ClientGlobal_vm_call_8f0520 status=cleaned name=sub_1408f0520 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8f0520(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408CDC00);
}

// @decomp va=0x1408f08c0 symbol=SQ_ClientGlobal_vm_call_8f08c0 status=cleaned name=sub_1408f08c0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8f08c0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408CE770);
}

// @decomp va=0x1408f1e80 symbol=SQ_ClientGlobal_vm_call_8f1e80 status=cleaned name=sub_1408f1e80 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8f1e80(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408CC270);
}

// @decomp va=0x1408f40a0 symbol=SQ_ClientGlobal_vm_call_8f40a0 status=cleaned name=sub_1408f40a0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8f40a0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408D5450);
}

// @decomp va=0x1408f40e0 symbol=SQ_ClientGlobal_vm_call_8f40e0 status=cleaned name=sub_1408f40e0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8f40e0(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408D5630);
}

// @decomp va=0x1408f4220 symbol=SQ_ClientGlobal_vm_call_8f4220 status=cleaned name=sub_1408f4220 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_vm_call_8f4220(SQVM_CSB2* vm)
{
    return Global_VMCallBinding(vm, Global_VMCall_1408D5FA0);
}

// @decomp va=0x1408f8630 symbol=SQ_ClientGlobal_void0_8f8630 status=cleaned name=sub_1408f8630 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_void0_8f8630(SQVM_CSB2* vm)
{
    return Global_VoidCallBinding(vm, Global_VoidCall_140770D70);
}

// @decomp va=0x1408f9b10 symbol=SQ_ClientGlobal_cvar_bool_8f9b10 status=cleaned name=sub_1408f9b10 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_cvar_bool_8f9b10(SQVM_CSB2* vm)
{
    sq_pushbool_int_141061CD0(vm, g_pConVarBool_14238F138->m_nValue != 0);
    return SQ_CheckErr_CSB2(vm, 1);
}

// @decomp va=0x1408fa050 symbol=SQ_ClientGlobal_str0_8fa050 status=cleaned name=sub_1408fa050 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_str0_8fa050(SQVM_CSB2* vm)
{
    return Global_StrQueryBinding(vm, Global_StrQuery_1408B1A70);
}

// @decomp va=0x1408fc3f0 symbol=SQ_ClientGlobal_void0_8fc3f0 status=cleaned name=sub_1408fc3f0 subsys=client_entities
DECOMP_NOINLINE s32 SQ_ClientGlobal_void0_8fc3f0(SQVM_CSB2* vm)
{
    return Global_VoidCallBinding(vm, Global_VoidCall_14087FD70);
}

} // extern "C"
