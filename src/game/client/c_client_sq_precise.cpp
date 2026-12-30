// Client Squirrel natives, netvar reads, and persistent state helpers (float_control precise).
#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include "vscript/native_calls.h"
#pragma float_control(precise, on)
#include <math.h>

// ===========================================================================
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

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client Squirrel native bindings — Batch B
// ---------------------------------------------------------------------------

struct SQB_RefObj
{
    void** vtbl;    // +0x00
    u32 _uiRef;     // +0x08
};

#pragma pack(push, 4)
struct SQB_Object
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
                SQB_RefObj* _pRef;
                u64 _u64;
            };          // +0x08
        };
    };
}; // sizeof = 0x10
#pragma pack(pop)
static_assert(sizeof(SQB_Object) == 0x10, "SQB_Object must be 16 bytes");

struct SQB_SharedState
{
    u8 pad_00[0x4428];
    void* _errObj;      // +0x4428
    u8 pad_4430[0x08];
    int _errorFlag;     // +0x4438
};

struct SQB_VM
{
    u8 pad_00[0x58];
    SQB_Object* _args;  // +0x58
    SQB_SharedState* _ss;// +0x60
    u8 pad_68[0x10];
    u32 _top;           // +0x78
    u8 pad_7c[0x0c];
    SQB_Object* _stack; // +0x88
};

extern "C" int SQB_RaiseError(void* pErrObj, SQB_VM* v);

static __forceinline int SQB_CheckVoid(SQB_VM* v)
{
    SQB_SharedState* ss = v->_ss;
    if (ss->_errorFlag == 0)
        return 0;
    SQB_RaiseError(ss->_errObj, v);
    return -1;
}

static __forceinline int SQB_PushObj(SQB_VM* v, const SQB_Object& obj)
{
    u32 top = v->_top;
    v->_top = top + 1;
    SQB_Object* pDst = &v->_stack[top];
    if (pDst->_type & 0x08000000)
    {
        SQB_RefObj* pOld = pDst->_pRef;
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

    SQB_SharedState* ss = v->_ss;
    if (ss->_errorFlag == 0)
        return 1;
    SQB_RaiseError(ss->_errObj, v);
    return -1;
}

static __forceinline int SQB_PushInt(SQB_VM* v, int val)
{
    SQB_Object obj;
    obj._type = 0x05000002;
    obj._pad04 = 0;
    obj._u64 = 0;
    obj._nInteger = val;
    return SQB_PushObj(v, obj);
}

static __forceinline int SQB_PushFloat(SQB_VM* v, float val)
{
    SQB_Object obj;
    obj._type = 0x05000004;
    obj._pad04 = 0;
    obj._u64 = 0;
    obj._flFloat = val;
    return SQB_PushObj(v, obj);
}

static __forceinline int SQB_GetInt(SQB_Object* pArg)
{
    return (pArg->_type == 0x05000002) ? pArg->_nInteger : (int)pArg->_flFloat;
}

static __forceinline float SQB_GetFloat(SQB_Object* pArg)
{
    return (pArg->_type == 0x05000004) ? pArg->_flFloat : (float)pArg->_nInteger;
}

struct SQB_ICVar
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void* FindVar(const char* name) = 0; // +0x80
};

struct SQB_ConVarBase
{
    virtual void v0() = 0;
    virtual void SetValue(int val) = 0;          // +0x08 (swapped for test)
    virtual void SetValue(float val) = 0;        // +0x10
    virtual void SetValue(const char* val) = 0;  // +0x18
};

struct SQB_ConVarData
{
    u8 pad_00[0x28];
    float m_flValue;    // +0x28
};

struct SQB_GlobalVars
{
    u8 pad_00[0x10];
    float m_flCurTime;  // +0x10
};

struct SQB_SoundState
{
    u8 pad_00[0xec];
    int m_nTime;        // +0xec
    int m_bFlag;        // +0xf0
};

extern u8* g_pSQBViewCfg;
extern SQB_ICVar* g_pSQBCVar;
extern u8 g_SQBEmptyConVar[0x40];
extern u8 g_SQBEmptyConVarBase;
extern bool g_bSQBWarned;
extern u8* g_pSQBUseLiveFPS;
extern void* g_pSQBEngine;
extern double g_dSQBFrameTime;
extern SQB_GlobalVars* g_pSQBGlobals;
extern float g_SQBCamParams[6];
extern SQB_SoundState* g_pSQBSoundState;
extern u8** g_pSQBDebugDraw;
extern float g_flSQBValA;
extern float g_flSQBValB;
extern void* g_pSQBMatSys;
extern u8 g_SQBLocalSys[0x08];
extern bool g_bSQBLocalSysValid;

