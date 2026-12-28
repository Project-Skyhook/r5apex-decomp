#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client Squirrel native bindings — Batch A
// ---------------------------------------------------------------------------

struct SQA_RefObj
{
    void** vtbl;    // +0x00
    u32 _uiRef;     // +0x08
};

#pragma pack(push, 4)
struct SQA_Object
{
    u32 _type;          // +0x00
    union
    {
        float _flVec[3]; // +0x04
        struct
        {
            u32 _pad04;
            union
            {
                s32 _nInteger;
                float _flFloat;
                const char* _pStr;
                SQA_RefObj* _pRef;
                u64 _u64;
            };          // +0x08
        };
    };
}; // sizeof = 0x10
#pragma pack(pop)
static_assert(sizeof(SQA_Object) == 0x10, "SQA_Object must be 16 bytes");

struct SQA_SharedState
{
    u8 pad_00[0x4428];
    void* _errObj;      // +0x4428
    u8 pad_4430[0x08];
    int _errorFlag;     // +0x4438
};

struct SQA_VM
{
    u8 pad_00[0x58];
    SQA_Object* _args;  // +0x58
    SQA_SharedState* _ss;// +0x60
    u8 pad_68[0x10];
    u32 _top;           // +0x78
    u8 pad_7c[0x0c];
    SQA_Object* _stack; // +0x88
};

extern "C" int SQA_RaiseError(void* pErrObj, SQA_VM* v);

static __forceinline int SQA_CheckVoid(SQA_VM* v)
{
    SQA_SharedState* ss = v->_ss;
    if (ss->_errorFlag == 0)
        return 0;
    SQA_RaiseError(ss->_errObj, v);
    return -1;
}

static __forceinline int SQA_PushObj(SQA_VM* v, const SQA_Object& obj)
{
    u32 top = v->_top;
    v->_top = top + 1;
    SQA_Object* pDst = &v->_stack[top];
    if (pDst->_type & 0x08000000)
    {
        SQA_RefObj* pOld = pDst->_pRef;
        *pDst = obj;
        if (--pOld->_uiRef == 0)
        {
            typedef void (__fastcall* ReleaseFn)(void*);
            (*(ReleaseFn*)(pOld->vtbl + 1))(pOld);
        }
    }
    else
    {
        *pDst = obj;
    }

    SQA_SharedState* ss = v->_ss;
    if (ss->_errorFlag == 0)
        return 1;
    SQA_RaiseError(ss->_errObj, v);
    return -1;
}

static __forceinline int SQA_PushInt(SQA_VM* v, int val)
{
    SQA_Object obj;
    obj._type = 0x05000002;
    obj._pad04 = 0;
    obj._u64 = 0;
    obj._nInteger = val;
    return SQA_PushObj(v, obj);
}

static __forceinline int SQA_PushFloat(SQA_VM* v, float val)
{
    SQA_Object obj;
    obj._type = 0x05000004;
    obj._pad04 = 0;
    obj._u64 = 0;
    obj._flFloat = val;
    return SQA_PushObj(v, obj);
}

static __forceinline int SQA_GetInt(SQA_Object* pArg)
{
    return (pArg->_type == 0x05000002) ? pArg->_nInteger : (int)pArg->_flFloat;
}

static __forceinline float SQA_GetFloat(SQA_Object* pArg)
{
    return (pArg->_type == 0x05000004) ? pArg->_flFloat : (float)pArg->_nInteger;
}

struct SQA_ConVar
{
    u8** vtbl;
    u8 pad_08[0x64];
    int m_nInt;         // +0x6c
};

struct SQA_Ent180
{
    u8 pad_00[0x1c];
    float m_flVal;      // +0x1c
};

struct SQA_EntryB4
{
    u8 pad_00[0x60];
    int m_n60;          // +0x60 (from base 0x16068cd04 -> +0x5c? Wait 0x16068cd60 - 0x16068cd04 = 0x5c)
    u8 pad_64[0x04];
    int m_n68;          // +0x68
    u8 pad_6c[0x48];
};

extern u64 g_SQAVec2;
extern void* g_pSQASys;
extern int g_nSQAIdx0;
extern int g_nSQAIdx1;
extern u8 g_SQAEntries[];
extern void* g_pSQAGameClient;
extern SQA_ConVar* g_pSQACVarA;
extern SQA_ConVar* g_pSQACVarB;
extern SQA_ConVar* g_pSQACVarC;
extern SQA_ConVar* g_pSQACVarD;
extern SQA_ConVar* g_pSQACVarE;
extern u8* g_pSQAUI;
extern void* g_pSQAUISurf;
extern void* g_pSQAEngine;
extern int g_nSQAListCount;
extern u8** g_pSQAList;
extern float g_flSQAToggle;

// @decomp va=0x1407a7dd0 symbol=SQA_SetGlobalVec2 status=cleaned name=SQA_SetGlobalVec2 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQA_SetGlobalVec2(SQA_VM* v)
{
    SQA_Object* pArg = &v->_stack[v->_top - 1];
    float* pVec = (pArg->_type == 0x40000) ? pArg->_flVec : nullptr;
    float tmp[2];
    tmp[0] = pVec[0];
    tmp[1] = pVec[1];
    g_SQAVec2 = *(u64*)tmp;
    return SQA_CheckVoid(v);
}


