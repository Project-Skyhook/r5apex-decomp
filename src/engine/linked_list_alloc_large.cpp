// Source Engine: Global CUtlLinkedList<T, u16>::AllocInternal instantiations for 16-byte engine element pools.

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine global CUtlLinkedList<T, unsigned short>::AllocInternal
// ---------------------------------------------------------------------------

struct EngineList_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern EngineList_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" EngineList_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct EngineList_Iterator
{
    u16 index;

    EngineList_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct EngineLinkedList
{
    Elem* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    volatile s64 m_nGrowSize; // +0x10
    u16 m_Head;             // +0x18
    u16 m_Tail;             // +0x1a
    u16 m_FirstFree;        // +0x1c
    u16 m_ElementCount;     // +0x1e
    u16 m_TotalElements;    // +0x20
    EngineList_Iterator m_LastAlloc; // +0x22
    u8 pad_24[4];
    Elem* m_pElements;      // +0x28

    FORCEINLINE bool valid(const EngineList_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE EngineList_Iterator next(const EngineList_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? EngineList_Iterator(idx) : EngineList_Iterator(0xffff);
    }

    FORCEINLINE EngineList_Iterator first() const
    {
        return !valid(0) ? EngineList_Iterator(0xffff) : EngineList_Iterator(0);
    }
};

struct EngineList_Elem16
{
    u64 m_Data;      // +0x00
    u16 m_Previous;  // +0x08
    u16 m_Next;      // +0x0a
    u32 m_pad0c;     // +0x0c
}; // sizeof = 0x10
static_assert(sizeof(EngineList_Elem16) == 0x10, "EngineList_Elem16 must be 16 bytes");

template<typename Elem, s64 MinGrow>
static __forceinline void EngineList_Grow(EngineLinkedList<Elem>* self)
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
static __forceinline u16 EngineList_AllocInternal(EngineLinkedList<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        EngineList_Iterator candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            EngineList_Grow<Elem, MinGrow>(self);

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
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].m_Next;
    }

    self->m_pMemory[elem].m_Next = elem;
    self->m_pMemory[elem].m_Previous = elem;
    return elem;
}

extern EngineLinkedList<EngineList_Elem16> g_list_141730E50;
extern int g_overflow_1696A9B70;
extern int g_invalid_1696A9C04;

// @decomp va=0x140224990 symbol=UtlLinkedList16_AllocGlobal_141730E50 status=cleaned name=UtlLinkedList16_AllocGlobal_141730E50 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 UtlLinkedList16_AllocGlobal_141730E50()
{
    return EngineList_AllocInternal<EngineList_Elem16, 2>(&g_list_141730E50, g_overflow_1696A9B70, g_invalid_1696A9C04);
}

extern EngineLinkedList<EngineList_Elem16> g_list_141732E70;
extern int g_overflow_1696A9C20;
extern int g_invalid_1696A9C10;

// @decomp va=0x140224c40 symbol=UtlLinkedList16_AllocGlobal_141732E70 status=cleaned name=UtlLinkedList16_AllocGlobal_141732E70 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 UtlLinkedList16_AllocGlobal_141732E70()
{
    return EngineList_AllocInternal<EngineList_Elem16, 2>(&g_list_141732E70, g_overflow_1696A9C20, g_invalid_1696A9C10);
}

extern EngineLinkedList<EngineList_Elem16> g_list_141731F10;
extern int g_overflow_1696A9C28;
extern int g_invalid_1696A9C38;

// @decomp va=0x1402251f0 symbol=UtlLinkedList16_AllocGlobal_141731F10 status=cleaned name=UtlLinkedList16_AllocGlobal_141731F10 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 UtlLinkedList16_AllocGlobal_141731F10()
{
    return EngineList_AllocInternal<EngineList_Elem16, 2>(&g_list_141731F10, g_overflow_1696A9C28, g_invalid_1696A9C38);
}
