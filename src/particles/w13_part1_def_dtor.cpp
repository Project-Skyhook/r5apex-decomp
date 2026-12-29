// Particle system definition destructor (0x140b0c730).

#include "tier0/platform.h"

struct DtorMemAllocW13
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0; // +0x28
};

struct RefTargetW13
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
    virtual void Release() = 0; // +0x68
};

static DtorMemAllocW13* g_pMemAlloc;
extern "C" DtorMemAllocW13* CreateGlobalMemAlloc();
extern "C" void* g_pResourceSystem_14d40b378;
extern "C" void sub_140b13d20(void* pChild);
extern "C" void sub_140b1cdc0(void* pVec);
extern "C" void sub_140b0c690(void* pObj);

static FORCEINLINE DtorMemAllocW13* DtorAllocW13()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct DtorUtlMemW13
{
    void* m_pMemory;          // +0x00
    s64 m_nAllocationCount;   // +0x08
    s64 m_nGrowSize;          // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                DtorAllocW13()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~DtorUtlMemW13()
    {
        Purge();
    }
};

struct DtorUtlVecW13
{
    DtorUtlMemW13 m_Memory; // +0x00
    s32 m_Size;             // +0x18
    s32 _pad1c;             // +0x1c

    FORCEINLINE void Purge()
    {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~DtorUtlVecW13()
    {
        Purge();
    }
};

struct IntrusiveNodeW13
{
    IntrusiveNodeW13* m_pNext;  // +0x00
    IntrusiveNodeW13* m_pPrev;  // +0x08
    IntrusiveNodeW13** m_ppHead; // +0x10

    FORCEINLINE void Unlink()
    {
        IntrusiveNodeW13** pp = m_ppHead;
        if (pp)
        {
            if (m_pPrev)
            {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext)
                    m_pNext->m_pPrev = m_pPrev;
            }
            else if (*pp == this)
            {
                IntrusiveNodeW13* pNext = m_pNext;
                *pp = pNext;
                if (pNext)
                    pNext->m_pPrev = nullptr;
            }
            m_pPrev = nullptr;
            m_pNext = nullptr;
            m_ppHead = nullptr;
        }
    }
};

struct IntrusiveListHeadW13
{
    IntrusiveNodeW13* m_pHead;
    ~IntrusiveListHeadW13()
    {
        IntrusiveNodeW13* cur = m_pHead;
        while (cur)
        {
            IntrusiveNodeW13* next = cur->m_pNext;
            cur->m_pNext = nullptr;
            cur->m_pPrev = nullptr;
            cur->m_ppHead = nullptr;
            cur = next;
        }
        m_pHead = nullptr;
    }
};

struct ResRefW13
{
    RefTargetW13* m_pPtr; // +0x00
    u8 m_bWeak;           // +0x08
    u8 _pad09[7];

    ~ResRefW13()
    {
        if (m_pPtr && g_pResourceSystem_14d40b378)
        {
            if (!m_bWeak)
                m_pPtr->Release();
            m_pPtr = nullptr;
        }
    }
};

struct DtorVecHolderW13
{
    u8 _pad[0x20];
    ~DtorVecHolderW13() { sub_140b1cdc0(this); }
};

struct DtorSubObjW13
{
    u8 _pad[0x108];
    ~DtorSubObjW13() { sub_140b0c690(this); }
};

struct DtorNodeHolderW13
{
    IntrusiveNodeW13 m_Node;
    ~DtorNodeHolderW13() { m_Node.Unlink(); }
};

struct Zero64W13
{
    s64 m_nVal;
    ~Zero64W13() { m_nVal = 0; }
};

struct CParticleDefDtorW13
{
    IntrusiveListHeadW13 m_List; // +0x000
    u8 _pad08[0x28];
    ResRefW13 m_Res0;            // +0x030
    ResRefW13 m_Res1;            // +0x040
    u8 _pad50[0x10];
    void* m_pChild;              // +0x060
    DtorUtlMemW13 m_Mem68;       // +0x068
    Zero64W13 m_n80;             // +0x080
    u8 _pad88[0x18];
    DtorNodeHolderW13 m_NodeA0;  // +0x0a0
    u8 _padB8[0x28];
    DtorSubObjW13 m_SubE0;       // +0x0e0
    DtorUtlMemW13 m_Mem1E8;      // +0x1e8
    Zero64W13 m_n200;            // +0x200
    DtorUtlVecW13 m_VH208;    // +0x208
    DtorUtlVecW13 m_VH228;    // +0x228
    DtorUtlVecW13 m_VH248;    // +0x248
    DtorUtlVecW13 m_VH268;    // +0x268
    DtorUtlVecW13 m_VH288;    // +0x288
    DtorUtlVecW13 m_VH2A8;    // +0x2a8
    DtorUtlVecW13 m_Vec2C8;      // +0x2c8
    DtorUtlVecW13 m_Vec2E8;      // +0x2e8
    DtorUtlVecW13 m_Vec308;      // +0x308
    DtorUtlVecW13 m_Vec328;      // +0x328
    DtorUtlVecW13 m_Vec348;      // +0x348
    DtorUtlVecW13 m_Vec368;      // +0x368
    DtorUtlVecW13 m_Vec388;      // +0x388
    DtorUtlVecW13 m_Vec3A8;      // +0x3a8

    // @decomp va=0x140b0c730 symbol=??1CParticleDefDtorW13@@QEAA@XZ status=matched name=sub_140b0c730 subsys=particles
    DECOMP_NOINLINE ~CParticleDefDtorW13()
    {
        while (void* pChild = m_pChild)
            sub_140b13d20(pChild);
        sub_140b1cdc0(&m_VH208);
        sub_140b1cdc0(&m_VH228);
        sub_140b1cdc0(&m_VH248);
        sub_140b1cdc0(&m_VH268);
        sub_140b1cdc0(&m_VH288);
        sub_140b1cdc0(&m_VH2A8);
    }
};

extern "C" void ForceEmitDefDtor(CParticleDefDtorW13* self)
{
    self->~CParticleDefDtorW13();
}
