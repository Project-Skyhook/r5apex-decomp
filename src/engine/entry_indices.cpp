#include "tier0/memalloc.h"
#include "tier0/pointer_bits.h"
#include <string.h>

#include "tier1/utl_tree_ops.h"

namespace
{
using Node = UtlTree::RBNode<u16, 24>;
struct Tree
{
    bool (*less)(const void*, const void*);
    Node* m_pElements;
    ptrdiff_t m_nNumAllocated, m_nGrowSize;
    u16 m_Root, m_NumElements, m_FirstFree, m_LastAlloc;
};
static_assert(offsetof(Tree, m_Root) == 0x20, "Tree root offset");

extern "C" Node* RBTree16_Links24_C(Tree*, u16);

struct EntryList
{
    void* data;
    ptrdiff_t capacity, grow;
    int count;
};
template<class T, class N>
static FORCEINLINE void Purge(T*& items, N& capacity, ptrdiff_t grow)
{
    if (grow < 0)
        return;
    if (items)
    {
        MemAlloc_Get()->FreeImpl(items);
        items = nullptr;
    }
    capacity = 0;
}

template <typename Index>
static FORCEINLINE void WriteRightLink(size_t offset, Index head, Node* slots)
{
    reinterpret_cast<Node*>(reinterpret_cast<byte*>(slots) + offset * sizeof(Index))->m_Right = head;
}

template <typename Index, bool Last>
FORCEINLINE void WriteLeftLink(Node* slots, size_t offset, Index head)
{
    if (Last)
    {
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(slots), offset * sizeof(Index), &address);
        reinterpret_cast<Node*>(address)->m_Left = head;
    }
    else
        reinterpret_cast<Node*>(reinterpret_cast<byte*>(slots) + offset * sizeof(Index))->m_Left = head;
}

template <typename Index>
FORCEINLINE void WriteLastRightLink(size_t offset, Index head, Node* slots)
{
    reinterpret_cast<Node*>(reinterpret_cast<byte*>(PointerOps::ThroughSimd(slots)) + offset * sizeof(Index))->m_Right = head;
}

template<typename Index, typename Count, size_t Size,
    UtlTree::RBNode<Index, Size>* (*Links)(Tree*, Index),
    typename NextIndex = Index, bool Last = false>
static FORCEINLINE void RemoveIndexNodes(Tree* tree)
{
    constexpr Index invalid = static_cast<Index>(-1);
    if (tree->m_LastAlloc == invalid)
        return;

    Index index = 0;
    index = static_cast<Count>(index) >= static_cast<Count>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        if (static_cast<Count>(index) < static_cast<Count>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && Links(tree, index)->m_Left != index)
        {
            // The left and right links occupy the first two index slots of each node.
            static_assert(Size % sizeof(Index) == 0, "Node stride must be a multiple of the index size");
            const size_t offset = index * (Size / sizeof(Index));
            if (Last)
                WriteLastRightLink<Index>(offset, tree->m_FirstFree, tree->m_pElements);
            else
                WriteRightLink<Index>(offset, tree->m_FirstFree, tree->m_pElements);
            WriteLeftLink<Index, Last>(tree->m_pElements, offset, index);
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        Index candidate = index + 1;
        if (sizeof(Index) == 2)
        {
            NextIndex next = static_cast<NextIndex>(invalid);
            if (static_cast<Count>(candidate) < static_cast<Count>(tree->m_nNumAllocated))
                next = candidate;
            index = next;
        }
        else
            index = static_cast<Count>(candidate) < static_cast<Count>(tree->m_nNumAllocated) ? candidate : invalid;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}

template <bool Last = false>
static FORCEINLINE void Destroy(Tree& tree)
{
    RemoveIndexNodes<u16, u16, 24, RBTree16_Links24_C, u16, Last>(&tree);
    tree.m_FirstFree = 0xffff;
    Purge(tree.m_pElements, tree.m_nNumAllocated, tree.m_nGrowSize);
    tree.m_LastAlloc = 0xffff;
    Purge(tree.m_pElements, tree.m_nNumAllocated, tree.m_nGrowSize);
}
}
extern "C" EntryList g_Entries_141746E08;
extern "C" Tree g_Index_141746DD8;
extern "C" Tree g_Index_141746DA8;
extern "C" Tree g_Index_141746D78;

// @decomp va=0x1402a6e80 symbol=DestroyEntryIndices status=cleaned name=DestroyEntryIndices subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyEntryIndices()
{
    EntryList& list = g_Entries_141746E08;
    list.count = 0;
    Purge(list.data, list.capacity, list.grow);
    Purge(list.data, list.capacity, list.grow);
    Destroy(g_Index_141746DD8);
    Destroy(g_Index_141746DA8);
    Destroy<true>(g_Index_141746D78);
}