static __forceinline u8* SQB_FindConVarRef(const char* name)
{
    u8* pBase = g_pSQBCVar ? (u8*)g_pSQBCVar->FindVar(name) : g_SQBEmptyConVar;
    u8* pObj = pBase ? (pBase + 0x40) : nullptr;
    if (!pObj)
        pObj = &g_SQBEmptyConVarBase;
    else if (pObj == &g_SQBEmptyConVarBase)
    {
        if (!g_pSQBCVar && g_bSQBWarned)
            g_bSQBWarned = false;
    }
    return pObj;
}

// @decomp va=0x1407b0c70 symbol=SQB_SetViewPair status=cleaned name=SQB_SetViewPair subsys=client_entities
extern "C" DECOMP_NOINLINE int SQB_SetViewPair(SQB_VM* v)
{
    float b = SQB_GetFloat(&v->_args[2]);
    float a = SQB_GetFloat(&v->_args[1]);
    u8* p = g_pSQBViewCfg;
    *(float*)(p + 0xa1c) = a;
    *(float*)(p + 0xa20) = b;
    return SQB_CheckVoid(v);
}




// @decomp va=0x1407b12b0 symbol=SQB_GetFPS status=cleaned name=SQB_GetFPS subsys=client_entities
extern "C" DECOMP_NOINLINE int SQB_GetFPS(SQB_VM* v)
{
    double dt;
    if (*(int*)(g_pSQBUseLiveFPS + 0x6c) != 0)
    {
        typedef double (__fastcall* GetDTFn)(void*);
        dt = (*(GetDTFn*)(*(u8**)g_pSQBEngine + 0x4c8))(g_pSQBEngine);
        g_dSQBFrameTime = dt;
    }
    else
    {
        dt = g_dSQBFrameTime;
    }
    float fps = (0.0 >= dt) ? 0.0f : (float)(1.0 / dt);
    return SQB_PushFloat(v, fps);
}


// @decomp va=0x1407b1a40 symbol=SQB_SetCamParams5 status=cleaned name=SQB_SetCamParams5 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQB_SetCamParams5(SQB_VM* v)
{
    float p4 = SQB_GetFloat(&v->_args[5]);
    float p3 = SQB_GetFloat(&v->_args[4]);
    float p2 = SQB_GetFloat(&v->_args[3]);
    float p1 = SQB_GetFloat(&v->_args[2]);
    float p0 = SQB_GetFloat(&v->_args[1]);
    g_SQBCamParams[0] = p0;
    g_SQBCamParams[1] = p1;
    g_SQBCamParams[2] = p2;
    g_SQBCamParams[3] = p3;
    g_SQBCamParams[4] = p4;
    g_SQBCamParams[5] = g_pSQBGlobals->m_flCurTime;
    return SQB_CheckVoid(v);
}

// @decomp va=0x1407b1b30 symbol=SQB_LatchSoundTime status=cleaned name=SQB_LatchSoundTime subsys=client_entities
extern "C" DECOMP_NOINLINE int SQB_LatchSoundTime(SQB_VM* v)
{
    if (g_pSQBSoundState->m_bFlag != 0)
    {
        SQB_GlobalVars* pGlobals = g_pSQBGlobals;
        g_pSQBSoundState->m_bFlag = 0;
        g_pSQBSoundState->m_nTime = *(int*)&pGlobals->m_flCurTime;
    }
    return SQB_CheckVoid(v);
}

struct SQB_EventData
{
    int type;       // +0x00
    float f0;       // +0x04
    float f1;       // +0x08
    float f2;       // +0x0c
    float vec[3];   // +0x10
};


// @decomp va=0x140848f80 symbol=SQB_SetScaledPair status=cleaned name=SQB_SetScaledPair subsys=client_entities
extern "C" DECOMP_NOINLINE int SQB_SetScaledPair(SQB_VM* v)
{
    float b = SQB_GetFloat(&v->_args[2]);
    float a = SQB_GetFloat(&v->_args[1]);
    float bias = (a > 4.0f) ? 0.1f : 0.0f;
    g_flSQBValA = b;
    g_flSQBValB = a * 0.5f + bias;
    return SQB_CheckVoid(v);
}

