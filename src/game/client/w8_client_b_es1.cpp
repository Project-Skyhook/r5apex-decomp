#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client Squirrel script native bindings (batch 1)
// ---------------------------------------------------------------------------

#pragma pack(push, 4)
struct ES1_Object
{
    u32 _type;
    union
    {
        struct
        {
            u32 _pad04;
            union
            {
                s32         _nInteger;
                float       _flFloat;
                const char* _pStr;
                u64         _u64;
            };
        };
        float _vec[3];
    };
};
#pragma pack(pop)
static_assert(sizeof(ES1_Object) == 0x10, "ES1_Object must be 16 bytes");

struct ES1_SharedState
{
    u8    pad_00[0x4428];
    void* _errObj;
    u64   _pad4430;
    s32   _errorFlag;
};

struct ES1_VM
{
    u8               pad_00[0x58];
    ES1_Object*      _stackbase;
    ES1_SharedState* _sharedstate;
};

struct ES1_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};

struct ES1_DescEntry
{
    void* m_pEnt;
    void* m_pSub;
    u8*   m_pData;
};

struct ES1_HashSlot
{
    u64 m_key;
    u64 m_pad08;
    u8* m_pVal;
    u64 m_pad18;
};

extern "C" void ES1_RaiseError(void* errObj, ES1_VM* v);
extern "C" void ES1_PushBool(ES1_VM* v, u32 val);
extern "C" void ES1_PushInt(ES1_VM* v, s32 val);
extern "C" void ES1_PushString(ES1_VM* v, const char* s, s32 len);
extern "C" void ES1_NewTable(ES1_VM* v, s32 initialCapacity);
extern "C" void ES1_ArrayAppend(ES1_VM* v, s32 idx);
extern "C" void* ES1_GetEntity(ES1_VM* v, ES1_Object* slot, void* pTypeInfo);
extern "C" void ES1_Warning(const char* fmt, ...);
extern "C" void ES1_Error(const char* fmt, ...);
extern "C" void ES1_Call_8CE600(void* pObj, int a, int b, int c, int d, float e, float f, int g);
extern "C" void ES1_Call_7FB800(int a, int b, void* pObj, int c, int d, const float* pVec);
extern "C" void ES1_Call_8744D0(void* pObj, float a, float b, float c, float d);
extern "C" void ES1_Call_774880(void* pObj, int a, const char* s1, const char* s2, int b);
extern "C" void ES1_Call_774720(void* pObj, const float* v1, const float* v2);
extern "C" void ES1_Call_8B3B60(void* pObj, const char* s, ES1_Object* opt);
extern "C" const char* ES1_Call_68DB80(void* self, int idx);
extern "C" const char* ES1_Call_66D5A0(void* pEnt);
extern "C" const char* ES1_Call_82CA80(int a, const char* s, bool b);
extern "C" void ES1_Call_925080(void** out, const char* name);
extern "C" int* ES1_Call_7F1DD0(ES1_VM* v, int a, int b);
extern "C" bool ES1_Call_82D5C0(ES1_Object* pObj);
extern "C" bool ES1_Call_8ECD80(const char* s1, const char* s2);
extern "C" bool ES1_Call_82C240(const char* s, bool b);

extern void* g_pES1EntTypeInfo;
extern void* g_pES1PlayerTypeInfo;
extern u16   g_wES1InvalidHandle;
extern ES1_DescEntry* g_pES1Descs;
extern const char g_szES1Warn1[];
extern const char* g_szES1StrA;
extern const char* g_szES1StrB;
extern const char g_szES1Empty[];
extern const char g_szES1CvarName[];
extern const char g_szES1Warn2[];
extern const char g_szES1Err1[];
extern void* g_pES1Ptr_456;
extern void* g_pES1Ptr_07d;
extern u32   g_uES1LocalHandle;
extern u16   g_wES1LocalSerial;
extern ES1_EntInfo g_ES1EntList[];
extern ES1_HashSlot g_ES1HashTable[];
extern int   g_nES1ThreadIdx;
extern u8    g_bES1Flag22b;
extern u8    g_bES1Flag21f;
extern void* g_pES1PtrE92;
extern u8    g_bES1FlagE17;

