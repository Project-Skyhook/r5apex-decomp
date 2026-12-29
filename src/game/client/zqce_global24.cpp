#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine global CUtlLinkedList<T, unsigned short>::AllocInternal
// ---------------------------------------------------------------------------

struct ClientLinkedAlloc_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern ClientLinkedAlloc_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" ClientLinkedAlloc_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct ClientLinkedAlloc_Iterator
{
    u16 index;

    ClientLinkedAlloc_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct ClientLinkedAlloc_List
{
    Elem* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    typename Elem::GrowthType m_nGrowSize;        // +0x10
    u16 m_Head;             // +0x18
    u16 m_Tail;             // +0x1a
    u16 m_FirstFree;        // +0x1c
    u16 m_ElementCount;     // +0x1e
    u16 m_TotalElements;    // +0x20
    ClientLinkedAlloc_Iterator m_LastAlloc;     // +0x22
    u8 pad_24[4];
    Elem* m_pElements;      // +0x28

    FORCEINLINE bool valid(const ClientLinkedAlloc_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE ClientLinkedAlloc_Iterator next(const ClientLinkedAlloc_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? ClientLinkedAlloc_Iterator(idx) : ClientLinkedAlloc_Iterator(0xffff);
    }

    FORCEINLINE ClientLinkedAlloc_Iterator first() const
    {
        return !valid(0) ? ClientLinkedAlloc_Iterator(0xffff) : ClientLinkedAlloc_Iterator(0);
    }
};

struct ClientLinkedAlloc_Elem24
{
    using GrowthType = s64;
    static constexpr bool cacheFirst = false;
    u64 m_Data[2];
    u16 m_Previous;
    u16 m_Next;
    u32 m_pad;
};
static_assert(sizeof(ClientLinkedAlloc_Elem24) == 24, "List record size");

template<typename Elem, s64 MinGrow>
static __forceinline void ClientLinkedAlloc_Grow(ClientLinkedAlloc_List<Elem>* self)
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
static __forceinline u16 ClientLinkedAlloc_AllocInternal(ClientLinkedAlloc_List<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        ClientLinkedAlloc_Iterator candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            ClientLinkedAlloc_Grow<Elem, MinGrow>(self);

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

extern ClientLinkedAlloc_List<ClientLinkedAlloc_Elem24> g_list_1422CDE10;
extern int g_overflow_1696DE498;
extern int g_invalid_1696DDA60;

// @decomp va=0x14070ea00 symbol=UtlLinkedList24_AllocGlobal_1422CDE10 status=cleaned name=UtlLinkedList24_AllocGlobal_1422CDE10 subsys=client_entities
extern "C" DECOMP_NOINLINE u16 UtlLinkedList24_AllocGlobal_1422CDE10()
{
    return ClientLinkedAlloc_AllocInternal<ClientLinkedAlloc_Elem24, 2>(&g_list_1422CDE10, g_overflow_1696DE498, g_invalid_1696DDA60);
}