// @decomp va=0x140849be0 symbol=SQB_PushMatSysLookup status=cleaned name=SQB_PushMatSysLookup subsys=client_entities
extern "C" DECOMP_NOINLINE int SQB_PushMatSysLookup(SQB_VM* v)
{
    const char* pName = v->_args[1]._pStr + 0x40;
    SQB_Object obj;
    obj._type = 0x05000002;
    obj._pad04 = 0;
    obj._u64 = 0;
    typedef int (__fastcall* LookupFn)(void*, int, const char*, int, void*);
    obj._nInteger = (*(LookupFn*)(*(u8**)g_pSQBMatSys + 0x40))(g_pSQBMatSys, 0, pName, -1, nullptr);
    return SQB_PushObj(v, obj);
}

// ===========================================================================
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

extern "C" void SQC_Call1055BF0(void* a1, void* a2, SQC_Object* args, int nArgs);
extern "C" SQC_VObj* SQC_GetEntity(SQC_VM* v, SQC_Object* slot, void* pTypeInfo);
extern "C" __declspec(dllimport) int SQC_GetCurThreadSlot(void);
extern "C" bool (*g_CheckEntityFlag_14D410A80)(void* pEnt);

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
    ScriptNative::PopPendingError(ss->_errObj, v);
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
    ScriptNative::PushBool(v, bHas);
    return SQC_Finish(v, 1);
}



// @decomp va=0x1407a9c80 symbol=SQN_7A9C80 status=cleaned name=sub_1407a9c80 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_7A9C80(SQC_VM* v)
{
    typedef int (__fastcall* IntFn)(SQC_VObj*);
    typedef bool (__fastcall* BoolFn)(SQC_VObj*);
    if ((*(IntFn*)((u8*)g_pSQCEngine->vtbl + 0xc58))(g_pSQCEngine) > 0 &&
        (*(BoolFn*)((u8*)g_pSQCEngine->vtbl + 0xcc0))(g_pSQCEngine))
        ScriptNative::PushBool(v, 1);
    else
        ScriptNative::PushBool(v, 0);
    return SQC_Finish(v, 1);
}

// @decomp va=0x1407af8d0 symbol=SQN_7AF8D0 status=cleaned name=sub_1407af8d0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_7AF8D0(SQC_VM* v)
{
    bool bVal = g_CheckEntityFlag_14D410A80((u8*)v->_stackbase[1]._u64 + 0x40);
    ScriptNative::PushBool(v, bVal ? 1 : 0);
    return SQC_Finish(v, 1);
}


