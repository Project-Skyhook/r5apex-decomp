// @decomp-ltcg
// Registers weapon operator descriptors with the global weapon operator manager.
#include <intrin.h>
#include "tier0/platform.h"

namespace ParticleOperatorRegistry
{
struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<bool alignRemainder>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            unsigned __int64 result;
            if (alignRemainder)
            {
                nAllocationCount = nGrowSize - (nNewSize - 1) % nGrowSize;
                _addcarry_u64(0, nAllocationCount, nNewSize - 1, &result);
            }
            else
            {
                nAllocationCount = nNewSize - 1;
                nAllocationCount -= nAllocationCount % nGrowSize;
                _addcarry_u64(0, nAllocationCount, nGrowSize, &result);
            }
            nAllocationCount = result;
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

    template<bool alignRemainder>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount<alignRemainder>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        auto* memory = &m_pMemory;
        m_nAllocCount = nNew;
        if (*memory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(*memory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool alignRemainder>
    FORCEINLINE void Append(T value)
    {
        int index = m_nSize;
        s64 required = index + 1;
        if (required - m_nAllocCount > 0)
            EnsureCapacity<alignRemainder>(required);
        ++m_nSize;
        m_pMemory[index] = value;
    }
};

struct Operator;
struct Manager
{
    byte pad[0xe0];
    CUtlVector<Operator*> operators;
};
extern "C" Manager* g_Manager_14D4E6D68;
extern "C" Operator g_Operator_141F10798;
extern "C" Operator g_Operator_141F10718;
extern "C" Operator g_Operator_141F0BFC8;
extern "C" Operator g_Operator_141F111E8;
extern "C" Operator g_Operator_141F11168;
extern "C" Operator g_Operator_141F0EDB8;

// @decomp va=0x140aaba80 symbol=RegisterOperators_140AABA80 status=cleaned name=RegisterOperators subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RegisterOperators_140AABA80()
{
    g_Manager_14D4E6D68->operators.Append<true>(&g_Operator_141F10798);
    g_Manager_14D4E6D68->operators.Append<true>(&g_Operator_141F10718);
    g_Manager_14D4E6D68->operators.Append<true>(&g_Operator_141F0BFC8);
    g_Manager_14D4E6D68->operators.Append<true>(&g_Operator_141F111E8);
    g_Manager_14D4E6D68->operators.Append<false>(&g_Operator_141F11168);
    g_Manager_14D4E6D68->operators.Append<false>(&g_Operator_141F0EDB8);
}
}
