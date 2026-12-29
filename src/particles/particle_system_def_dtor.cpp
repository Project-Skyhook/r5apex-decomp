// CParticleSystemDefinition destructor.

#include "tier0/platform.h"

// Particle system definition destructor (0x140b0c730).


struct ParticleDefMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0; // +0x28
};

struct ParticleResTarget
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

static ParticleDefMemAlloc* g_pMemAlloc;
extern "C" ParticleDefMemAlloc* CreateGlobalMemAlloc();
extern "C" void* g_pResourceSystem_14d40b378;
extern "C" void sub_140b13d20(void* pChild);
extern "C" void sub_140b1cdc0(void* pVec);
extern "C" void sub_140b0c690(void* pObj);

static FORCEINLINE ParticleDefMemAlloc* GetDefMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct ParticleUtlMemory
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
                GetDefMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~ParticleUtlMemory()
    {
        Purge();
    }
};

struct ParticleUtlVector
{
    ParticleUtlMemory m_Memory; // +0x00
    s32 m_Size;                 // +0x18
    s32 _pad1c;                 // +0x1c

    FORCEINLINE void Purge()
    {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~ParticleUtlVector()
    {
        Purge();
    }
};

struct IntrusiveNode
{
    IntrusiveNode* m_pNext;   // +0x00
    IntrusiveNode* m_pPrev;   // +0x08
    IntrusiveNode** m_ppHead; // +0x10

    FORCEINLINE void Unlink()
    {
        IntrusiveNode** pp = m_ppHead;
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
                IntrusiveNode* pNext = m_pNext;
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

struct IntrusiveListHead
{
    IntrusiveNode* m_pHead;
    ~IntrusiveListHead()
    {
        IntrusiveNode* cur = m_pHead;
        while (cur)
        {
            IntrusiveNode* next = cur->m_pNext;
            cur->m_pNext = nullptr;
            cur->m_pPrev = nullptr;
            cur->m_ppHead = nullptr;
            cur = next;
        }
        m_pHead = nullptr;
    }
};

struct ParticleResRef
{
    ParticleResTarget* m_pPtr; // +0x00
    u8 m_bWeak;                // +0x08
    u8 _pad09[7];

    ~ParticleResRef()
    {
        if (m_pPtr && g_pResourceSystem_14d40b378)
        {
            if (!m_bWeak)
                m_pPtr->Release();
            m_pPtr = nullptr;
        }
    }
};

struct DefVecHolder
{
    u8 _pad[0x20];
    ~DefVecHolder() { sub_140b1cdc0(this); }
};

struct DefSubObj
{
    u8 _pad[0x108];
    ~DefSubObj() { sub_140b0c690(this); }
};

struct DefNodeHolder
{
    IntrusiveNode m_Node;
    ~DefNodeHolder() { m_Node.Unlink(); }
};

struct ZeroedCounter64
{
    s64 m_nVal;
    ~ZeroedCounter64() { m_nVal = 0; }
};

struct CParticleSystemDefinitionDtor
{
    IntrusiveListHead m_List;     // +0x000
    u8 _pad08[0x28];
    ParticleResRef m_Res0;        // +0x030
    ParticleResRef m_Res1;        // +0x040
    u8 _pad50[0x10];
    void* m_pChild;               // +0x060
    ParticleUtlMemory m_Mem68;    // +0x068
    ZeroedCounter64 m_n80;        // +0x080
    u8 _pad88[0x18];
    DefNodeHolder m_NodeA0;       // +0x0a0
    u8 _padB8[0x28];
    DefSubObj m_SubE0;            // +0x0e0
    ParticleUtlMemory m_Mem1E8;   // +0x1e8
    ZeroedCounter64 m_n200;       // +0x200
    ParticleUtlVector m_OpVec0;   // +0x208
    ParticleUtlVector m_OpVec1;   // +0x228
    ParticleUtlVector m_OpVec2;   // +0x248
    ParticleUtlVector m_OpVec3;   // +0x268
    ParticleUtlVector m_OpVec4;   // +0x288
    ParticleUtlVector m_OpVec5;   // +0x2a8
    ParticleUtlVector m_Vec2C8;   // +0x2c8
    ParticleUtlVector m_Vec2E8;   // +0x2e8
    ParticleUtlVector m_Vec308;   // +0x308
    ParticleUtlVector m_Vec328;   // +0x328
    ParticleUtlVector m_Vec348;   // +0x348
    ParticleUtlVector m_Vec368;   // +0x368
    ParticleUtlVector m_Vec388;   // +0x388
    ParticleUtlVector m_Vec3A8;   // +0x3a8

    // Unlinks all active particle collections, deletes all 6 operator lists, and lets member destructors clean up remaining vectors, nodes, and resource refs.
    // @decomp va=0x140b0c730 symbol=??1CParticleSystemDefinitionDtor@@QEAA@XZ status=cleaned name=CParticleSystemDefinition::~CParticleSystemDefinition subsys=particles
    DECOMP_NOINLINE ~CParticleSystemDefinitionDtor()
    {
        while (void* pChild = m_pChild)
            sub_140b13d20(pChild);
        sub_140b1cdc0(&m_OpVec0);
        sub_140b1cdc0(&m_OpVec1);
        sub_140b1cdc0(&m_OpVec2);
        sub_140b1cdc0(&m_OpVec3);
        sub_140b1cdc0(&m_OpVec4);
        sub_140b1cdc0(&m_OpVec5);
    }
};

extern "C" void ForceEmitDefDtor(CParticleSystemDefinitionDtor* self)
{
    self->~CParticleSystemDefinitionDtor();
}
