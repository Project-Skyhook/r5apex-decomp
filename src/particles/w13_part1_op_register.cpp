// Particle operator definition registration helper and tables.

#include "tier0/platform.h"

struct ParticleOpMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

static ParticleOpMemAlloc* g_pMemAlloc;
extern "C" ParticleOpMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE ParticleOpMemAlloc* GetParticleOpMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct ParticleOpUtlMemory
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetParticleOpMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetParticleOpMemAlloc()->Alloc(nBytes);
        }
    }
};

struct ParticleOpUtlVector
{
    ParticleOpUtlMemory<8> m_Memory; // +0x00
    s32 m_Size;                       // +0x18
    s32 _pad1c;                       // +0x1c

    FORCEINLINE void AddToTail(void* val)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        ((void**)m_Memory.m_pMemory)[elem] = val;
    }
};

struct CParticleOpMgr
{
    ParticleOpUtlVector m_OpLists[8];
};

extern "C" CParticleOpMgr* g_pParticleOpMgr_14d4e6d68;

// Appends an operator definition pointer to the manager's list for the specified operator type.
// @decomp va=0x140b1a9f0 symbol=RegisterParticleOpByType_140b1a9f0 status=cleaned name=CParticleSystemMgr::RegisterOperatorByType subsys=particles
extern "C" DECOMP_NOINLINE void RegisterParticleOpByType_140b1a9f0(void* pUnused, s32 nType, void* pOpDef)
{
    (void)pUnused;
    ParticleOpUtlVector* __restrict vec = &g_pParticleOpMgr_14d4e6d68->m_OpLists[nType];
    vec->AddToTail(pOpDef);
}
