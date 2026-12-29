#include "tier0/platform.h"
#include <intrin.h>

namespace ParticleEntryTree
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
extern "C" Tree_IMemAlloc* CreateGlobalMemAlloc(void);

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

static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

struct Node
{
    u16 left;
    u16 right;
    u16 parent, color;
    int index;
    void* methods;
    u64 data[2];
    u64 flags;
    u32 count;
};

template<typename Elem, s64 MinGrow>
static __forceinline void Tree_Grow(NodeTree<Elem>* self, u16& limit, u16& last)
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
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
    limit = u16(self->m_nAllocationCount);
    last = self->m_LastAlloc.index;
}

extern "C" byte g_Methods_1414D9DF8[];
extern NodeTree<Node> g_Tree_14234C0B0;

}
using namespace ParticleEntryTree;

// @decomp va=0x140bca8b0 symbol=AllocTreeNode_140BCA8B0 status=cleaned name=AllocTreeNode subsys=particles
extern "C" DECOMP_NOINLINE u16 AllocTreeNode_140BCA8B0()
{
    auto self = &g_Tree_14234C0B0;
    u16 elem;
    int first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        u16 last = self->m_LastAlloc.index;
        u16 limit = u16(self->m_nAllocationCount);
        auto next = [](u16 index, u16 limit) -> Tree_Iterator {
            if (index < limit)
            {
                ++index;
                return index < limit ? Tree_Iterator(index) : Tree_Iterator(0xffff);
            }
            return u16(0) < limit ? Tree_Iterator(0) : Tree_Iterator(0xffff);
        };
        Tree_Iterator candidate = next(last, limit);
        if (candidate.index >= limit)
        {
            Tree_Grow<Node, 1>(self, limit, last);
            candidate = next(last, limit);
        }
        elem = candidate.index;
        self->m_LastAlloc = candidate;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pMemory[elem].right;
    }

    void* methods = g_Methods_1414D9DF8;
    size_t index = ByteOffset(size_t(elem) * sizeof(Node));
    size_t storage = reinterpret_cast<size_t>(self->m_pMemory);
    *reinterpret_cast<int*>(index + (storage + offsetof(Node, index))) = -1;
    *reinterpret_cast<u64*>(index + (storage + offsetof(Node, data[0]))) = 0;
    *reinterpret_cast<u64*>(index + (storage + offsetof(Node, data[1]))) = 0;
    *reinterpret_cast<u64*>(index + (storage + offsetof(Node, flags))) = 0;
    *reinterpret_cast<u32*>(index + (storage + offsetof(Node, count))) = 0;
    *reinterpret_cast<void**>(storage + (index + offsetof(Node, methods))) = methods;
    self->m_pElements = self->m_pMemory;
    return elem;
}

