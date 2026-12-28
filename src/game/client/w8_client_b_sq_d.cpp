#include "tier0/platform.h"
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

extern "C" void SQD_RaiseError(void* errObj, SQD_VM* v);
extern "C" void SQD_PushBool(SQD_VM* v, u32 val);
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
    SQD_RaiseError(ss->_errObj, v);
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
    SQD_PushBool(v, res != nullptr);
    return SQD_Finish(v, 1);
}




// @decomp va=0x1408f7ff0 symbol=SQN_8F7FF0 status=cleaned name=sub_1408f7ff0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQN_8F7FF0(SQD_VM* v)
{
    SQD_VObj* pCmd = !g_bSQDCmdLineReady ? nullptr : &g_SQDCmdLine;
    typedef int (__fastcall* CheckParmFn)(SQD_VObj*, const char*);
    bool bHas = (*(CheckParmFn*)((u8*)pCmd->vtbl + 0x58))(pCmd, "-buildcubemaps") != 0;
    SQD_PushBool(v, bHas);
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
    SQD_PushBool(v, dot > 0.0f);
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


