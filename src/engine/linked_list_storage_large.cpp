// Source Engine: Global CUtlLinkedList<T, u16>::AllocInternal instantiations for 16-byte and 40-byte pools.

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine global CUtlLinkedList<T, unsigned short>::AllocInternal
// ---------------------------------------------------------------------------

struct LinkedAlloc_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern LinkedAlloc_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" LinkedAlloc_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct LinkedAlloc_Iterator
{
    u16 index;

    LinkedAlloc_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct LinkedAlloc_List
{
    Elem* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    typename Elem::GrowthType m_nGrowSize;        // +0x10
    u16 m_Head;             // +0x18
    u16 m_Tail;             // +0x1a
    u16 m_FirstFree;        // +0x1c
    u16 m_ElementCount;     // +0x1e
    u16 m_TotalElements;    // +0x20
    LinkedAlloc_Iterator m_LastAlloc;     // +0x22
    u8 pad_24[4];
    Elem* m_pElements;      // +0x28

    FORCEINLINE bool valid(const LinkedAlloc_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE LinkedAlloc_Iterator next(const LinkedAlloc_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? LinkedAlloc_Iterator(idx) : LinkedAlloc_Iterator(0xffff);
    }

    FORCEINLINE LinkedAlloc_Iterator first() const
    {
        return !valid(0) ? LinkedAlloc_Iterator(0xffff) : LinkedAlloc_Iterator(0);
    }
};

struct LinkedAlloc_Elem16
{
    using GrowthType = s64;
    static constexpr bool cacheFirst = false;
    u64 m_Data;      // +0x00
    u16 m_Previous;  // +0x08
    u16 m_Next;      // +0x0a
    u32 m_pad0c;     // +0x0c
}; // sizeof = 0x10
static_assert(sizeof(LinkedAlloc_Elem16) == 0x10, "LinkedAlloc_Elem16 must be 16 bytes");

template<typename Elem, s64 MinGrow>
static __forceinline void LinkedAlloc_Grow(LinkedAlloc_List<Elem>* self)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((u16)nNewAlloc < nNewSize)
    {
        if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
        {
            --nNewAlloc;
        }
        else
        {
            if ((u16)nNewSize != nNewSize)
                return;
            while ((u16)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
}

template<typename Elem, s64 MinGrow>
static __forceinline u16 LinkedAlloc_AllocInternal(LinkedAlloc_List<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        LinkedAlloc_Iterator candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            LinkedAlloc_Grow<Elem, MinGrow>(self);

            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (overflow < 10)
                    ++overflow;
                return 0xFFFF;
            }
        }

        if (candidate.index == 0xFFFF)
        {
            if (invalid < 10)
                ++invalid;
            return 0xFFFF;
        }
        ++self->m_TotalElements;
        self->m_LastAlloc = candidate;
        elem = candidate.index;
    }
    else
    {
        elem = Elem::cacheFirst ? first : self->m_FirstFree;
        self->m_FirstFree = self->m_pMemory[elem].m_Next;
    }

    self->m_pMemory[elem].m_Next = elem;
    self->m_pMemory[elem].m_Previous = elem;
    return elem;
}

struct LinkedAlloc_Elem40
{
    using GrowthType = volatile s64;
    static constexpr bool cacheFirst = true;
    u64 m_Data[4];      // +0x00
    u16 m_Previous;  // +0x20
    u16 m_Next;      // +0x22
    u32 m_pad0c;     // +0x24
}; // sizeof = 0x28
static_assert(sizeof(LinkedAlloc_Elem40) == 0x28, "LinkedAlloc_Elem40 must be 40 bytes");

extern LinkedAlloc_List<LinkedAlloc_Elem16> g_list_1417314F0;
extern int g_overflow_1696A9B58;
extern int g_invalid_1696A9C3C;

// @decomp va=0x140224080 symbol=UtlLinkedList16_AllocGlobal_1417314F0 status=cleaned name=UtlLinkedList16_AllocGlobal_1417314F0 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 UtlLinkedList16_AllocGlobal_1417314F0()
{
    return LinkedAlloc_AllocInternal<LinkedAlloc_Elem16, 2>(&g_list_1417314F0, g_overflow_1696A9B58, g_invalid_1696A9C3C);
}

extern LinkedAlloc_List<LinkedAlloc_Elem40> g_list_14172DD30;
extern int g_overflow_1696A9B20;
extern int g_invalid_1696A9B24;

// @decomp va=0x1401e0430 symbol=UtlLinkedList40_AllocGlobal_14172DD30 status=cleaned name=UtlLinkedList40_AllocGlobal_14172DD30 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 UtlLinkedList40_AllocGlobal_14172DD30()
{
    return LinkedAlloc_AllocInternal<LinkedAlloc_Elem40, 1>(&g_list_14172DD30, g_overflow_1696A9B20, g_invalid_1696A9B24);
}
