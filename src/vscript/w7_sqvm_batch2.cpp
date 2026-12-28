// @decomp-flags /EHsc /fp:precise
// Squirrel VM compiler/cache/scope/param-check helpers

#include "tier0/platform.h"

struct IMemAllocS2Full
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void* Realloc(void* p, u64 sz); // +0x18
    virtual void V04();
    virtual void Free(void* p);             // +0x28
};

extern IMemAllocS2Full* g_pMemAllocS2;
extern IMemAllocS2Full* CreateGlobalMemAllocS2();
extern u64 g_nSQTotalMemS2;
extern u64 g_nSQContextMemS2[];

extern void SQ_ReleaseStateS2(void* st);
extern void SQ_ErrorS2(void* self, const char* msg);
extern void SQVM_RaiseErrorS2(void* v, const char* fmt, ...);

struct SQStrS2
{
    u8 _pad00[0x40];
    char _val[1]; // +0x40
};

struct SQSharedS2
{
    u8 _pad0000[0x4230];
    s32 _compileRefs;   // +0x4230
    u8 _pad4234[0x2C];
    void* _compileBuf;  // +0x4260
    u8 _pad4268[0x1C8];
    s32 _nContext;      // +0x4430
};

struct SQVMS2
{
    u8 _pad00[0x60];
    SQSharedS2* _shared; // +0x60
};

struct SQCompilerStateS2
{
    u8 _pad0000[0x4510];
    SQSharedS2* _shared; // +0x4510
    u64 _f4518;
    void** _states;      // +0x4520
    u32 _nStates;        // +0x4528
};

struct SQScopeEntryS2
{
    u32 _a;
    u32 _b;
    u64 _c;
    s32 _val;
    u32 _pad14;
};

struct SQScopeStateS2
{
    SQScopeEntryS2 _entries[0x100]; // +0x0000
    s32 _count;                     // +0x1800
    s32 _scopeVars[0x20];           // +0x1804
    s32 _scopeFlags[0x20];          // +0x1884
    s32 _nScopes;                   // +0x1904
    u8 _pad1908[0x2508];
    s32 _curFlag;                   // +0x3E10
};

struct SQNativeClosureS2
{
    u8 _pad00[0x88];
    SQStrS2* _name; // +0x88
    struct ParamCheck
    {
        u8 _pad00[0x08];
        u8* _params; // +0x08
    }* _check;       // +0x90
};

extern void* g_pSQCacheBuf;
extern u64 g_nSQCacheCap;
extern s64 g_nSQCacheCount;

// @decomp va=0x1410656a0 symbol=SQVM_FreeCompileBuffer_w7 status=matched name=SQVM_FreeCompileBuffer subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQVM_FreeCompileBuffer_w7(SQVMS2* v)
{
    --v->_shared->_compileRefs;
    SQSharedS2* ss = v->_shared;
    if (ss->_compileRefs == 0)
    {
        s64 ctx = ss->_nContext;
        g_nSQTotalMemS2 -= 0x300000;
        void* buf = ss->_compileBuf;
        g_nSQContextMemS2[ctx] -= 0x300000;
        if (!g_pMemAllocS2)
            g_pMemAllocS2 = CreateGlobalMemAllocS2();
        g_pMemAllocS2->Free(buf);
        ss->_compileBuf = nullptr;
    }
}

// @decomp va=0x1410874c0 symbol=SQComp_PopState_w7 status=matched name=SQComp_PopState subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQComp_PopState_w7(SQCompilerStateS2* self)
{
    void* st = self->_states[self->_nStates - 1];
    SQ_ReleaseStateS2(st);
    SQSharedS2* ss = self->_shared;
    g_nSQTotalMemS2 -= 0x4560;
    g_nSQContextMemS2[ss->_nContext] -= 0x4560;
    if (!g_pMemAllocS2)
        g_pMemAllocS2 = CreateGlobalMemAllocS2();
    g_pMemAllocS2->Free(st);
    --self->_nStates;
}

// @decomp va=0x1410884a0 symbol=SQScope_PushScope_w7 status=matched name=SQScope_PushScope subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQScope_PushScope_w7(SQScopeStateS2* self)
{
    if (self->_nScopes >= 0x20)
        SQ_ErrorS2(self, "Too many nested lexical scopes");
    self->_scopeVars[self->_nScopes] = self->_count;
    self->_scopeFlags[self->_nScopes] = self->_curFlag;
    ++self->_nScopes;
}

// @decomp va=0x141098980 symbol=SQ_FreeCacheBuf_w7 status=matched name=SQ_FreeCacheBuf subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_FreeCacheBuf_w7()
{
    if (g_nSQCacheCount >= 0)
    {
        void* p = g_pSQCacheBuf;
        if (p)
        {
            if (!g_pMemAllocS2)
                g_pMemAllocS2 = CreateGlobalMemAllocS2();
            g_pMemAllocS2->Free(p);
            g_pSQCacheBuf = nullptr;
        }
        g_nSQCacheCap = 0;
    }
}

// @decomp va=0x1410a1160 symbol=SQVM_CallNativeParamCountCheck_w7 status=matched name=SQVM::CallNativeParamCountCheck subsys=squirrel_vm
extern "C" DECOMP_NOINLINE bool SQVM_CallNativeParamCountCheck_w7(void* v, SQNativeClosureS2* nc, s32 nparams)
{
    u8* params = nc->_check->_params;
    s32 expected = params[0];
    if (nparams == expected)
        return true;
    if (nparams < expected)
    {
        if (nparams >= expected - params[1])
            return true;
    }
    else if (params[2] != 0)
    {
        return true;
    }
    if (nparams < expected && (params[1] != 0 || params[2] != 0))
    {
        SQVM_RaiseErrorS2(v, "wrong number of parameters to %s: found %i, expected at least %i",
            nc->_name->_val, nparams, expected - params[1]);
        return false;
    }
    SQVM_RaiseErrorS2(v, "wrong number of parameters to %s: found %i, expected %i",
        nc->_name->_val, nparams, expected);
    return false;
}