// @decomp va=0x1407ab450 symbol=SQA_PushEntryField0 status=cleaned name=SQA_PushEntryField0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQA_PushEntryField0(SQA_VM* v)
{
    int val = (g_nSQAIdx0 == -1) ? -1 : *(int*)(g_SQAEntries + (s64)g_nSQAIdx1 * 0xb4 + 0x5c);
    return SQA_PushInt(v, val);
}




// @decomp va=0x1407ab8d0 symbol=SQA_SetCVarIntAndSave_A status=cleaned name=SQA_SetCVarIntAndSave_A subsys=client_entities
extern "C" DECOMP_NOINLINE int SQA_SetCVarIntAndSave_A(SQA_VM* v)
{
    int val = SQA_GetInt(&v->_args[1]);
    if (val != g_pSQACVarB->m_nInt)
    {
        typedef void (__fastcall* SetIntFn)(void*, int);
        typedef void (__fastcall* ExecFn)(void*, const char*);
        (*(SetIntFn*)(g_pSQACVarB->vtbl + 0x10))(g_pSQACVarB, val);
        (*(ExecFn*)(*(u8**)g_pSQASys + 0xb8))(g_pSQASys, "savePlayerConfig");
    }
    return SQA_CheckVoid(v);
}

// @decomp va=0x1407aba90 symbol=SQA_SetCVarIntAndSave_B status=cleaned name=SQA_SetCVarIntAndSave_B subsys=client_entities
extern "C" DECOMP_NOINLINE int SQA_SetCVarIntAndSave_B(SQA_VM* v)
{
    int val = SQA_GetInt(&v->_args[1]);
    if (val != g_pSQACVarC->m_nInt)
    {
        typedef void (__fastcall* SetIntFn)(void*, int);
        typedef void (__fastcall* ExecFn)(void*, const char*);
        (*(SetIntFn*)(g_pSQACVarC->vtbl + 0x10))(g_pSQACVarC, val);
        (*(ExecFn*)(*(u8**)g_pSQASys + 0xb8))(g_pSQASys, "savePlayerConfig");
    }
    return SQA_CheckVoid(v);
}

// @decomp va=0x1407abbb0 symbol=SQA_ClearCursorAndFlags status=cleaned name=SQA_ClearCursorAndFlags subsys=client_entities
extern "C" DECOMP_NOINLINE int SQA_ClearCursorAndFlags(SQA_VM* v)
{
    u8* pUI = g_pSQAUI;
    pUI[0x2fe] = 0;
    u16 h = *(u16*)(pUI + 0x2dc);
    if (h != 0xFFFF)
    {
        void* pSurf = g_pSQAUISurf;
        *(u16*)(pUI + 0x2dc) = 0xFFFF;
        typedef void (__fastcall* ReleaseFn)(void*, u16);
        (*(ReleaseFn*)(*(u8**)pSurf + 0x48))(pSurf, h);
    }
    pUI[0x2fc] = 0;
    return SQA_CheckVoid(v);
}

// @decomp va=0x1407abf90 symbol=SQA_PushNormalizedMetric status=cleaned name=SQA_PushNormalizedMetric subsys=client_entities
extern "C" DECOMP_NOINLINE int SQA_PushNormalizedMetric(SQA_VM* v)
{
    SQA_Object obj;
    obj._type = 0x05000004;
    obj._pad04 = 0;
    obj._u64 = 0;
    typedef SQA_Ent180* (__fastcall* GetFn)(void*);
    SQA_Ent180* p = (*(GetFn*)(*(u8**)g_pSQAEngine + 0x180))(g_pSQAEngine);
    obj._flFloat = (p->m_flVal - 1.75f) / -1.5f;
    return SQA_PushObj(v, obj);
}

// @decomp va=0x1407ac7b0 symbol=SQA_ToggleDualCVars status=cleaned name=SQA_ToggleDualCVars subsys=client_entities
extern "C" DECOMP_NOINLINE int SQA_ToggleDualCVars(SQA_VM* v)
{
    typedef void (__fastcall* SetIntFn)(void*, int);
    int newVal = (g_pSQACVarD->m_nInt == 0 && g_pSQACVarE->m_nInt == 0) ? 1 : 0;
    (*(SetIntFn*)(g_pSQACVarD->vtbl + 0x10))(g_pSQACVarD, newVal);
    (*(SetIntFn*)(g_pSQACVarE->vtbl + 0x10))(g_pSQACVarE, newVal);
    return SQA_CheckVoid(v);
}


// @decomp va=0x1407ad8d0 symbol=SQA_SetUIBoolAndFloat status=cleaned name=SQA_SetUIBoolAndFloat subsys=client_entities
extern "C" DECOMP_NOINLINE int SQA_SetUIBoolAndFloat(SQA_VM* v)
{
    int b = v->_args[1]._nInteger;
    g_pSQAUI[0x3dc] = (b != 0);
    float f = (b != 0) ? 1.0f : 0.0f;
    SQA_SharedState* ss = v->_ss;
    g_flSQAToggle = f;
    if (ss->_errorFlag == 0)
        return 0;
    SQA_RaiseError(ss->_errObj, v);
    return -1;
}
