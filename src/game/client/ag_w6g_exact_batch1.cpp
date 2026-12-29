// Client entity exact helpers: RBTree destructor, pointer list purge, renderable forwarder,
// and CHandle list lookup/removal.
#include "tier0/platform.h"

namespace
{
struct IMemAlloc_eb1
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct UtlMem_eb1
{
    void* m_pMemory;
    s64   m_nAllocCount;
    s64   m_nGrowSize;

    void Purge(IMemAlloc_eb1*& gAlloc, IMemAlloc_eb1* (*createFn)())
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                IMemAlloc_eb1* pAlloc = gAlloc;
                void* pMem = m_pMemory;
                if (!pAlloc)
                {
                    pAlloc = createFn();
                    pMem = m_pMemory;
                    gAlloc = pAlloc;
                }
                pAlloc->Free(pMem);
                m_pMemory = nullptr;
            }
            m_nAllocCount = 0;
        }
    }
};

struct EntInfo_eb1
{
    void* m_pEntity;
    s32   m_SerialNumber;
    s32   m_pad0C;
    void* m_pPrev;
    void* m_pNext;
};
static_assert(sizeof(EntInfo_eb1) == 0x20, "EntInfo size");

struct CHandle_eb1
{
    u32 m_Index;
};

extern "C" {
    extern IMemAlloc_eb1* g_pMemAlloc_eb1;
    IMemAlloc_eb1* CreateGlobalMemAlloc_eb1();
    extern void* g_vtbl_5c4e40_eb1;
    extern struct Iface_eb1* g_pSys_61a420_eb1;
    extern EntInfo_eb1 g_EntList_eb1[1];

    void sub_1406b6f60(void* p);
    void sub_1406b7120(void* p);
}

static __forceinline IMemAlloc_eb1* EnsureAlloc_eb1()
{
    IMemAlloc_eb1* p = g_pMemAlloc_eb1;
    if (!p)
    {
        p = CreateGlobalMemAlloc_eb1();
        g_pMemAlloc_eb1 = p;
    }
    return p;
}

static __forceinline void* HandleGet_eb1(CHandle_eb1 h)
{
    if (h.m_Index == 0xFFFFFFFFu)
        return nullptr;
    s32 ser = static_cast<s32>(h.m_Index >> 16);
    if (g_EntList_eb1[static_cast<u16>(h.m_Index)].m_SerialNumber == ser)
        return g_EntList_eb1[static_cast<u16>(h.m_Index)].m_pEntity;
    return nullptr;
}

struct RBTree_5c4e40_eb1
{
    u64 pad00;
    UtlMem_eb1 m_mem;

    ~RBTree_5c4e40_eb1()
    {
        sub_1406b7120(this);
        sub_1406b7120(this);
        m_mem.Purge(g_pMemAlloc_eb1, CreateGlobalMemAlloc_eb1);
    }
};

struct Obj_5c4e40_eb1
{
    void* vtbl;
    RBTree_5c4e40_eb1 m_tree;
};

struct Obj_8394a0_eb1
{
    u8 pad00[0x40];
    s64 m_q40;
    u64 pad48;
    void** m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nCount;
};

struct Iface_eb1
{
    void** vtbl;
};

struct Ent_61a420_eb1
{
    u8 pad00[0x10];
    void** m_pRenderableVtbl;
    u8 pad18[0x30];
    void* m_p48;
    u8 pad50[0x919];
    u8 m_b969;
};

struct HandleVec_7095b0_eb1
{
    CHandle_eb1* m_pMemory;
    u8 pad08[0x10];
    s32 m_nCount;
};

struct ListEntry_889dc0_eb1
{
    CHandle_eb1 m_hEnt;
    s32 m_nTag;
};

struct List_889dc0_eb1
{
    u32 pad00;
    ListEntry_889dc0_eb1 m_entries[16];
    s32 m_nCount;
};

struct Ent_889dc0_eb1
{
    u8 pad00[0x9C8];
    List_889dc0_eb1* m_pList;
};
} // namespace

