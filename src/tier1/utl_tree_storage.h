#pragma once
#include "tier0/memalloc.h"
#include "tier1/utl_tree_ops.h"

namespace UtlTree
{
template<typename Index>
struct TreeIterator
{
    Index index;
    TreeIterator(Index i) : index(i) {}
};

// Tree pools store the capacity at native width but use compact node indices.
template<typename Index, typename Node>
struct TreeStorage
{
    bool (*m_LessFunc)(const void*, const void*);
    Node* m_pElements;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    Index m_Root;
    Index m_NumElements;
    Index m_FirstFree;
    TreeIterator<Index> m_LastAlloc;
    Node* m_pCachedElements;
};

template<typename Index, typename Node>
static FORCEINLINE void GrowTree(TreeStorage<Index, Node>* self, Index& limit, Index& last)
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
            nNewAlloc = (31 + sizeof(Node)) / sizeof(Node);
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if (static_cast<Index>(nNewAlloc) < nNewSize)
    {
        if (static_cast<Index>(nNewAlloc) == 0 && nNewSize <= static_cast<Index>(-1))
        {
            --nNewAlloc;
        }
        else
        {
            if (static_cast<Index>(nNewSize) != nNewSize)
                return;
            while (static_cast<Index>(nNewAlloc) < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pElements)
    {
        self->m_pElements = static_cast<Node*>(MemAlloc_Get()->ReallocImpl(
            self->m_pElements, size_t(self->m_nAllocationCount) * sizeof(Node)));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Node);
        self->m_pElements = static_cast<Node*>(MemAlloc_Get()->AllocImpl(bytes));
    }
    limit = static_cast<Index>(self->m_nAllocationCount);
    last = self->m_LastAlloc.index;
}
} // namespace UtlTree
