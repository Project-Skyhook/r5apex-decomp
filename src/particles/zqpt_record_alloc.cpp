// Particles: allocates and initializes a index tree slot, growing pool storage when empty.
#include "tier0/platform.h"

namespace ParticleRecordTree
{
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
    u16 index;

    Tree_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct NodeTree
{
    void* compare;
    Elem* m_pMemory;
    s64 m_nAllocationCount;
    volatile s64 m_nGrowSize;
    u16 root;
    u16 count;
    u16 m_FirstFree;
    Tree_Iterator m_LastAlloc;
    Elem* m_pElements;

};

struct Node
{
    u16 left;
    u16 right;
    u8 reserved[12];
    u64 data[2];
    u64 flags;
    u32 count;
};

template<typename Elem, s64 MinGrow>
static __forceinline void Tree_Grow(NodeTree<Elem>* self)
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


extern NodeTree<Node> g_Tree_1427BF0D0;

}
using namespace ParticleRecordTree;

// @decomp va=0x140f40360 symbol=AllocTreeNode_140F40360 status=cleaned name=AllocTreeNode subsys=particles
extern "C" DECOMP_NOINLINE u16 AllocTreeNode_140F40360()
{
    auto self = &g_Tree_1427BF0D0;
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        auto next = [](u16 limit, u16 index) -> Tree_Iterator {
            if (index < limit)
            {
                ++index;
                return index < limit ? Tree_Iterator(index) : Tree_Iterator(0xffff);
            }
            return u16(0) < limit ? Tree_Iterator(0) : Tree_Iterator(0xffff);
        };
        Tree_Iterator candidate = next(u16(self->m_nAllocationCount), self->m_LastAlloc.index);
        if (candidate.index >= u16(self->m_nAllocationCount))
        {
            Tree_Grow<Node, 1>(self);
            candidate = next(u16(self->m_nAllocationCount), self->m_LastAlloc.index);
        }
        elem = candidate.index;
        self->m_LastAlloc = candidate;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].right;
    }
    size_t index = size_t(elem) * sizeof(Node);
    size_t storage = reinterpret_cast<size_t>(self->m_pMemory);
    *reinterpret_cast<u64*>((index + 32) + storage) = 1;
    *reinterpret_cast<u64*>((index + 16) + storage) = 0;
    *reinterpret_cast<u64*>((index + 24) + storage) = 0;
    *reinterpret_cast<u32*>((index + 40) + storage) = 0;
    self->m_pElements = self->m_pMemory;
    return elem;
}
