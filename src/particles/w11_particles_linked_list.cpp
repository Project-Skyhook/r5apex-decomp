// Side A particles: linked list allocator and vector growth helper

#include "tier0/platform.h"

struct LinkedAlloc_IMemAlloc_W11
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

extern LinkedAlloc_IMemAlloc_W11* g_pMemAlloc_W11L;
extern "C" LinkedAlloc_IMemAlloc_W11* CreateGlobalMemAlloc_W11L(void);

struct LinkedAlloc_Iter_W11
{
    u16 index;
    LinkedAlloc_Iter_W11(u16 i) : index(i) {}
};

template<typename Elem>
struct LinkedAlloc_List_W11
{
    Elem* m_pMemory;
    s64 m_nAllocationCount;
    typename Elem::GrowthType m_nGrowSize;
    u16 m_Head;
    u16 m_Tail;
    u16 m_FirstFree;
    u16 m_ElementCount;
    u16 m_TotalElements;
    LinkedAlloc_Iter_W11 m_LastAlloc;
    u8 pad_24[4];
    Elem* m_pElements;

    FORCEINLINE bool valid(const LinkedAlloc_Iter_W11& i) const { return i.index < u16(m_nAllocationCount); }
    FORCEINLINE LinkedAlloc_Iter_W11 next(const LinkedAlloc_Iter_W11& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? LinkedAlloc_Iter_W11(idx) : LinkedAlloc_Iter_W11(0xffff);
    }
    FORCEINLINE LinkedAlloc_Iter_W11 first() const
    {
        return !valid(0) ? LinkedAlloc_Iter_W11(0xffff) : LinkedAlloc_Iter_W11(0);
    }
};

struct LinkedAlloc_Elem16_W11
{
    using GrowthType = s64;
    static constexpr bool cacheFirst = false;
    u64 m_Data;
    u16 m_Previous;
    u16 m_Next;
    u32 m_pad0c;
};

template<typename Elem, s64 MinGrow>
static __forceinline void LinkedAlloc_Grow_W11(LinkedAlloc_List_W11<Elem>* self)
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
        if (!g_pMemAlloc_W11L)
            g_pMemAlloc_W11L = CreateGlobalMemAlloc_W11L();
        self->m_pMemory = (Elem*)g_pMemAlloc_W11L->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_W11L)
            g_pMemAlloc_W11L = CreateGlobalMemAlloc_W11L();
        self->m_pMemory = (Elem*)g_pMemAlloc_W11L->Alloc(bytes);
    }
}

template<typename Elem, s64 MinGrow>
static __forceinline u16 LinkedAlloc_AllocInternal_W11(LinkedAlloc_List_W11<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        LinkedAlloc_Iter_W11 candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            LinkedAlloc_Grow_W11<Elem, MinGrow>(self);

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

extern LinkedAlloc_List_W11<LinkedAlloc_Elem16_W11> g_list_14236F1B0;
extern int g_overflow_W11L;
extern int g_invalid_W11L;

// @decomp va=0x140bcab80 symbol=UtlLinkedList16_AllocGlobal_140bcab80 status=cleaned name=sub_140bcab80 subsys=particles
extern "C" DECOMP_NOINLINE u16 UtlLinkedList16_AllocGlobal_140bcab80()
{
    return LinkedAlloc_AllocInternal_W11<LinkedAlloc_Elem16_W11, 2>(&g_list_14236F1B0, g_overflow_W11L, g_invalid_W11L);
}

static LinkedAlloc_IMemAlloc_W11* g_pMemAlloc_VecW11;

static FORCEINLINE LinkedAlloc_IMemAlloc_W11* GetMemAlloc_VecW11()
{
    if (!g_pMemAlloc_VecW11)
        g_pMemAlloc_VecW11 = CreateGlobalMemAlloc_W11L();
    return g_pMemAlloc_VecW11;
}

template <size_t ElemSize, s64 InitCount>
struct UtlMem_W11V
{
    u8* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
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
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)GetMemAlloc_VecW11()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)GetMemAlloc_VecW11()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize, s64 InitCount>
struct UtlVec_W11V
{
    UtlMem_W11V<ElemSize, InitCount> m_Memory;
    s32 m_Size;

    FORCEINLINE void AddMultipleToTail(s32 num)
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + num) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + num));
        m_Size += num;
    }
};

// @decomp va=0x140bca490 symbol=UtlVecAddMult_140bca490 status=cleaned name=sub_140bca490 subsys=particles
extern "C" DECOMP_NOINLINE void UtlVecAddMult_140bca490(UtlVec_W11V<32, 1>* self, s32 num)
{
    self->AddMultipleToTail(num);
}
