#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client vgui & entity scalar deleting destructors
// ---------------------------------------------------------------------------

struct F2_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern F2_IMemAlloc* g_pF2MemAlloc;
extern "C" F2_IMemAlloc* F2_CreateGlobalMemAlloc(void);

static __forceinline void F2_FreeDirect(void* pMem)
{
    F2_IMemAlloc* a = g_pF2MemAlloc;
    if (!a)
    {
        a = F2_CreateGlobalMemAlloc();
        g_pF2MemAlloc = a;
    }
    a->Free(pMem);
}

static __forceinline void F2_PurgeMemory(void** ppMem, s64* pAllocCnt, s64 growSize)
{
    if (growSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            F2_IMemAlloc* a = g_pF2MemAlloc;
            if (!a)
            {
                a = F2_CreateGlobalMemAlloc();
                p = *ppMem;
                g_pF2MemAlloc = a;
            }
            a->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}

extern void* g_pF2Vtbl_HL2Root;
extern void* g_pF2Vtbl_CvarChk;
extern void* g_pF2Vtbl_ChkBase;
extern void* g_pF2Vtbl_UIGameData;
extern void* g_pF2Vtbl_PS0, *g_pF2Vtbl_PS10, *g_pF2Vtbl_PS18, *g_pF2Vtbl_PS20, *g_pF2Vtbl_PS28;

struct F2_EntInfo
{
    void* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8 pad_10[0x10];
};

struct F2_VecInt
{
    int* m_pMemory;         // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10
    int m_Size;             // +0x18
};

extern F2_EntInfo g_F2EntList[];
extern F2_VecInt g_F2PropList;

extern "C" void F2_DeleteSized(void* p, size_t sz);
extern "C" void F2_DestroyHL2RootBase(void* p);
extern "C" void F2_DestroyCvarChkBase(void* p);
extern "C" void F2_DestroyGridListBase(void* p);
extern "C" void F2_DestroyUIGameDataSub(void* p);
extern "C" void F2_DestroyPropBase(void* p);

struct F2_VecRaw
{
    void* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    int m_Size;
    ~F2_VecRaw()
    {
        m_Size = 0;
        F2_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
        F2_PurgeMemory(&m_pMem, &m_nAlloc, m_nGrow);
    }
};


// @decomp va=0x140923680 symbol=CCvarToggleCheckButton_vfunc37 status=cleaned name=CCvarToggleCheckButton::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CCvarToggleCheckButton_vfunc37(u8* self, u32 flags)
{
    *(void**)self = &g_pF2Vtbl_CvarChk;
    void* pBuf = *(void**)(self + 0x498);
    if (pBuf)
    {
        F2_IMemAlloc* a = g_pF2MemAlloc;
        if (!a)
        {
            a = F2_CreateGlobalMemAlloc();
            pBuf = *(void**)(self + 0x498);
            g_pF2MemAlloc = a;
        }
        a->Free(pBuf);
    }
    *(void**)self = &g_pF2Vtbl_ChkBase;
    u8* pChild = *(u8**)(self + 0x478);
    if (pChild)
    {
        typedef void (__fastcall* DtorFn)(void*, int);
        (*(DtorFn*)(*(u8**)pChild + 0x30))(pChild, 1);
    }
    F2_DestroyCvarChkBase(self);
    if (flags & 1)
        F2_DeleteSized(self, 0x4a8);
    return self;
}



static __forceinline void* F2_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    F2_EntInfo* pInfo = &g_F2EntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}

