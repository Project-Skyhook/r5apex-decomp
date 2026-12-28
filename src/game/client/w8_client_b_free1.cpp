#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client scalar deleting destructors & CUtlVector purge helpers
// ---------------------------------------------------------------------------

struct FF_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern FF_IMemAlloc* g_pFFMemAlloc;
extern "C" FF_IMemAlloc* FF_CreateGlobalMemAlloc(void);

static __forceinline void FF_FreeDirect(void* pMem)
{
    if (!g_pFFMemAlloc)
        g_pFFMemAlloc = FF_CreateGlobalMemAlloc();
    g_pFFMemAlloc->Free(pMem);
}

static __forceinline void FF_PurgeMemory(void** ppMem, s64* pAllocCnt, s64 growSize)
{
    if (growSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            FF_IMemAlloc* a = g_pFFMemAlloc;
            if (!a)
            {
                a = FF_CreateGlobalMemAlloc();
                p = *ppMem;
                g_pFFMemAlloc = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}

struct FF_VecPtr
{
    void** m_pMemory;       // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    int m_Size;             // +0x18
    int m_pad1c;
};

struct FF_EntInfo
{
    void* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8 pad_10[0x10];
};

extern FF_VecPtr g_FFList786;
extern void* g_pFFVtbl_GRP0, *g_pFFVtbl_GRP10, *g_pFFVtbl_GRP18, *g_pFFVtbl_GRP20, *g_pFFVtbl_GRP28;
extern void* g_pFFGameRulesProxy;
extern void* g_pFFVtbl_GR0, *g_pFFVtbl_Base;
extern void* g_pFFVtbl_PS0, *g_pFFVtbl_PS10, *g_pFFVtbl_PS18, *g_pFFVtbl_PS20, *g_pFFVtbl_PS28;
extern FF_VecPtr g_FFPropList;
extern FF_EntInfo g_FFEntList[];
extern void* g_pFFVtbl_SND0, *g_pFFVtbl_SND10, *g_pFFVtbl_SND18, *g_pFFVtbl_SND20, *g_pFFVtbl_SND28;
extern void* g_pFFNetDataGlobal;
extern u8 g_FFMapFE[];

extern "C" void FF_Release786(void* p);
extern "C" void FF_FreeSized(void* p, size_t sz);
extern "C" void FF_DestroyBaseEntity(void* p);
extern "C" void FF_DestroyGameRulesBase(void* p);
extern "C" void FF_Destroy880Sub(void* p);
extern "C" void FF_DestroyPropBase(void* p);
extern "C" void FF_DestroySNDBase(void* p);
extern "C" void FF_DestroyMapFE(void);
extern "C" void FF_Destroy90ASub(void* p);

// @decomp va=0x140786e60 symbol=FF_PurgeList786 status=cleaned name=FF_PurgeList786 subsys=client_entities
extern "C" DECOMP_NOINLINE void FF_PurgeList786(void)
{
    for (int i = 0; i < g_FFList786.m_Size; ++i)
        FF_Release786(g_FFList786.m_pMemory[i]);
    g_FFList786.m_Size = 0;
    FF_PurgeMemory((void**)&g_FFList786.m_pMemory, &g_FFList786.m_nAllocationCount, g_FFList786.m_nGrowSize);
}

// @decomp va=0x14082aee0 symbol=C_GameRulesProxy_vfunc1 status=cleaned name=C_GameRulesProxy::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameRulesProxy_vfunc1(u8* self, u32 flags)
{
    *(void**)(self + 0x00) = &g_pFFVtbl_GRP0;
    *(void**)(self + 0x10) = &g_pFFVtbl_GRP10;
    *(void**)(self + 0x18) = &g_pFFVtbl_GRP18;
    *(void**)(self + 0x20) = &g_pFFVtbl_GRP20;
    *(void**)(self + 0x28) = &g_pFFVtbl_GRP28;
    if (g_pFFGameRulesProxy == self)
        g_pFFGameRulesProxy = nullptr;
    FF_DestroyBaseEntity(self);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            FF_FreeDirect(self);
        else
            FF_FreeSized(self, 0xa00);
    }
    return self;
}

// @decomp va=0x14082b200 symbol=C_GameRules_vfunc10 status=cleaned name=C_GameRules::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameRules_vfunc10(u8* self, u32 flags)
{
    *(void**)self = &g_pFFVtbl_GR0;
    FF_DestroyGameRulesBase(self);
    *(void**)self = &g_pFFVtbl_Base;
    FF_DestroyGameRulesBase(self);
    if (flags & 1)
    {
        if ((flags & 4) == 0)
            FF_FreeDirect(self);
        else
            FF_FreeSized(self, 0x98);
    }
    return self;
}

struct FF_VecRaw
{
    void* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    ~FF_VecRaw()
    {
        FF_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
        FF_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
    }
};

struct FF_Obj880
{
    void* vtbl;
    u8 pad[0x28];
    FF_VecRaw vec;
    ~FF_Obj880()
    {
        FF_Destroy880Sub(&vec);
        vec.~FF_VecRaw();
        vtbl = &g_pFFVtbl_Base;
        FF_DestroyGameRulesBase(this);
    }
};



// @decomp va=0x1408feba0 symbol=FF_DestroyMapFE status=cleaned name=FF_DestroyMapFE subsys=client_entities
extern "C" DECOMP_NOINLINE void FF_DestroyMapFE(void)
{
    FF_DestroyMapFE();
    *(u16*)(g_FFMapFE + 0x1c) = 0xFFFF;
    FF_PurgeMemory((void**)g_FFMapFE, (s64*)(g_FFMapFE + 0x08), *(s64*)(g_FFMapFE + 0x10));
    *(u16*)(g_FFMapFE + 0x1e) = 0xFFFF;
}

