// @decomp-ltcg
#include "tier0/memalloc.h"
#include <string.h>
#include <intrin.h>


namespace
{
static FORCEINLINE IMemAlloc* ListAllocator()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct VectorStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void Grow()
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + 1;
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
            m_pMemory = (u8*)ListAllocator()->ReallocImpl(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)ListAllocator()->AllocImpl(nBytes);
        }
    }
};

#pragma pack(push, 4)
struct ListNode
{
    byte payload[20];
    union
    {
        u64 links;
        struct
        {
            u16 previous, next, flags, freeNext;
        };
    };
};
#pragma pack(pop)

struct List
{
    VectorStorage<28> memory;
    u16 root;
    u16 firstFree;
    u16 size;
    u16 nextIndex;
    ListNode* elements;

    FORCEINLINE ListNode* Nodes() const { return reinterpret_cast<ListNode*>(memory.m_pMemory); }
};

extern "C" void ReportError_140464C60(const char*, ...);
extern "C" const char g_NodeOverflow_1413240B8[];

}

// @decomp va=0x1401c7d00 symbol=AllocateListNode_1401C7D00 status=cleaned name=sub_1401c7d00 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 AllocateListNode_1401C7D00(List* list)
{
    constexpr u16 invalid = 0xffff;
    u16 index = list->firstFree;
    if (index == invalid)
    {
        if (list->nextIndex == list->memory.m_nAllocationCount)
            list->memory.Grow();
        index = list->nextIndex++;
        if (index == invalid)
            ReportError_140464C60(g_NodeOverflow_1413240B8);
    }
    else
    {
        list->firstFree = list->Nodes()[index].freeNext;
    }
    ListNode* node = &list->Nodes()[index];
    unsigned result = index;

    node->previous = node->next = node->flags = node->freeNext = invalid;
    ++list->size;
    list->elements = list->Nodes();
    return result;
}
