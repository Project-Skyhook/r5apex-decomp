// Source Engine filesystem: purges nodes from uint32/uint64-indexed red-black trees.
#include "tier1/utl_tree_ops.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*free)(Allocator*, void*);
    }* ops;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

template<class Index, size_t Size>
struct Tree
{
    void* less;
    UtlTree::RBNode<Index, Size>* nodes;
    u64 capacity;
    s64 growSize;
    Index root, count, firstFree, lastAlloc;
};

template<class Index, size_t Size,
    UtlTree::RBNode<Index, Size>* (*Links)(Tree<Index, Size>*, Index)>
static FORCEINLINE void Purge(Tree<Index, Size>* tree)
{
    constexpr Index invalid = ~Index(0);
    if (tree->lastAlloc != invalid)
    {
        Index index = 0;
        index = index >= static_cast<Index>(tree->capacity) ? invalid : index;
        while (index != invalid)
        {
            if (index < static_cast<Index>(tree->capacity) && index <= tree->lastAlloc &&
                Links(tree, index)->m_Left != index)
            {
                const size_t offset = index * (Size / sizeof(Index));
                reinterpret_cast<Index*>(tree->nodes)[offset + 1] = tree->firstFree;
                reinterpret_cast<Index*>(tree->nodes)[offset] = index;
                tree->firstFree = index;
            }

            if (index == tree->lastAlloc)
                break;
            Index next = index + 1;
            index = next < static_cast<Index>(tree->capacity) ? next : invalid;
        }
        tree->root = invalid;
        tree->count = 0;
    }

    tree->firstFree = invalid;
    _ReadWriteBarrier();
    if (tree->growSize >= 0)
    {
        if (tree->nodes)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            auto* storage = tree->nodes;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                storage = tree->nodes;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->ops->free(allocator, storage);
            tree->nodes = nullptr;
        }
        tree->capacity = 0;
    }
    tree->lastAlloc = invalid;
}

extern "C" UtlTree::RBNode<u32, 32>* TreeLinks_1403A6D90(Tree<u32, 32>*, u32);
extern "C" UtlTree::RBNode<u64, 48>* TreeLinks_1403631E0(Tree<u64, 48>*, u64);
}

// @decomp va=0x1403629a0 symbol=TreePurge_1403629A0 status=cleaned name=TreePurge subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void TreePurge_1403629A0(Tree<u64, 48>* tree)
{
    Purge<u64, 48, TreeLinks_1403631E0>(tree);
}

// @decomp va=0x1403a6990 symbol=TreePurge_1403A6990 status=cleaned name=TreePurge subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void TreePurge_1403A6990(Tree<u32, 32>* tree)
{
    Purge<u32, 32, TreeLinks_1403A6D90>(tree);
}
