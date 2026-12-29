#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: AppendVectorSlot, PurgePool.
// ---------------------------------------------------------------------------

namespace ClientEntityStorage
{
struct Vector { float x, y, z; };

struct VectorAllocator
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static VectorAllocator* g_Allocator_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static __forceinline VectorAllocator* GetVectorAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct VectorMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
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
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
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
            m_pMemory = static_cast<T*>(GetVectorAllocator()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T)));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = static_cast<T*>(GetVectorAllocator()->Alloc(nBytes));
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct VectorStorage
{
    VectorMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18

    FORCEINLINE s32 AddUninitialized()
    {
        const s64 elem = m_Size;
        s64 need = static_cast<s64>(static_cast<s32>(elem) + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity(static_cast<s64>(static_cast<s32>(elem) + 1));
        m_Size++;
        return elem;
    }

};

// @decomp va=0x140842ea0 symbol=AppendVectorSlot_140842EA0 status=cleaned name=AppendVectorSlot subsys=client_entities
extern "C" DECOMP_NOINLINE s32 AppendVectorSlot_140842EA0(VectorStorage<Vector>* vector)
{
    return vector->AddUninitialized();
}

struct Node
{
    void* item;
    u16 m_nPrev, m_nNext;
};

struct Pool
{
    Node* m_pNodes;
    byte storage[16];
    u16 m_nHead, m_nTail, m_nFree, m_nCount, reserved, m_nMax;
};
extern "C" Pool g_Pool_1422E8F60;

// @decomp va=0x14084a7a0 symbol=PurgePool_14084A7A0 status=cleaned name=PurgePool subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgePool_14084A7A0()
{
    if (g_Pool_1422E8F60.m_nMax == 0xffff)
        return;
    u16 cur = g_Pool_1422E8F60.m_nHead;
    while (cur != 0xffff)
    {
        Node* pN = &g_Pool_1422E8F60.m_pNodes[cur];
        u16 nxt = pN->m_nNext;
        pN->m_nPrev = cur;
        pN->m_nNext = (nxt == 0xffff) ? g_Pool_1422E8F60.m_nFree : nxt;
        cur = nxt;
    }
    if (g_Pool_1422E8F60.m_nHead != 0xffff)
        g_Pool_1422E8F60.m_nFree = g_Pool_1422E8F60.m_nHead;
    g_Pool_1422E8F60.m_nHead = 0xffff;
    g_Pool_1422E8F60.m_nTail = 0xffff;
    g_Pool_1422E8F60.m_nCount = 0;
}

}
