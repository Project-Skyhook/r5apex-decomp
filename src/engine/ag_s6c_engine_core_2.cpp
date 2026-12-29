// Source Engine: Engine core command line checks, precache clear, studio bone
// lookup, processor affinity query, proxy factory, AVI connect, and handle batch.
#include "tier0/platform.h"

extern "C" {
    __declspec(dllimport) void AcquireSRWLockExclusive(void* lock);                       // 0x1412969c0
    __declspec(dllimport) void ReleaseSRWLockExclusive(void* lock);                       // 0x1412969b0
    __declspec(dllimport) void* GetCurrentProcess();                                      // 0x1412968e0
    __declspec(dllimport) s32 GetProcessAffinityMask(void* h, u64* procMask, u64* sysMask); // 0x1412964c8
}

struct ArrayFunctor
{
    void (*fn)(void* ctx, void* elem); // +0x00
    void* ctx;                         // +0x08
    u64 stride;                        // +0x10
};

// @decomp va=0x14045ba40 symbol=ArrayFunctor_ForEach status=cleaned name=sub_14045ba40 subsys=engine_core
extern "C" DECOMP_NOINLINE void ArrayFunctor_ForEach(const ArrayFunctor* f, u8* base, u64 count)
{
    for (u64 i = 0; i < count; ++i)
        f->fn(f->ctx, base + i * f->stride);
}

struct PrecacheNode
{
    void** vtbl;
    u64 pad08;
    PrecacheNode* next; // +0x10
};

struct PrecacheSystemObj
{
    u64 pad00;
    PrecacheNode* buckets[4]; // +0x08
};

// @decomp va=0x1402a18c0 symbol=CPrecacheSystem_UncacheAll status=cleaned name=CPrecacheSystem::PrecacheSystem_UncacheAll subsys=engine_core
extern "C" DECOMP_NOINLINE void CPrecacheSystem_UncacheAll(PrecacheSystemObj* self, void* arg)
{
    for (s32 i = 0; i < 4; ++i)
    {
        for (PrecacheNode* n = self->buckets[i]; n; n = n->next)
            ((void (*)(PrecacheNode*, void*, s32))n->vtbl[0])(n, arg, 0);
    }
}

struct ConVarInt_231a60
{
    void** vtbl;
    u8 pad08[0x64];
    s32 val; // +0x6c
};

extern u8 g_Flag_231a60;                 // 0x14180a1f0
extern float g_SrcFloat_231a60;          // 0x14180a140
extern float g_DstFloat_231a60;          // 0x141809db0
extern u8 g_ResetByte_231a60;            // 0x141822d48
extern u8 g_CheckByte_231a60;            // 0x14b37d970
extern ConVarInt_231a60 g_ConVar_231a60; // 0x141741310
extern float g_AltFloat_231a60;          // 0x141822d58
extern float g_OutFloat_231a60;          // 0x141809dd0

// @decomp va=0x140231a60 symbol=Engine_UpdateBlendFloat status=cleaned name=sub_140231a60 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_UpdateBlendFloat()
{
    g_DstFloat_231a60 = g_SrcFloat_231a60;
    g_ResetByte_231a60 = 0;
    if (!g_Flag_231a60 && g_CheckByte_231a60 && !((bool (*)(void*))g_ConVar_231a60.vtbl[0x128 / 8])(&g_ConVar_231a60))
        g_OutFloat_231a60 = g_AltFloat_231a60;
    else
        g_OutFloat_231a60 = 0.0f;
}

extern u8 g_ListFlag_25e1e0;   // 0x14173eae0
extern s32 g_ListCount_25e1e0; // 0x14173eb00
extern void* g_ListMgr_25e1e0; // 0x14173ead0

// @decomp va=0x14025e1e0 symbol=MgrList_SetFlag status=cleaned name=sub_14025e1e0 subsys=engine_core
extern "C" DECOMP_NOINLINE u8 MgrList_SetFlag(void* self, u8 val)
{
    (void)self;
    u8 prev = g_ListFlag_25e1e0;
    g_ListFlag_25e1e0 = val;
    for (s32 i = 0; i < g_ListCount_25e1e0; ++i)
    {
        void* item = ((void* (*)(void*, s32))(*(void***)&g_ListMgr_25e1e0)[0x20 / 8])(&g_ListMgr_25e1e0, i);
        ((void (*)(void*, u8))(*(void***)item)[0xb8 / 8])(item, val);
    }
    return prev;
}

struct IdLookupObj
{
    u8 pad00[0x178];
    void** items; // +0x178
    u8 pad180[0x10];
    s32 count;    // +0x190
};

// @decomp va=0x1402633b0 symbol=IdLookup_FindById status=cleaned name=sub_1402633b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* IdLookup_FindById(IdLookupObj* self, s32 targetId)
{
    s32 n = self->count;
    for (s32 i = 0; i < n; ++i)
    {
        void* item = self->items[i];
        if (((s32 (*)(void*))(*(void***)item)[0x40 / 8])(item) == targetId)
            return self->items[i];
    }
    return nullptr;
}

