// VGUI: allocates and initializes a index tree slot, growing pool storage when empty.
#include "tier0/platform.h"
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine CUtlRBTree node allocation
// ---------------------------------------------------------------------------

struct Tree_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern "C" Tree_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" Tree_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct Tree_Iterator
{
    int index;

    Tree_Iterator(int i) : index(i) {}
};

template<typename Elem>
struct SurfaceTree
{
    void* compare;
    Elem* m_pMemory;
    s64 m_nAllocationCount;
    volatile s64 m_nGrowSize;
    int root;
    int count;
    int m_FirstFree;
    Tree_Iterator m_LastAlloc;
    Elem* m_pElements;

    FORCEINLINE bool valid(const Tree_Iterator& i) const
    {
        return i.index < int(m_nAllocationCount);
    }

    FORCEINLINE Tree_Iterator next(const Tree_Iterator& i) const
    {
        int idx = i.index;
        ++idx;
        return valid(idx) ? Tree_Iterator(idx) : Tree_Iterator(-1);
    }

    FORCEINLINE Tree_Iterator first() const
    {
        return valid(0) ? Tree_Iterator(0) : Tree_Iterator(-1);
    }
};

struct SurfaceNode
{
    int left;
    int right;
    u8 data[24];
};

template<typename Elem, s64 MinGrow>
static __forceinline void Tree_Grow(SurfaceTree<Elem>* self, int& limit, int& last)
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
    if ((int)nNewAlloc < nNewSize)
    {
        if ((int)nNewAlloc == 0 && nNewSize <= -1)
        {
            --nNewAlloc;
        }
        else
        {
            if ((int)nNewSize != nNewSize)
                return;
            while ((int)nNewAlloc < nNewSize)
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
    limit = int(self->m_nAllocationCount);
    last = self->m_LastAlloc.index;
}


extern SurfaceTree<SurfaceNode> g_Tree_141F0B0D0;

// @decomp va=0x14053c050 symbol=AllocTreeNode_14053C050 status=cleaned name=AllocTreeNode subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int AllocTreeNode_14053C050()
{
    auto self = &g_Tree_141F0B0D0;
    int elem;
    int first = self->m_FirstFree;
    if (first == -1)
    {
        int last = self->m_LastAlloc.index;
        int limit = int(self->m_nAllocationCount);
        auto next = [=](int index, int limit) -> Tree_Iterator {
            if (u32(index) < u32(limit))
            {
                ++index;
                s64 value = -1;
                if (u32(index) < u32(limit)) value = index;
                return Tree_Iterator(int(value));
            }
            unsigned result = first;
            if (limit)
            {
                result = 0;
            }
            return Tree_Iterator(int(result));
        };
        Tree_Iterator candidate = next(last, limit);
        if (u32(candidate.index) >= u32(limit))
        {
            Tree_Grow<SurfaceNode, 1>(self, limit, last);
            candidate = next(last, limit);
        }
        elem = candidate.index;
        self->m_LastAlloc = candidate;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[int(elem)].right;
    }
    self->m_pElements = self->m_pMemory;
    return elem;
}
