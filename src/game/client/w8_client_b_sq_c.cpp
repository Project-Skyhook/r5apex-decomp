#include "tier0/platform.h"
#include <math.h>
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client Squirrel native bindings and netvar/entity accessors
// ---------------------------------------------------------------------------

struct SQC_VObj
{
    void* vtbl;
};

struct SQC_RefObj
{
    void* vtbl;     // +0x00
    u32   _uiRef;   // +0x08
};

#pragma pack(push, 4)
struct SQC_Object
{
    u32 _type;      // +0x00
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
                SQC_RefObj* _pRef;
                u64         _u64;
            };
        };
    };
};
#pragma pack(pop)
static_assert(sizeof(SQC_Object) == 0x10, "SQC_Object must be 16 bytes");

struct SQC_SharedState
{
    u8    pad_00[0x4428];
    void* _errObj;      // +0x4428
    u64   _pad4430;
    s32   _errorFlag;   // +0x4438
};

struct SQC_VM
{
    u8               pad_00[0x58];
    SQC_Object*      _stackbase;    // +0x58
    SQC_SharedState* _sharedstate;  // +0x60
    u8               pad_68[0x10];
    u32              _top;          // +0x78
    u32              _pad7c;
    u64              _pad80;
    SQC_Object*      _stack;        // +0x88
};

extern "C" void SQC_RaiseError(void* errObj, SQC_VM* v);
extern "C" void SQC_PushBool(SQC_VM* v, u32 val);
extern "C" void SQC_Call1055BF0(void* a1, void* a2, SQC_Object* args, int nArgs);
extern "C" SQC_VObj* SQC_GetEntity(SQC_VM* v, SQC_Object* slot, void* pTypeInfo);
extern "C" __declspec(dllimport) int SQC_GetCurThreadSlot(void);
extern "C" __declspec(dllimport) bool SQC_CheckEntFlag(void* pEnt);

extern void* g_pSQCEntTypeInfo;
extern SQC_VObj* g_pSQCEngine;
extern SQC_VObj* g_pSQCRender;
extern SQC_VObj* g_pSQCSound;
extern SQC_VObj* g_pSQCCvar;
extern SQC_VObj g_SQCCmdLine;
extern SQC_VObj g_SQCMatchObj;
extern u8 g_bSQCCmdLineReady;
extern u8 g_bSQCFlag709;
extern int g_nSQCMode45C;
extern u8 g_bSQCLoggedIn;
extern int g_nSQCPartyState;
extern void* g_pSQCPartyPtr;
extern u8 g_bSQCReady95;
extern int g_nSQCGameState;
extern u8 g_bSQCState0D8;
extern u8 g_bSQCState1D8;
extern int g_nSQCState128;
extern u8 g_bSQCFa4;
extern int g_nSQCFa0;
extern int g_nSQCState260;
extern int g_nSQCState0E8;
extern u8 g_bSQCState2E7;
extern int g_nSQCState39C;
extern u8 g_SQCStaticCvar[0x6c];
extern u8 g_bSQCStaticCvarFlag;
extern int g_nSQCGlobalAbc;
extern float* g_pSQCGlobals;
extern float g_flSQCLastTime;

extern int g_nSQCMainThread;
extern int g_SQCThreadIdx[2];
extern void* g_SQCThreadVM[2][64];
extern void* g_pSQCVM_A;
extern void* g_pSQCVM_B;
extern u8* g_SQCSlotTables[];

struct SQC_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern SQC_EntInfo g_SQCEntList[];

static __forceinline int SQC_Finish(SQC_VM* v, int nRet)
{
    SQC_SharedState* ss = v->_sharedstate;
    if (ss->_errorFlag == 0)
        return nRet;
    SQC_RaiseError(ss->_errObj, v);
    return -1;
}

static __forceinline void SQC_PushIntObj(SQC_VM* v, s32 val)
{
    SQC_Object obj;
    obj._type = 0x05000002;
    obj._pad04 = 0;
    obj._u64 = 0;
    obj._nInteger = val;
    u32 top = v->_top;
    v->_top = top + 1;
    SQC_Object* pSlot = &v->_stack[top];
    if (pSlot->_type & 0x08000000u)
    {
        SQC_RefObj* pRef = pSlot->_pRef;
        *pSlot = obj;
        if (--pRef->_uiRef == 0)
        {
            typedef void (__fastcall* ReleaseFn)(SQC_RefObj*);
            (*(ReleaseFn*)((u8*)pRef->vtbl + 0x08))(pRef);
        }
    }
    else
    {
        *pSlot = obj;
    }
}