struct FallbackLookupMgr
{
    void** vtbl;
};

extern void* (*g_PrimaryLookup_295850)(void*, void*);   // 0x14b383530
extern void* (*g_SecondaryLookup_295850)(void*, void*); // 0x14b37bd10
extern FallbackLookupMgr g_FallbackMgr_295850;          // 0x141741310

// @decomp va=0x140295850 symbol=SymbolLookup_Chain status=cleaned name=sub_140295850 subsys=engine_core
extern "C" DECOMP_NOINLINE void* SymbolLookup_Chain(void* a, void* b)
{
    void* res = g_PrimaryLookup_295850(a, b);
    if (res)
        return res;
    if (g_SecondaryLookup_295850)
    {
        res = g_SecondaryLookup_295850(a, b);
        if (res)
            return res;
    }
    void* (*fn)(void*, void*) = ((void* (*(*)(void*))(void*, void*))g_FallbackMgr_295850.vtbl[0x98 / 8])(&g_FallbackMgr_295850);
    if (fn)
    {
        void* (*fn2)(void*, void*) = ((void* (*(*)(void*))(void*, void*))g_FallbackMgr_295850.vtbl[0x98 / 8])(&g_FallbackMgr_295850);
        res = fn2(a, b);
        if (res)
            return res;
    }
    return nullptr;
}

struct GlpiEntry
{
    u64 processorMask; // +0x00
    s32 relationship;  // +0x08
    u8 pad0c[0x14];
};
static_assert(sizeof(GlpiEntry) == 0x20, "GlpiEntry");

struct GlpiImplObj
{
    void** vtbl;
    GlpiEntry* entries; // +0x08
    u32 count;          // +0x10
};

// @decomp va=0x140463f20 symbol=GlpiImpl_vfunc4 status=cleaned name=GlpiImpl::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE u64 GlpiImpl_vfunc4(GlpiImplObj* self, s32 targetIdx)
{
    u64 procMask, sysMask;
    GetProcessAffinityMask(GetCurrentProcess(), &procMask, &sysMask);
    u32 n = self->count;
    for (u32 i = 0; i < n; ++i)
    {
        if (self->entries[i].relationship == 0)
        {
            if (targetIdx-- == 0)
                return self->entries[i].processorMask & procMask;
        }
    }
    return 0;
}

struct CmdLineObj
{
    u8 pad00[0x28];
    s32 argc;            // +0x28
    u32 pad2c;
    const char* argv[1]; // +0x30
};
extern u8 g_CmdLineLock; // 0x1481e4400

// @decomp va=0x14045dde0 symbol=CCommandLine_CheckParm status=cleaned name=CCommandLine::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CCommandLine_CheckParm(CmdLineObj* self, const char* psz, const char** ppszValue)
{
    AcquireSRWLockExclusive(&g_CmdLineLock);
    const char* res = nullptr;
    if (ppszValue)
        *ppszValue = nullptr;
    s32 i = ((s32 (*)(CmdLineObj*, const char*))(*(void***)self)[0x58 / 8])(self, psz);
    if (i != 0)
    {
        if (ppszValue)
        {
            if (i + 1 >= self->argc)
                *ppszValue = nullptr;
            else
                *ppszValue = self->argv[i + 1];
        }
        res = self->argv[i];
    }
    ReleaseSRWLockExclusive(&g_CmdLineLock);
    return res;
}

struct StudioSubA
{
    u16 mdlIdx;
    u8 pad02[0xee];
};
static_assert(sizeof(StudioSubA) == 0xf0, "StudioSubA");

struct StudioSubPair { s32 mdlSlot; s32 boneIdx; };

struct StudioExtra
{
    u8 pad00[0x68];
    StudioSubA* arr;      // +0x68
    u8 pad70[0x38];
    StudioSubPair* pairs; // +0xa8
};

struct StudioLookupObj
{
    u64 pad00;
    u8* baseHdr;        // +0x08
    StudioExtra* extra; // +0x10
};

extern void* g_StudioModelMgr; // 0x14f40b328

// @decomp va=0x1401cb1a0 symbol=Studio_GetBoneDesc status=cleaned name=sub_1401cb1a0 subsys=engine_core
extern "C" DECOMP_NOINLINE u8* Studio_GetBoneDesc(StudioLookupObj* self, s32 idx)
{
    StudioExtra* ex = self->extra;
    if (!ex)
        return self->baseHdr + *(s32*)(self->baseHdr + 0x128) + (s64)idx * 20;
    u16 mdlIdx = ex->arr[ex->pairs[idx].mdlSlot].mdlIdx;
    void* mgr = g_StudioModelMgr;
    u8* hdr = ((u8* (*)(void*, u32, s32))(*(void***)mgr)[0x68 / 8])(mgr, mdlIdx, 0);
    s32 bone = self->extra->pairs[idx].boneIdx;
    return hdr + *(s32*)(hdr + 0x128) + (s64)bone * 20;
}

