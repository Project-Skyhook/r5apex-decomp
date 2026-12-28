#include "tier0/platform.h"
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