struct SQC_StrBuf { u8* m_pMemory; s64 m_nAllocCnt; s64 m_nGrow; s64 m_pad18; s64 m_pad20; u8 m_flags; u8 m_flags2; u8 m_pad2a[6]; s64 m_nLen; s64 m_nOffset; bool (__fastcall* Grow)(SQC_StrBuf*, s64); };

// @decomp va=0x1407a81b0 symbol=SQN_7A81B0 status=cleaned name=sub_1407a81b0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_7A81B0(SQC_VM* v)
{
    SQC_VObj* pCmd = !g_bSQCCmdLineReady ? nullptr : &g_SQCCmdLine;
    typedef int (__fastcall* CheckParmFn)(SQC_VObj*, const char*);
    bool bHas = (*(CheckParmFn*)((u8*)pCmd->vtbl + 0x58))(pCmd, "-force_pve") != 0;
    SQC_PushBool(v, bHas);
    return SQC_Finish(v, 1);
}



// @decomp va=0x1407a9c80 symbol=SQN_7A9C80 status=cleaned name=sub_1407a9c80 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_7A9C80(SQC_VM* v)
{
    typedef int (__fastcall* IntFn)(SQC_VObj*);
    typedef bool (__fastcall* BoolFn)(SQC_VObj*);
    if ((*(IntFn*)((u8*)g_pSQCEngine->vtbl + 0xc58))(g_pSQCEngine) > 0 &&
        (*(BoolFn*)((u8*)g_pSQCEngine->vtbl + 0xcc0))(g_pSQCEngine))
        SQC_PushBool(v, 1);
    else
        SQC_PushBool(v, 0);
    return SQC_Finish(v, 1);
}

// @decomp va=0x1407af8d0 symbol=SQN_7AF8D0 status=cleaned name=sub_1407af8d0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_7AF8D0(SQC_VM* v)
{
    bool bVal = SQC_CheckEntFlag((u8*)v->_stackbase[1]._u64 + 0x40);
    SQC_PushBool(v, bVal ? 1 : 0);
    return SQC_Finish(v, 1);
}


// @decomp va=0x1407b0b40 symbol=SQN_7B0B40 status=cleaned name=sub_1407b0b40 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_7B0B40(SQC_VM* v)
{
    float dt = g_pSQCGlobals[4] - g_flSQCLastTime;
    bool bVal = (float)fabs((double)dt) < 0.1f;
    SQC_PushBool(v, bVal ? 1 : 0);
    return SQC_Finish(v, 1);
}






extern SQC_StrBuf g_SQCStrBuf;



extern "C" void SQC_Warning(const char* fmt, ...);


struct SQC_NetVarDesc
{
    u64   m_pad00;      // +0x00
    int   m_nTableIdx;  // +0x08
    int   m_nType;      // +0x0c
    int   m_nOffset;    // +0x10
    u32   m_pad14;      // +0x14
    float m_flMin;      // +0x18
    float m_flMax;      // +0x1c
    u8    m_pad20[0x18];// sizeof = 0x38
};

struct SQC_NetVarData
{
    u8  m_pad00[0x38];
    u16 m_shorts[0x20];
    int m_ints[0x65];
};

extern SQC_NetVarDesc g_SQCNetVarDescs[];
extern SQC_NetVarData g_SQCNetVarData[];

// @decomp va=0x140889ba0 symbol=NetVar_GetLocalFloat_889BA0 status=cleaned name=sub_140889ba0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool NetVar_GetLocalFloat_889BA0(const char* name, int varIdx, float* pOut)
{
    s64 idx = varIdx;
    SQC_NetVarData* pData = &g_SQCNetVarData[g_SQCNetVarDescs[idx].m_nTableIdx];
    switch (g_SQCNetVarDescs[idx].m_nType)
    {
    case 4:
    {
        float range = g_SQCNetVarDescs[idx].m_flMax - g_SQCNetVarDescs[idx].m_flMin;
        u16 raw = pData->m_shorts[g_SQCNetVarDescs[idx].m_nOffset];
        *pOut = (float)raw * (range / 1023.0f) + g_SQCNetVarDescs[idx].m_flMin;
        return true;
    }
    case 5:
    {
        *pOut = (float)pData->m_shorts[g_SQCNetVarDescs[idx].m_nOffset];
        return true;
    }
    default:
        SQC_Warning("Network var \"%s\" is not a float", name);
        return false;
    }
}

static __forceinline u8* SQC_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    SQC_EntInfo* pInfo = &g_SQCEntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}

