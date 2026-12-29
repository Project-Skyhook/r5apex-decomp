// Source client CUtlLinkedList / CUtlRBTree node allocation instantiations.
#include "tier0/platform.h"

namespace ClientLinkedLists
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

static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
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

// Variant with m_FirstFree/m_ElementCount/m_TotalElements/m_LastAlloc at +0x18..+0x23 (global)
template <size_t ElemSize, size_t PrevOff, size_t NextOff>
struct LinkedList16B
{
    using NodeT = ListNode<ElemSize, PrevOff, NextOff>;
    NodeT* m_pMemory;
    s64    m_nAllocationCount;
    s64    m_nGrowSize;
    u16    m_Head;
    u16    m_Tail;
    u16    m_FirstFree;
    u16    m_ElementCount;
    u16    m_TotalElements;
    u16    m_LastAlloc;
    u8     m_pad24[4];
    NodeT* m_pElements;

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

// 32-bit index linked list
template <size_t ElemSize, size_t NextOff>
struct LinkedList32
{
    struct NodeT
    {
        u8 pad[ElemSize];
        s32& Next() { return *reinterpret_cast<s32*>(pad + NextOff); }
    };
    NodeT* m_pMemory;          // +0x00
    s64    m_nAllocationCount; // +0x08
    s64    m_nGrowSize;        // +0x10
    s32    m_Head;             // +0x18
    s32    m_Tail;             // +0x1c
    s32    m_FirstFree;        // +0x20
    s32    m_ElementCount;     // +0x24
    s32    m_TotalElements;    // +0x28
    s32    m_LastAlloc;        // +0x2c
    NodeT* m_pElements;        // +0x30

    struct Iter
    {
        s32 idx;
        FORCEINLINE Iter(s32 i) : idx(i) {}
        FORCEINLINE operator s32() const { return idx; }
    };

    FORCEINLINE bool Valid(s32 i) const { return u32(i) < u32(m_nAllocationCount); }
    FORCEINLINE Iter First() const { return Valid(0) ? Iter(0) : Iter(-1); }
    FORCEINLINE Iter After(s32 i) const { return Valid(i + 1) ? Iter(i + 1) : Iter(-1); }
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
        if (size < wanted)
        {
            if (size == 0 && wanted < 0)
                size = -1;
            else
            {
                while (size < wanted)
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

    FORCEINLINE s32 AllocInternal(int& ovf, int& inv)
    {
        s32 elem;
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
            m_FirstFree = m_pMemory[elem].Next();
        }
        m_pMemory[elem].Next() = -1;
        return elem;
    }
};

extern "C" int g_ll_ovf_6b6780, g_ll_inv_6b6780;
extern "C" int g_ll_ovf_6b7510, g_ll_inv_6b7510;
extern "C" int g_ll_ovf_6b6a50, g_ll_inv_6b6a50;
extern "C" int g_ll_ovf_70ea00, g_ll_inv_70ea00;
extern "C" int g_ll_ovf_6b5d10, g_ll_inv_6b5d10;
extern "C" int g_ll_ovf_6b5fa0, g_ll_inv_6b5fa0;
extern "C" LinkedList16<32, 0x18, 0x1a> g_list_6b6a50;
extern "C" LinkedList16<24, 0x10, 0x12> g_list_70ea00;

} // namespace ClientLinkedLists
using namespace ClientLinkedLists;

extern "C" {

// @decomp va=0x1406b6780 symbol=LinkedList20_AllocNode status=cleaned name=CUtlLinkedList<Elem20>::AllocNode subsys=client_entities
DECOMP_NOINLINE u16 LinkedList20_AllocNode(LinkedList16<20, 0x10, 0x12>* __restrict self)
{
    return self->AllocInternal(g_ll_ovf_6b6780, g_ll_inv_6b6780);
}

// @decomp va=0x1406b7510 symbol=LinkedList320_AllocNode status=cleaned name=CUtlLinkedList<Elem320>::AllocNode subsys=client_entities
DECOMP_NOINLINE u16 LinkedList320_AllocNode(LinkedList16<320, 0x130, 0x132>* __restrict self)
{
    return self->AllocInternal(g_ll_ovf_6b7510, g_ll_inv_6b7510);
}

} // extern "C"
