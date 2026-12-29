#include "tier0/platform.h"
namespace VGuiListAllocation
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

extern "C" IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

// ---------------------------------------------------------------------------
// CUtlLinkedList<Elem10> node allocation
// ---------------------------------------------------------------------------
struct LinkedIter
{
    u16 index;
    LinkedIter(u16 i) : index(i) {}
};

struct LinkedElem10
{
    u16 m_Data[3];
    u16 m_Previous;
    u16 m_Next;
};
static_assert(sizeof(LinkedElem10) == 10, "elem10");

struct LinkedList10
{
    LinkedElem10* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    u16 m_Head;
    u16 m_Tail;
    u16 m_FirstFree;
    u16 m_ElementCount;
    u16 m_TotalElements;
    LinkedIter m_LastAlloc;
    u8 pad_24[4];
    LinkedElem10* m_pElements;

    FORCEINLINE bool valid(const LinkedIter& i) const { return i.index < u16(m_nAllocationCount); }
    FORCEINLINE LinkedIter next(const LinkedIter& i) const { u16 idx = i.index + 1; return valid(idx) ? LinkedIter(idx) : LinkedIter(0xffff); }
    FORCEINLINE LinkedIter first() const { return valid(0) ? LinkedIter(0) : LinkedIter(0xffff); }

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
                nNewAlloc = (31 + sizeof(LinkedElem10)) / sizeof(LinkedElem10);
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
            m_pMemory = (LinkedElem10*)GetMemAlloc()->Realloc(m_pMemory, (size_t)m_nAllocationCount * sizeof(LinkedElem10));
        else
        {
            size_t bytes = (size_t)nNewAlloc * sizeof(LinkedElem10);
            m_pMemory = (LinkedElem10*)GetMemAlloc()->Alloc(bytes);
        }
    }
};
static FORCEINLINE u16 LinkedListAllocImpl(LinkedList10* __restrict self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        LinkedIter candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            self->Grow();
            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (overflow < 10) ++overflow;
                return 0xFFFF;
            }
        }
        if (candidate.index == 0xFFFF)
        {
            if (invalid < 10) ++invalid;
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
extern "C" int g_ListGrowFailures_1696CC5EC, g_ListIndexFailures_1696CC5CC;
} // namespace VGuiListAllocation
using namespace VGuiListAllocation;
// @decomp va=0x1404820f0 symbol=LinkedList10_AllocNode_1404820F0 status=cleaned name=CUtlLinkedList<Elem10>::AllocNode_C subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 LinkedList10_AllocNode_1404820F0(LinkedList10* __restrict self)
{
    return LinkedListAllocImpl(self, g_ListGrowFailures_1696CC5EC, g_ListIndexFailures_1696CC5CC);
}