// @decomp va=0x1407b0b40 symbol=SQN_7B0B40 status=cleaned name=sub_1407b0b40 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_7B0B40(SQC_VM* v)
{
    float dt = g_pSQCGlobals[4] - g_flSQCLastTime;
    bool bVal = (float)fabs((double)dt) < 0.1f;
    ScriptNative::PushBool(v, bVal ? 1 : 0);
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

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client Squirrel native helpers and CGameUI disconnect paths
// ---------------------------------------------------------------------------

struct SQD_VObj
{
    void* vtbl;
};

#pragma pack(push, 4)
struct SQD_Object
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
static_assert(sizeof(SQD_Object) == 0x10, "SQD_Object must be 16 bytes");

struct SQD_SharedState
{
    u8    pad_00[0x4428];
    void* _errObj;
    u64   _pad4430;
    s32   _errorFlag;
};

struct SQD_VM
{
    u8               pad_00[0x58];
    SQD_Object*      _stackbase;
    SQD_SharedState* _sharedstate;
};

extern "C" void SQD_PushString(SQD_VM* v, const char* s, s32 len);
extern "C" void SQD_Call1055BF0(void* a1, void* a2, void* a3, u32 nArgs, u64 z1, u64 z2);
extern "C" __declspec(dllimport) int SQD_GetCurThreadSlot(void);

extern SQD_VObj g_SQDCmdLine;
extern u8 g_bSQDCmdLineReady;
extern const char g_szSQDEmpty[];

extern int g_nSQDMainThread;
struct SQD_TLS { int idx[2]; void* pad; };
extern void* g_SQDTLSTable[2][512];
extern void* g_pSQDVM_A;
extern void* g_pSQDVM_B;
extern void* g_pSQDVM_Sentinel;
extern u8 g_SQDThreadFlags[];

static __forceinline int SQD_Finish(SQD_VM* v, int nRet)
{
    SQD_SharedState* ss = v->_sharedstate;
    if (ss->_errorFlag == 0)
        return nRet;
    ScriptNative::PopPendingError(ss->_errObj, v);
    return -1;
}

static __forceinline u8* SQD_GetCurVM(void)
{
    int slot = (SQD_GetCurThreadSlot() != g_nSQDMainThread);
    s64 idx = ((int*)g_SQDTLSTable)[slot];
    if (idx)
    {
        u8* pVM = (u8*)g_SQDTLSTable[slot][idx];
        if (pVM)
            return pVM;
    }
    return (u8*)(slot ? g_pSQDVM_B : g_pSQDVM_A);
}

// @decomp va=0x1408f7a70 symbol=SQN_8F7A70 status=cleaned name=sub_1408f7a70 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_8F7A70(SQD_VM* v)
{
    const char* name = (const char*)(v->_stackbase[1]._u64 + 0x40);
    SQD_VObj* pCmd = !g_bSQDCmdLineReady ? nullptr : &g_SQDCmdLine;
    typedef const char* (__fastcall* ParmValFn)(SQD_VObj*, const char*, const char*);
    const char* val = (*(ParmValFn*)((u8*)pCmd->vtbl + 0x48))(pCmd, name, g_szSQDEmpty);
    SQD_PushString(v, val, -1);
    return SQD_Finish(v, 1);
}

// @decomp va=0x1408f7af0 symbol=SQN_8F7AF0 status=cleaned name=sub_1408f7af0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_8F7AF0(SQD_VM* v)
{
    const char* name = (const char*)(v->_stackbase[1]._u64 + 0x40);
    SQD_VObj* pCmd = !g_bSQDCmdLineReady ? nullptr : &g_SQDCmdLine;
    typedef const char* (__fastcall* FindParmFn)(SQD_VObj*, const char*, u64);
    const char* res = (*(FindParmFn*)((u8*)pCmd->vtbl + 0x20))(pCmd, name, 0);
    ScriptNative::PushBool(v, res != nullptr);
    return SQD_Finish(v, 1);
}




// @decomp va=0x1408f7ff0 symbol=SQN_8F7FF0 status=cleaned name=sub_1408f7ff0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_8F7FF0(SQD_VM* v)
{
    SQD_VObj* pCmd = !g_bSQDCmdLineReady ? nullptr : &g_SQDCmdLine;
    typedef int (__fastcall* CheckParmFn)(SQD_VObj*, const char*);
    bool bHas = (*(CheckParmFn*)((u8*)pCmd->vtbl + 0x58))(pCmd, "-buildcubemaps") != 0;
    ScriptNative::PushBool(v, bHas);
    return SQD_Finish(v, 1);
}

// @decomp va=0x1408fa170 symbol=SQN_8FA170 status=cleaned name=sub_1408fa170 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_8FA170(SQD_VM* v)
{
    SQD_Object* sb = v->_stackbase;
    float dx = sb[1]._vec[0] - sb[2]._vec[0];
    float dy = sb[1]._vec[1] - sb[2]._vec[1];
    float dz = sb[1]._vec[2] - sb[2]._vec[2];
    float dot = dx * sb[3]._vec[0] + dy * sb[3]._vec[1] + dz * sb[3]._vec[2];
    ScriptNative::PushBool(v, dot > 0.0f);
    return SQD_Finish(v, 1);
}

struct SQD_PanelVec
{
    SQD_VObj** m_pMemory;       // +0x00
    s64        m_nAllocCnt;     // +0x08
    s64        m_nGrowSize;     // +0x10
    int        m_Size;          // +0x18
};

extern SQD_PanelVec g_SQDPanels;
extern void* g_pSQDCallback;
extern void* g_pSQDVMEngine;
extern void* g_pSQDMsgTarget;
extern SQD_VObj g_SQDMsgPool;
extern SQD_VObj* g_pSQDSurface;

static __forceinline void SQD_DisconnectBody(void)
{
    for (int i = g_SQDPanels.m_Size - 1; i >= 0; --i)
    {
        SQD_VObj* pPanel = g_SQDPanels.m_pMemory[i];
        if (!pPanel)
            continue;
        u8* pb = (u8*)pPanel;
        if (!pb[0x477])
            continue;
        typedef void (__fastcall* SetVisFn)(SQD_VObj*, int);
        (*(SetVisFn*)((u8*)pPanel->vtbl + 0x130))(pPanel, 0);
        *(int*)(pb + 0x46c) = 1;
        if (g_pSQDCallback)
            SQD_Call1055BF0(g_pSQDVMEngine, g_pSQDCallback, nullptr, 0, 0, 0);
    }

    if (!g_pSQDMsgTarget)
        return;

    typedef u8* (__fastcall* AllocMsgFn)(SQD_VObj*, int);
    u8* pMsg = (*(AllocMsgFn*)((u8*)g_SQDMsgPool.vtbl + 0x08))(&g_SQDMsgPool, 0x50);
    if (pMsg)
    {
        *(u32*)pMsg &= 0xff000000u;
        pMsg[3] = 0;
        *(u32*)(pMsg + 0x28) = 0;
        *(u64*)(pMsg + 0x38) = 0;
        *(u64*)(pMsg + 0x30) = 0;
        *(u64*)(pMsg + 0x40) = 0;
        *(u64*)(pMsg + 0x08) = 0;
        *(u64*)(pMsg + 0x10) = 0;
        *(u64*)(pMsg + 0x18) = 0;
        u32 sym = 0xFFFFFFFFu;
        typedef int (__fastcall* FindSymFn)(SQD_VObj*, u32*, const char*, u8);
        int extra = (*(FindSymFn*)((u8*)g_SQDMsgPool.vtbl + 0x50))(&g_SQDMsgPool, &sym, "DisconnectedFromGame", 1);
        *(u32*)pMsg = (*(u32*)pMsg & 0xff000000u) | (sym & 0xffffffu);
        pMsg[3] = (u8)extra;
        *(u16*)(pMsg + 0x2a) = (u16)(extra >> 8);
    }
    typedef void (__fastcall* PostMsgFn)(SQD_VObj*, void*, void*, u32, float);
    (*(PostMsgFn*)((u8*)g_pSQDSurface->vtbl + 0xb8))(g_pSQDSurface, g_pSQDMsgTarget, pMsg, 0, 0.0f);
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client input, playlist query, and netvar accessor helpers
// ---------------------------------------------------------------------------

struct DDB_VObj
{
    void* vtbl;
};

struct DDB_ConVar
{
    u8 pad_00[0x6c];
    int m_nValue; // +0x6c
};

extern DDB_VObj* g_pDDBEngine;
extern DDB_VObj* g_pDDBInputSys;
extern DDB_VObj* g_pDDBKeySystem;
extern DDB_VObj* g_pDDBUI;
extern DDB_ConVar* g_pDDBConVar1;
extern DDB_ConVar* g_pDDBConVar2;

extern "C" void DDB_Strncpy(char* dst, const char* src, int maxLen);
extern "C" __declspec(dllimport) int DDB_GetCurThreadSlot(void);

extern int g_nDDBMainThread;
extern void* g_DDBTLSTable[2][512];
extern void* g_pDDBVM_A;
extern void* g_pDDBVM_B;
extern void* g_pDDBVM_Sentinel;

extern u8 g_DDBButtonRemap[0x8b];
extern float g_DDBAxisRemap[6];

struct DDB_ButtonInfo
{
    int m_nButtonCode;
    int m_pad[8];
};

extern DDB_ButtonInfo g_DDBButtonTable[0x8b];
extern DDB_ButtonInfo g_DDBAxisTable[6];
extern char g_szDDBLoadscreen[0x80];
extern const char g_szDDBEmpty[];

struct DDB_NetVarDesc
{
    u64 m_pad00;        // +0x00
    int m_nTableIdx;    // +0x08
    int m_nType;        // +0x0c
    int m_nOffset;      // +0x10
    u8  m_pad14[0x24];  // sizeof = 0x38
};

struct DDB_NetVarData
{
    u8  m_pad00[0x38];
    u16 m_shorts[0x20]; // +0x38
    int m_ints[0x65];   // +0x78 (sizeof = 0x20c)
};

extern DDB_NetVarDesc g_DDBNetVarDescs[];
extern DDB_NetVarData g_DDBNetVarData[];



static __forceinline bool DDB_StartsWithCI(const char* s, const char* prefix)
{
    for (size_t i = 0; prefix[i]; ++i)
    {
        u8 a = (u8)s[i];
        u8 b = (u8)prefix[i];
        if (a != b)
        {
            u8 d = a ^ b;
            if (d != 0x20 || (a | d) > 'z')
                return false;
        }
    }
    return true;
}


static __forceinline bool DDB_IsConnectedToServer(void)
{
    typedef bool (__fastcall* BoolFn)(DDB_VObj*);
    if ((*(BoolFn*)((u8*)g_pDDBEngine->vtbl + 0x628))(g_pDDBEngine))
        return true;
    int slot = (DDB_GetCurThreadSlot() != g_nDDBMainThread) ? 1 : 0;
    s64 idx = ((int*)g_DDBTLSTable)[slot];
    if (idx != 0)
    {
        void* pVM = g_DDBTLSTable[slot][idx];
        if (pVM)
            return pVM != g_pDDBVM_Sentinel;
    }
    return ((slot == 0) ? g_pDDBVM_A : g_pDDBVM_B) != g_pDDBVM_Sentinel;
}






// @decomp va=0x140889920 symbol=NetVar_GetInt_889920 status=cleaned name=sub_140889920 subsys=client_entities
extern "C" DECOMP_NOINLINE bool NetVar_GetInt_889920(DDB_VObj* obj, const char* name, int varIdx, int* pOut)
{
    s64 idx = varIdx;
    switch (g_DDBNetVarDescs[idx].m_nType)
    {
    case 1:
    {
        typedef u16 (__fastcall* GetShortFn)(DDB_VObj*, int);
        int val = (*(GetShortFn*)((u8*)obj->vtbl + 0x750))(obj, g_DDBNetVarDescs[idx].m_nOffset);
        *pOut = val;
        if ((u32)val >= 0x200)
            *pOut = val - 0x400;
        return true;
    }
    case 2:
    {
        typedef u16 (__fastcall* GetShortFn)(DDB_VObj*, int);
        *pOut = (*(GetShortFn*)((u8*)obj->vtbl + 0x750))(obj, g_DDBNetVarDescs[idx].m_nOffset);
        return true;
    }
    case 3:
    {
        typedef int (__fastcall* GetIntFn)(DDB_VObj*, int);
        *pOut = (*(GetIntFn*)((u8*)obj->vtbl + 0x758))(obj, g_DDBNetVarDescs[idx].m_nOffset);
        return true;
    }
    default:
        DevWarning_8ddb70("Network var \"%s\" is not an int", name);
        return false;
    }
}

// @decomp va=0x140889af0 symbol=NetVar_GetLocalInt_889AF0 status=cleaned name=sub_140889af0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool NetVar_GetLocalInt_889AF0(const char* name, int varIdx, int* pOut)
{
    s64 idx = varIdx;
    DDB_NetVarData* pData = &g_DDBNetVarData[g_DDBNetVarDescs[idx].m_nTableIdx];
    switch (g_DDBNetVarDescs[idx].m_nType)
    {
    case 1:
    {
        int val = pData->m_shorts[g_DDBNetVarDescs[idx].m_nOffset];
        *pOut = val;
        if ((u32)val >= 0x200)
            *pOut = val - 0x400;
        return true;
    }
    case 2:
        *pOut = pData->m_shorts[g_DDBNetVarDescs[idx].m_nOffset];
        return true;
    case 3:
        *pOut = pData->m_ints[g_DDBNetVarDescs[idx].m_nOffset];
        return true;
    default:
        DevWarning_8ddb70("Network var \"%s\" is not an int", name);
        return false;
    }
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client persistence enum & player stats query helpers
// ---------------------------------------------------------------------------

struct P_ConVarInt
{
    u8 pad_00[0x6c];
    int m_nValue; // +0x6c
};

struct P_GlobalVars
{
    u8 pad_00[0x3c];
    int m_nMaxClients; // +0x3c
};

struct P_ServerInfo
{
    u8 pad_00[0x34];
    int m_nCount; // +0x34
};

extern P_ConVarInt* g_pPDisallowSP;
extern P_GlobalVars* g_pPGlobalVars;
extern void* g_pPEngineClient;
extern u32 g_POffset_PlayerFloat;
extern u8* g_pPEntityTable;

extern "C" P_ServerInfo* P_GetServerInfo(void);
extern "C" void P_Error(const char* fmt, ...);

static __forceinline bool P_IsDisallowedOnSP()
{
    return (g_pPDisallowSP->m_nValue != 0 && g_pPGlobalVars->m_nMaxClients == 3 && P_GetServerInfo()->m_nCount > 0);
}

static __forceinline bool P_IsPersistenceLoaded()
{
    typedef bool (__fastcall* FnA88)(void*);
    return (*(FnA88*)(*(u8**)g_pPEngineClient + 0xa88))(g_pPEngineClient);
}

// @decomp va=0x1408d4260 symbol=Persist_GetEnumSize status=cleaned name=Persist_GetEnumSize subsys=client_entities
extern "C" DECOMP_NOINLINE int Persist_GetEnumSize(const char* pEnumName)
{
    if (P_IsDisallowedOnSP())
    {
        DevWarning_8ddb70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!P_IsPersistenceLoaded())
    {
        DevWarning_8ddb70("Persistence datadef is not loaded.\n");
        return -1;
    }
    int outVal;
    typedef bool (__fastcall* FnA90)(void*, const char*, int*);
    if (!(*(FnA90*)(*(u8**)g_pPEngineClient + 0xa90))(g_pPEngineClient, pEnumName, &outVal))
    {
        DevWarning_8ddb70("Unknown persistent enum \"%s\".\n", pEnumName);
        return -1;
    }
    return outVal;
}

// @decomp va=0x1408d4310 symbol=Persist_GetEnumIndex status=cleaned name=Persist_GetEnumIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int Persist_GetEnumIndex(const char* pEnumName, const char* pItemName)
{
    if (P_IsDisallowedOnSP())
    {
        DevWarning_8ddb70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!P_IsPersistenceLoaded())
    {
        DevWarning_8ddb70("Persistence datadef is not loaded.\n");
        return -1;
    }
    int outVal;
    typedef bool (__fastcall* FnA98)(void*, const char*, const char*, int*);
    if (!(*(FnA98*)(*(u8**)g_pPEngineClient + 0xa98))(g_pPEngineClient, pEnumName, pItemName, &outVal))
    {
        DevWarning_8ddb70("Invalid enum or item name.\n");
        return -1;
    }
    return outVal;
}

// @decomp va=0x1408d43e0 symbol=Persist_GetEnumName status=cleaned name=Persist_GetEnumName subsys=client_entities
extern "C" DECOMP_NOINLINE const char* Persist_GetEnumName(const char* pEnumName, int index)
{
    if (P_IsDisallowedOnSP())
    {
        DevWarning_8ddb70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return nullptr;
    }
    if (!P_IsPersistenceLoaded())
    {
        DevWarning_8ddb70("Persistence datadef is not loaded.\n");
        return "";
    }
    const char* outStr;
    typedef bool (__fastcall* FnAA0)(void*, const char*, int, const char**);
    if (!(*(FnAA0*)(*(u8**)g_pPEngineClient + 0xaa0))(g_pPEngineClient, pEnumName, index, &outStr))
    {
        DevWarning_8ddb70("Invalid enum or item index.\n");
        return "";
    }
    return outStr;
}

// @decomp va=0x1408d44b0 symbol=Persist_IsValidEnumName status=cleaned name=Persist_IsValidEnumName subsys=client_entities
extern "C" DECOMP_NOINLINE bool Persist_IsValidEnumName(const char* pEnumName, const char* pItemName)
{
    if (P_IsDisallowedOnSP())
    {
        DevWarning_8ddb70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return false;
    }
    if (!P_IsPersistenceLoaded())
    {
        DevWarning_8ddb70("Persistence datadef is not loaded.\n");
        return true;
    }
    bool outVal;
    typedef bool (__fastcall* FnAB0)(void*, const char*, const char*, bool*);
    if (!(*(FnAB0*)(*(u8**)g_pPEngineClient + 0xab0))(g_pPEngineClient, pEnumName, pItemName, &outVal))
    {
        DevWarning_8ddb70("Unknown persistent enum \"%s\".\n", pEnumName);
        return true;
    }
    return outVal;
}

// @decomp va=0x1408d4580 symbol=Persist_GetItemPathCount status=cleaned name=Persist_GetItemPathCount subsys=client_entities
extern "C" DECOMP_NOINLINE int Persist_GetItemPathCount(const char* pPath)
{
    if (P_IsDisallowedOnSP())
    {
        DevWarning_8ddb70("ScriptDisallowedToUsePersistenceOnSP is set ( call not allowed ).\n");
        return 0;
    }
    if (!P_IsPersistenceLoaded())
    {
        DevWarning_8ddb70("Persistence datadef is not loaded.\n");
        return -1;
    }
    int outVal;
    typedef bool (__fastcall* FnAA8)(void*, const char*, int*);
    if (!(*(FnAA8*)(*(u8**)g_pPEngineClient + 0xaa8))(g_pPEngineClient, pPath, &outVal))
    {
        DevWarning_8ddb70("Invalid item path: \"%s\".\n", pPath);
        return -1;
    }
    return outVal;
}

static __forceinline bool P_ReadPersistInt(int playerIdx, const char* pName, const char* pMissingErr, const char* pTypeErr, int* pOut)
{
    typedef bool (__fastcall* HasDataFn)(void*, int);
    typedef bool (__fastcall* FindVarFn)(void*, int, const char*, void**);
    typedef int (__fastcall* GetTypeFn)(void*, int, void*);
    typedef int (__fastcall* GetIntFn)(void*, int, void*);

    if (!(*(HasDataFn*)(*(u8**)g_pPEngineClient + 0xac8))(g_pPEngineClient, playerIdx))
        return false;

    void* pHandle;
    if (!(*(FindVarFn*)(*(u8**)g_pPEngineClient + 0xad0))(g_pPEngineClient, playerIdx, pName, &pHandle))
    {
        P_Error(pMissingErr);
        return false;
    }

    if ((*(GetTypeFn*)(*(u8**)g_pPEngineClient + 0xad8))(g_pPEngineClient, playerIdx, pHandle) != 1)
    {
        P_Error(pTypeErr);
        return false;
    }

    int val = (*(GetIntFn*)(*(u8**)g_pPEngineClient + 0xae8))(g_pPEngineClient, playerIdx, pHandle);
    *pOut = (val < 0) ? 0 : val;
    return true;
}

// @decomp va=0x1408ce3c0 symbol=Persist_GetPlayerXP status=cleaned name=Persist_GetPlayerXP subsys=client_entities
extern "C" DECOMP_NOINLINE bool Persist_GetPlayerXP(int playerIdx, int* pOutXP)
{
    typedef bool (__fastcall* HasDataFn)(void*, int);
    typedef bool (__fastcall* FindVarFn)(void*, int, const char*, void**);
    typedef int (__fastcall* GetTypeFn)(void*, int, void*);
    typedef int (__fastcall* GetIntFn)(void*, int, void*);

    void* pEng = g_pPEngineClient;
    *pOutXP = 0;
    if (!(*(HasDataFn*)(*(u8**)pEng + 0xac8))(pEng, playerIdx))
        return false;

    void* pHandle;
    if (!(*(FindVarFn*)(*(u8**)g_pPEngineClient + 0xad0))(g_pPEngineClient, playerIdx, "xp", &pHandle))
    {
        P_Error("Couldn't find persistent var \"xp\"\n");
        return false;
    }

    if ((*(GetTypeFn*)(*(u8**)g_pPEngineClient + 0xad8))(g_pPEngineClient, playerIdx, pHandle) != 1)
    {
        P_Error("Persistent var \"xp\" is not an int\n");
        return false;
    }

    int val = (*(GetIntFn*)(*(u8**)g_pPEngineClient + 0xae8))(g_pPEngineClient, playerIdx, pHandle);
    if (val < 0)
        val = 0;
    *pOutXP = val;
    return true;
}

static __forceinline int P_ReadLocalPersistInt(int playerIdx, const char* pName, const char* pMissingErr, const char* pTypeErr)
{
    typedef bool (__fastcall* HasDataFn)(void*, int);
    typedef bool (__fastcall* FindVarFn)(void*, int, const char*, void**);
    typedef int (__fastcall* GetTypeFn)(void*, int, void*);
    typedef int (__fastcall* GetIntFn)(void*, int, void*);

    if (!(*(HasDataFn*)(*(u8**)g_pPEngineClient + 0xac8))(g_pPEngineClient, playerIdx))
        return 0;

    void* pHandle;
    if (!(*(FindVarFn*)(*(u8**)g_pPEngineClient + 0xad0))(g_pPEngineClient, playerIdx, pName, &pHandle))
    {
        P_Error(pMissingErr);
        return 0;
    }

    if ((*(GetTypeFn*)(*(u8**)g_pPEngineClient + 0xad8))(g_pPEngineClient, playerIdx, pHandle) != 1)
    {
        P_Error(pTypeErr);
        return 0;
    }

    int val = (*(GetIntFn*)(*(u8**)g_pPEngineClient + 0xae8))(g_pPEngineClient, playerIdx, pHandle);
    return (val < 0) ? 0 : val;
}



// @decomp va=0x1408d4cf0 symbol=Client_EntityHasPositiveFloatField status=cleaned name=Client_EntityHasPositiveFloatField subsys=client_entities
extern "C" DECOMP_NOINLINE bool Client_EntityHasPositiveFloatField(u8* pEnt)
{
    typedef bool (__fastcall* BoolFn)(void*);
    typedef u8* (__fastcall* PtrFn)(void*);

    if ((*(BoolFn*)(*(u8**)pEnt + 0x4b8))(pEnt))
    {
        u8* pOwner = (*(PtrFn*)(*(u8**)pEnt + 0x550))(pEnt);
        u8* pData = *(u8**)(pOwner + 0x2240);
        return *(float*)(pData + g_POffset_PlayerFloat) > 0.0f;
    }
    if ((*(BoolFn*)(*(u8**)pEnt + 0x598))(pEnt))
    {
        u8* pSub = (*(BoolFn*)(*(u8**)pEnt + 0x598))(pEnt) ? pEnt : nullptr;
        int idx = *(int*)(pSub + 0x1a34);
        return *(float*)(g_pPEntityTable + (s64)idx * 0x1ac8 + 0x182c) > 0.0f;
    }
    return false;
}
