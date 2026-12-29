#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine global CUtlLinkedList<T, unsigned short>::AllocInternal
// ---------------------------------------------------------------------------

struct ClientList_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern ClientList_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" ClientList_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct ClientList_Iterator
{
    u16 index;

    ClientList_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct ClientLinkedList
{
    Elem* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    volatile s64 m_nGrowSize; // +0x10
    u16 m_Head;             // +0x18
    u16 m_Tail;             // +0x1a
    u16 m_FirstFree;        // +0x1c
    u16 m_ElementCount;     // +0x1e
    u16 m_TotalElements;    // +0x20
    ClientList_Iterator m_LastAlloc; // +0x22
    u8 pad_24[4];
    Elem* m_pElements;      // +0x28

    FORCEINLINE bool valid(const ClientList_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE ClientList_Iterator next(const ClientList_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? ClientList_Iterator(idx) : ClientList_Iterator(0xffff);
    }

    FORCEINLINE ClientList_Iterator first() const
    {
        return !valid(0) ? ClientList_Iterator(0xffff) : ClientList_Iterator(0);
    }
};

struct ClientList_Elem32
{
    u64 m_Data[3];      // +0x00
    u16 m_Previous;  // +0x18
    u16 m_Next;      // +0x1a
    u32 m_pad1c;     // +0x1c
}; // sizeof = 0x20
static_assert(sizeof(ClientList_Elem32) == 0x20, "ClientList_Elem32 must be 32 bytes");

template<typename Elem, s64 MinGrow>
static __forceinline void ClientList_Grow(ClientLinkedList<Elem>* self)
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
static __forceinline u16 ClientList_AllocInternal(ClientLinkedList<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        ClientList_Iterator candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            ClientList_Grow<Elem, MinGrow>(self);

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

extern ClientLinkedList<ClientList_Elem32> g_list_141F2F590;
extern int g_overflow_1696CE880;
extern int g_invalid_1696D32B8;

// @decomp va=0x1406b6a50 symbol=UtlLinkedList16_AllocGlobal_141F2F590 status=cleaned name=UtlLinkedList16_AllocGlobal subsys=client_entities
extern "C" DECOMP_NOINLINE u16 UtlLinkedList16_AllocGlobal_141F2F590()
{
    return ClientList_AllocInternal<ClientList_Elem32, 1>(&g_list_141F2F590, g_overflow_1696CE880, g_invalid_1696D32B8);
}
