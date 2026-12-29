// Source Engine vgui: AppendVectorValue implementation.
#include "tier0/platform.h"
#include <intrin.h>

struct VectorAllocator
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" VectorAllocator* g_Allocator_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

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
        auto* allocator = g_Allocator_14D40B538;
        m_nAllocationCount = nNew;
        T* memory = m_pMemory;
        if (memory)
        {
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                nNew = m_nAllocationCount;
                memory = m_pMemory;
                g_Allocator_14D40B538 = allocator;
            }
            m_pMemory = static_cast<T*>(allocator->Realloc(memory, nNew * sizeof(T)));
        }
        else
        {
            const size_t bytes = nNew * sizeof(T);
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                g_Allocator_14D40B538 = allocator;
            }
            m_pMemory = static_cast<T*>(allocator->Alloc(bytes));
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct VectorStorage
{
    VectorMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18

    FORCEINLINE s32 AddToTail(const T& src)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        m_Memory.m_pMemory[elem] = src;
        return elem;
    }
};

// @decomp va=0x1404d4880 symbol=AppendVectorValue_1404D4880 status=cleaned name=AppendVectorValue subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 AppendVectorValue_1404D4880(VectorStorage<u32, 8>* vector, const u32* value)
{
    return vector->AddToTail(*value);
}