// @decomp va=0x1405c4e40 size=131 status=cleaned symbol=Dtor_5c4e40
extern "C" DECOMP_NOINLINE void Dtor_5c4e40(Obj_5c4e40_eb1* self)
{
    sub_1406b6f60(&self->m_tree);
    self->m_tree.~RBTree_5c4e40_eb1();
    self->vtbl = &g_vtbl_5c4e40_eb1;
}

// @decomp va=0x1408394a0 size=176 status=cleaned symbol=PurgePtrList_8394a0
extern "C" DECOMP_NOINLINE void PurgePtrList_8394a0(Obj_8394a0_eb1* self)
{
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        IMemAlloc_eb1* a = EnsureAlloc_eb1();
        void* elem = *reinterpret_cast<void**>(reinterpret_cast<u8*>(self->m_pMemory) + i * 8);
        a->Free(elem);
    }
    self->m_nCount = 0;
    if (self->m_nGrowSize >= 0)
    {
        if (self->m_pMemory)
        {
            IMemAlloc_eb1* pAlloc = g_pMemAlloc_eb1;
            void* pMem = self->m_pMemory;
            if (!pAlloc)
            {
                pAlloc = CreateGlobalMemAlloc_eb1();
                pMem = self->m_pMemory;
                g_pMemAlloc_eb1 = pAlloc;
            }
            pAlloc->Free(pMem);
            self->m_pMemory = nullptr;
        }
        self->m_nAllocCount = 0;
    }
    self->m_q40 = 0;
}

// @decomp va=0x14061a420 size=173 status=cleaned symbol=ForwardRenderable_61a420
extern "C" DECOMP_NOINLINE s32 ForwardRenderable_61a420(Ent_61a420_eb1* self, s32 arg)
{
    if (self->m_b969)
        return 2;
    void** mv = g_pSys_61a420_eb1->vtbl;
    using GetIntFn = s32 (__fastcall*)(void*);
    using GetU16Fn = u16 (__fastcall*)(void*);
    using DispatchFn = s32 (__fastcall*)(Iface_eb1*, void*, s32, u16, s32, s32);
    void* rend = &self->m_pRenderableVtbl;
    s32 x = reinterpret_cast<GetIntFn>(self->m_pRenderableVtbl[0x68 / 8])(rend);
    u16 y = reinterpret_cast<GetU16Fn>(self->m_pRenderableVtbl[0xF0 / 8])(rend);
    s32 z = reinterpret_cast<GetIntFn>(self->m_pRenderableVtbl[0xE8 / 8])(rend);
    Iface_eb1* sys = g_pSys_61a420_eb1;
    return reinterpret_cast<DispatchFn>(mv[0x98 / 8])(sys, self->m_p48, z, y, x, arg);
}

// @decomp va=0x1407095b0 size=156 status=cleaned symbol=FindHandle_7095b0
extern "C" DECOMP_NOINLINE s32 FindHandle_7095b0(HandleVec_7095b0_eb1* self, CHandle_eb1* pTarget)
{
    for (s32 i = 0; i < self->m_nCount; ++i)
    {
        void* target = HandleGet_eb1(*pTarget);
        void* cur = HandleGet_eb1(self->m_pMemory[i]);
        if (cur == target)
            return i;
    }
    return -1;
}

// @decomp va=0x140889dc0 size=191 status=cleaned symbol=RemoveListEntry_889dc0
extern "C" DECOMP_NOINLINE void RemoveListEntry_889dc0(Ent_889dc0_eb1* self, void* target, s32 tag)
{
    List_889dc0_eb1* list = self->m_pList;
    if (!list)
        return;
    s32 i = 0;
    for (; i < list->m_nCount; ++i)
    {
        if (list->m_entries[i].m_nTag == tag && HandleGet_eb1(list->m_entries[i].m_hEnt) == target)
            break;
    }
    --list->m_nCount;
    list->m_entries[i] = list->m_entries[list->m_nCount];
    list->m_entries[list->m_nCount].m_hEnt.m_Index = 0xFFFFFFFFu;
    if (list->m_nCount == 0)
        self->m_pList = nullptr;
}
