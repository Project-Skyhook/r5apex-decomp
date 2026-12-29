#include <intrin.h>
#include <string.h>
#include <new>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

namespace ClientRecordList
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

static FORCEINLINE IMemAlloc* AllocatorHandle(IMemAlloc* value)
{
    return reinterpret_cast<IMemAlloc*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(value))));
}

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            _addcarry_u64(0, nGrowSize - (nNewSize - 1) % nGrowSize, nNewSize - 1, &result);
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

    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAllocCount(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        IMemAlloc* allocator = g_pMemAlloc_14D40B538;
        m_nAllocCount = nNew;
        _ReadWriteBarrier();
        T* memory = m_pMemory;
        if (memory)
        {
            allocator = AllocatorHandle(allocator);
            if (!allocator)
            {
                allocator = CreateMemAlloc_140462930();
                nNew = m_nAllocCount;
                memory = m_pMemory;
                g_pMemAlloc_14D40B538 = allocator;
            }
            m_pMemory = static_cast<T*>(AllocatorHandle(allocator)->Realloc(memory, nNew * sizeof(T)));
        }
        else
        {
            size_t bytes = nNew * sizeof(T);
            allocator = AllocatorHandle(allocator);
            if (!allocator)
                g_pMemAlloc_14D40B538 = allocator = CreateMemAlloc_140462930();
            m_pMemory = static_cast<T*>(allocator->Alloc(bytes));
        }
    }

    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        if (nAllocationRequested - m_nAllocCount > 0)
            EnsureCapacity(nAllocationRequested);
        m_nSize += num;
    }
};

struct String
{
    String() : data(nullptr), capacity(0), growth(0), length(0) {}
    char* data;
    s64 capacity, growth, length;
};

struct Record
{
    int id, type;
    String name;
    void* object;
    int flags;
};

extern "C" void SetString_14047FA30(String*, const char*, size_t);
}

using namespace ClientRecordList;

// @decomp va=0x140697ca0 symbol=AppendRecord_140697CA0 status=cleaned name=AppendRecord subsys=client_entities
extern "C" DECOMP_NOINLINE int AppendRecord_140697CA0(CUtlVector<Record>* list, const Record& source)
{
    int index = list->m_nSize;
    list->GrowVector();
    Record& item = list->m_pMemory[index];
    item.id = source.id;
    item.type = source.type;
    new (&item.name) String();
    const char* name = !source.name.length ? "" : source.name.data;
    size_t length = name ? strlen(name) + 1 : 0;
    SetString_14047FA30(&item.name, name, length);
    item.object = source.object;
    item.flags = source.flags;
    return index;
}
