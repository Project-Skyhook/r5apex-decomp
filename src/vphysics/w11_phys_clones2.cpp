// Side A vphysics: linked-list node allocation and cvar pointer list append helpers

#include "tier0/platform.h"

struct IMemAlloc_W11P2
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" IMemAlloc_W11P2* g_pMemAlloc;
extern "C" IMemAlloc_W11P2* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc_W11P2* GetAlloc_W11P2()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

struct LinkedIter_W11P2
{
    u16 index;
    LinkedIter_W11P2(u16 i) : index(i) {}
};

struct LinkedElem10_W11P2
{
    u16 m_Data[3];
    u16 m_Previous;
    u16 m_Next;
};
static_assert(sizeof(LinkedElem10_W11P2) == 10, "elem10");

struct LinkedList10_W11P2
{
    LinkedElem10_W11P2* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    u16 m_Head;
    u16 m_Tail;
    u16 m_FirstFree;
    u16 m_ElementCount;
    u16 m_TotalElements;
    LinkedIter_W11P2 m_LastAlloc;
    u8 pad_24[4];
    LinkedElem10_W11P2* m_pElements;

    FORCEINLINE bool valid(const LinkedIter_W11P2& i) const { return i.index < u16(m_nAllocationCount); }
    FORCEINLINE LinkedIter_W11P2 next(const LinkedIter_W11P2& i) const { u16 idx = i.index + 1; return valid(idx) ? LinkedIter_W11P2(idx) : LinkedIter_W11P2(0xffff); }
    FORCEINLINE LinkedIter_W11P2 first() const { return valid(0) ? LinkedIter_W11P2(0) : LinkedIter_W11P2(0xffff); }

    FORCEINLINE void Grow()
    {
        s64 nGrowSize = m_nGrowSize;
        if (nGrowSize < 0)
            return;
        s64 nNewAlloc = 0;
        s64 nNewSize = m_nAllocationCount + 1;
        if (nGrowSize)
        {
            s64 current = nNewSize - 1;
            nNewAlloc = current - current % nGrowSize + nGrowSize;
        }
        else
        {
            nNewAlloc = m_nAllocationCount;
            if (!nNewAlloc)
                nNewAlloc = (31 + sizeof(LinkedElem10_W11P2)) / sizeof(LinkedElem10_W11P2);
            while (nNewAlloc < nNewSize)
                nNewAlloc *= 2;
        }
        if ((u16)nNewAlloc < nNewSize)
        {
            if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
                --nNewAlloc;
            else
            {
                if ((u16)nNewSize != nNewSize)
                    return;
                while ((u16)nNewAlloc < nNewSize)
                    nNewAlloc = (nNewAlloc + nNewSize) / 2;
            }
        }
        m_nAllocationCount = nNewAlloc;
        if (m_pMemory)
            m_pMemory = (LinkedElem10_W11P2*)GetAlloc_W11P2()->Realloc(m_pMemory, (size_t)m_nAllocationCount * sizeof(LinkedElem10_W11P2));
        else
        {
            size_t bytes = (size_t)nNewAlloc * sizeof(LinkedElem10_W11P2);
            m_pMemory = (LinkedElem10_W11P2*)GetAlloc_W11P2()->Alloc(bytes);
        }
    }
};

extern "C" int g_overflow_W11P2;
extern "C" int g_invalid_W11P2;

// @decomp va=0x14058ed40 symbol=LinkedList10_AllocNode_58ed40 status=cleaned name=sub_14058ed40 subsys=physics
extern "C" DECOMP_NOINLINE u16 LinkedList10_AllocNode_58ed40(LinkedList10_W11P2* __restrict self)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        LinkedIter_W11P2 candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            self->Grow();
            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (g_overflow_W11P2 < 10)
                    ++g_overflow_W11P2;
                return 0xFFFF;
            }
        }
        if (candidate.index == 0xFFFF)
        {
            if (g_invalid_W11P2 < 10)
                ++g_invalid_W11P2;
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
