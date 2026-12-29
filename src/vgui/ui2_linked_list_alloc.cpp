// Source Engine vgui: AllocListNode implementation.
#include "tier0/platform.h"

namespace VGuiLinkedList
{

struct IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc* g_Allocator_14D40B538;
extern "C" IMemAlloc* GetAllocator_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

template <size_t ElemSize, size_t PrevOff, size_t NextOff>
struct ListNode
{
    u8 pad[ElemSize];
    u16& Prev() { return *reinterpret_cast<u16*>(pad + PrevOff); }
    u16& Next() { return *reinterpret_cast<u16*>(pad + NextOff); }
};

template <size_t ElemSize, size_t PrevOff, size_t NextOff>
struct LinkedList16
{
    using NodeT = ListNode<ElemSize, PrevOff, NextOff>;
    NodeT* m_pMemory;          // +0x00
    s64    m_nAllocationCount; // +0x08
    s64    m_nGrowSize;        // +0x10
    u16    m_Head;             // +0x18
    u16    m_Tail;             // +0x1a
    u16    m_FirstFree;        // +0x1c
    u16    m_ElementCount;     // +0x1e
    u16    m_TotalElements;    // +0x20
    u16    m_LastAlloc;        // +0x22
    u8     m_pad24[4];
    NodeT* m_pElements;        // +0x28

    struct Iter
    {
        u16 idx;
        FORCEINLINE Iter(u16 i) : idx(i) {}
        FORCEINLINE operator u16() const { return idx; }
    };

    FORCEINLINE bool Valid(u16 i) const { return i < u16(m_nAllocationCount); }
    FORCEINLINE Iter First() const { return Valid(0) ? Iter(0) : Iter(0xffff); }
    FORCEINLINE Iter After(u16 i) const { return Valid(i + 1) ? Iter(i + 1) : Iter(0xffff); }
    FORCEINLINE Iter Next() const { return Valid(m_LastAlloc) ? After(m_LastAlloc) : First(); }

    FORCEINLINE void Grow()
    {
        if (m_nGrowSize < 0) return;
        s64 size = m_nAllocationCount, wanted = m_nAllocationCount + 1;
        if (m_nGrowSize)
            size = (1 + (wanted - 1) / m_nGrowSize) * m_nGrowSize;
        else
        {
            if (!size) size = (31 + s64(ElemSize)) / s64(ElemSize);
            while (size < wanted) size *= 2;
        }
        if (u16(size) < wanted)
        {
            if (!u16(size) && wanted <= 65535)
                --size;
            else
            {
                if (u16(wanted) != wanted) return;
                while (u16(size) < wanted)
                    size = (size + wanted) / 2;
            }
        }
        m_nAllocationCount = size;
        if (m_pMemory)
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        else
        {
            size_t bytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<NodeT*>(GetMemAlloc()->Alloc(bytes));
        }
    }

    FORCEINLINE u16 AllocInternal(int& ovf, int& inv)
    {
        u16 elem;
        if (m_FirstFree == 0xffff)
        {
            Iter it = Next();
            if (!Valid(it))
            {
                Grow();
                m_pElements = m_pMemory;
                it = Next();
                if (!Valid(it))
                {
                    if (ovf < 10) ++ovf;
                    return 0xffff;
                }
            }
            elem = it;
            if (elem == 0xffff)
            {
                if (inv < 10) ++inv;
                return 0xffff;
            }
            m_LastAlloc = it;
            ++m_TotalElements;
        }
        else
        {
            elem = m_FirstFree;
            m_FirstFree = m_pMemory[m_FirstFree].Next();
        }
        m_pMemory[elem].Next() = elem;
        m_pMemory[elem].Prev() = elem;
        return elem;
    }
};

}

extern "C" int g_ListGrowFailures_1696CCCB0;
extern "C" int g_ListIndexFailures_1696CCCDC;

// @decomp va=0x14052f030 symbol=AllocListNode_14052F030 status=cleaned name=AllocListNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 AllocListNode_14052F030(VGuiLinkedList::LinkedList16<40, 0x20, 0x22>* __restrict list)
{
    return list->AllocInternal(g_ListGrowFailures_1696CCCB0, g_ListIndexFailures_1696CCCDC);
}

extern "C" int g_ListGrowFailures_1696CCD30;
extern "C" int g_ListIndexFailures_1696CCD34;

// @decomp va=0x14053a670 symbol=AllocListNode_14053A670 status=cleaned name=AllocListNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 AllocListNode_14053A670(VGuiLinkedList::LinkedList16<80, 0x48, 0x4A>* __restrict list)
{
    return list->AllocInternal(g_ListGrowFailures_1696CCD30, g_ListIndexFailures_1696CCD34);
}

extern "C" int g_ListGrowFailures_1696CCCBC;
extern "C" int g_ListIndexFailures_1696CCCC0;

// @decomp va=0x14052ed70 symbol=AllocListNode_14052ED70 status=cleaned name=AllocListNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 AllocListNode_14052ED70(VGuiLinkedList::LinkedList16<8, 4, 6>* __restrict list)
{
    return list->AllocInternal(g_ListGrowFailures_1696CCCBC, g_ListIndexFailures_1696CCCC0);
}

