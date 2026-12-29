// @decomp-ltcg
// CUtlVector<Record> append helper querying a global interface for entry metadata.

#include "tier0/platform.h"

namespace AppendEntry
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

struct RecordMgr
{
    void** vtbl;
    bool QueryFlag()
    {
        return reinterpret_cast<bool (*)(void*)>(vtbl[0xf8 / 8])(this);
    }
    void* Lookup(void* key)
    {
        return reinterpret_cast<void* (*)(void*, void*)>(vtbl[0x138 / 8])(this, key);
    }
};

extern "C" VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();
extern "C" RecordMgr* g_pRecordMgr_14D40B358;

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct TailStorage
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
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct TailVector
{
    TailStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                     // +0x18

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

struct Record
{
    bool flag;
    void* key;
    void* value;
};
}
using namespace AppendEntry;

// @decomp va=0x140283c00 symbol=AppendEntry_140283C00 status=cleaned name=sub_140283c00 subsys=engine_core
extern "C" DECOMP_NOINLINE void AppendEntry_140283C00(TailVector<24>* list, void* key)
{
    Record item;
    item.key = key;
    item.flag = g_pRecordMgr_14D40B358->QueryFlag();
    item.value = g_pRecordMgr_14D40B358->Lookup(key);
    int index = list->m_Size;
    list->AddMultipleToTail(1);
    reinterpret_cast<Record*>(list->m_Memory.m_pMemory)[index] = item;
}