extern void* g_ProxyFactoryCtx; // 0x14b37c3c0
extern u8 g_ProxyFactoryFlag;   // 0x162c61208

// @decomp va=0x14024a070 symbol=CMaterialProxyFactory_vfunc0 status=cleaned name=CMaterialProxyFactory::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CMaterialProxyFactory_vfunc0(void* self)
{
    (void)self;
    void* ctx = g_ProxyFactoryCtx;
    void* res = ((void* (*)(void*))(*(void***)ctx)[0x278 / 8])(ctx);
    if (!res && !g_ProxyFactoryFlag)
        return nullptr;
    return res;
}

extern u8 g_ClientBitsLock; // 0x160697b30
extern u32 g_ClientBits[];  // 0x14182e610

// @decomp va=0x140202700 symbol=CEngineClient_vfunc30 status=cleaned name=CEngineClient::vfunc_30 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_vfunc30(void* self, s32 idx)
{
    (void)self;
    AcquireSRWLockExclusive(&g_ClientBitsLock);
    bool res = (g_ClientBits[(s64)idx >> 5] & (1u << (idx & 31))) != 0;
    ReleaseSRWLockExclusive(&g_ClientBitsLock);
    return res;
}

extern void* g_AviCtxA;     // 0x14d40b300
extern u8 g_AviDefault;     // 0x141f0ec60
extern s32 g_AviRefCount;   // 0x14d40b2d4
extern void* g_AviSysCheck; // 0x14d40b390
extern void* g_AviRegMgr;   // 0x14d40b378
extern u64 g_AviRegKey;     // 0x14c1df2f0

// @decomp va=0x1402abc60 symbol=CAvi_Connect status=cleaned name=CAvi::Connect subsys=engine_core
extern "C" DECOMP_NOINLINE bool CAvi_Connect(void* self)
{
    (void)self;
    if (!g_AviCtxA)
        g_AviCtxA = &g_AviDefault;
    ++g_AviRefCount;
    if (g_AviSysCheck && g_AviRegMgr)
    {
        g_AviRegKey = 4;
        ((void (*)(void*, void*))(*(void***)g_AviRegMgr)[0xa8 / 8])(g_AviRegMgr, &g_AviRegKey);
        return true;
    }
    return false;
}

extern void* g_ModelCache_2207c0; // 0x14173b210
extern u8 g_DefModelTag_2207c0;   // 0x141324208

struct ModelBind2207c0
{
    u8 flags;     // +0x00
    u8 pad01[0x13];
    u32 val14;    // +0x14
    void* target; // +0x18
    u8 pad20;
    u8 flag21;    // +0x21
    u16 word22;   // +0x22
    u32 val24;    // +0x24
    void* tag28;  // +0x28
};

struct ModelDesc2207c0
{
    u8 pad00[0x110];
    s32 type; // +0x110
};

struct StudioHdr2207c0
{
    u8 pad00[0x154];
    u32 val154; // +0x154
    u8 pad158[0x28];
    u8 flag180; // +0x180
};

// @decomp va=0x1402207c0 symbol=ModelBind_Refresh status=cleaned name=sub_1402207c0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ModelBind_Refresh(ModelBind2207c0* self)
{
    ModelDesc2207c0* mod = ((ModelDesc2207c0* (*)(void*))(*(void***)self->target)[0x70 / 8])(self->target);
    if (!mod || mod->type != 3)
        return;
    StudioHdr2207c0* hdr = ((StudioHdr2207c0* (*)(void*, ModelDesc2207c0*))(*(void***)&g_ModelCache_2207c0)[0x30 / 8])(&g_ModelCache_2207c0, mod);
    if (!hdr)
        return;
    self->flags = (self->flags & 4u) | 8u;
    self->val24 = hdr->val154;
    self->tag28 = &g_DefModelTag_2207c0;
    self->word22 = 0;
    self->flag21 = hdr->flag180;
    self->val14 = 0;
}

struct HandleEntry24
{
    u64 pad00;
    u64 pad08;
    void* ptr; // +0x10
};
static_assert(sizeof(HandleEntry24) == 0x18, "HandleEntry24");

extern u8 g_HandleArrLock_1e3c60;         // 0x14172e0c8
extern HandleEntry24* g_HandleArr_1e3c60; // 0x14172e0a0

// @decomp va=0x1401e3c60 symbol=HandleArr_ResolveBatch status=cleaned name=sub_1401e3c60 subsys=engine_core
extern "C" DECOMP_NOINLINE void HandleArr_ResolveBatch(void** out, const u16* indices, s32 count)
{
    AcquireSRWLockExclusive(&g_HandleArrLock_1e3c60);
    for (s32 i = 0; i < count; ++i)
        out[i] = g_HandleArr_1e3c60[indices[i]].ptr;
    ReleaseSRWLockExclusive(&g_HandleArrLock_1e3c60);
}