static __forceinline int ES1_Finish(ES1_VM* v, int nRet)
{
    ES1_SharedState* ss = v->_sharedstate;
    if (ss->_errorFlag == 0)
        return nRet;
    ES1_RaiseError(ss->_errObj, v);
    return -1;
}

static __forceinline s32 ES1_AsInt(const ES1_Object* o)
{
    return (o->_type == 0x05000002u) ? o->_nInteger : (s32)o->_flFloat;
}

static __forceinline float ES1_AsFloat(const ES1_Object* o)
{
    return (o->_type == 0x05000004u) ? o->_flFloat : (float)o->_nInteger;
}


// @decomp va=0x1407acd90 symbol=ES1_7ACD90 status=cleaned name=sub_1407acd90 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_7ACD90(ES1_VM* v)
{
    ES1_PushString(v, g_szES1StrA, -1);
    return ES1_Finish(v, 1);
}

// @decomp va=0x1407acde0 symbol=ES1_7ACDE0 status=cleaned name=sub_1407acde0 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_7ACDE0(ES1_VM* v)
{
    ES1_PushString(v, g_szES1StrB, -1);
    return ES1_Finish(v, 1);
}

// @decomp va=0x140847750 symbol=ES1_847750 status=cleaned name=sub_140847750 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_847750(ES1_VM* v)
{
    ES1_PushBool(v, g_pES1Ptr_456 != nullptr);
    return ES1_Finish(v, 1);
}

// @decomp va=0x1407ad660 symbol=ES1_7AD660 status=cleaned name=sub_1407ad660 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_7AD660(ES1_VM* v)
{
    ES1_PushBool(v, 0);
    return ES1_Finish(v, 1);
}










// @decomp va=0x1407ac840 symbol=ES1_7AC840 status=cleaned name=sub_1407ac840 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_7AC840(ES1_VM* v)
{
    void* arr[2];
    ES1_Call_925080(arr, g_szES1CvarName);
    u8* pCvar = (u8*)arr[1 + (s64)g_nES1ThreadIdx * 2];
    ES1_PushBool(v, *(int*)(pCvar + 0x6c) == 0);
    return ES1_Finish(v, 1);
}

// @decomp va=0x140842130 symbol=ES1_842130 status=cleaned name=sub_140842130 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_842130(ES1_VM* v)
{
    int* pVal = ES1_Call_7F1DD0(v, 1, -1);
    int ret = 1;
    if (!pVal)
        ret = -1;
    else
        ES1_PushInt(v, *pVal);
    ES1_SharedState* ss = v->_sharedstate;
    if (ss->_errorFlag != 0)
    {
        ES1_RaiseError(ss->_errObj, v);
        return -1;
    }
    return ret;
}


// @decomp va=0x1408fa0b0 symbol=ES1_8FA0B0 status=cleaned name=sub_1408fa0b0 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_8FA0B0(ES1_VM* v)
{
    u8 b;
    if (!g_bES1Flag22b)
    {
        ES1_Warning(g_szES1Warn2);
        b = 1;
    }
    else
    {
        b = g_bES1Flag21f;
    }
    ES1_PushBool(v, b);
    return ES1_Finish(v, 1);
}


// @decomp va=0x1407aa860 symbol=ES1_7AA860 status=cleaned name=sub_1407aa860 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_7AA860(ES1_VM* v)
{
    if (!g_pES1PtrE92)
        ES1_Error(g_szES1Err1);
    ES1_PushBool(v, g_bES1FlagE17);
    return ES1_Finish(v, 1);
}


// @decomp va=0x140847d40 symbol=ES1_847D40 status=cleaned name=sub_140847d40 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_847D40(ES1_VM* v)
{
    ES1_Object* sb = v->_stackbase;
    const char* s = (const char*)(sb[1]._u64 + 0x40);
    bool b = ES1_Call_82C240(s, sb[2]._nInteger != 0);
    ES1_PushBool(v, b);
    return ES1_Finish(v, 1);
}
