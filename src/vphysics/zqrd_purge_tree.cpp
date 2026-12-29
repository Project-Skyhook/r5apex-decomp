// @decomp-remove-flags /GT
// @decomp-flags /GA
#include <intrin.h>
#include "tier1/utl_tree_ops.h"

namespace PhysicsTreeStorage
{
using namespace UtlTree;
using Tree = CUtlRBTree<u16, 24>;

struct Allocator
{
    void (**vtable)(Allocator*, void*);
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Storage
{
    void* data;
    size_t capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize < 0)
            return;
        if (data)
        {
            auto* allocator = g_Allocator_14D40B538;
            void* ptr = data;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                ptr = data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable[5](allocator, ptr);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct Sentinel
{
    u16 left, right, parent, color;

    Sentinel()
    {
        _ReadWriteBarrier();
        left = 0xffff;
        right = 0xffff;
        parent = 0xffff;
        color = 1;
    }
};

static FORCEINLINE RBNode<u16, 24>* Links(Tree* tree, u16 index)
{
    static Sentinel invalid;
    if (index != 0xffff)
        return &tree->m_pElements[index];
    return reinterpret_cast<RBNode<u16, 24>*>(&invalid);
}

inline void RemoveAllNodes(Tree* tree)
{
    constexpr u16 invalid = static_cast<u16>(-1);
    if (tree->m_LastAlloc == invalid)
        return;

    u16 index = 0;
    index = index >= static_cast<u16>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        unsigned current = index;
        if (index < static_cast<u16>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && Links(tree, index)->m_Left != index)
        {
            tree->m_pElements[current].m_Right = tree->m_FirstFree;
            tree->m_pElements[current].m_Left = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        u16 candidate = index + 1;
        u16 next = invalid;
        if (candidate < static_cast<u16>(tree->m_nNumAllocated))
            next = candidate;
        index = next;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}
}
using namespace PhysicsTreeStorage;

// @decomp va=0x1405a03d0 symbol=Physics_PurgeTree_1405A03D0 status=cleaned name=Physics_PurgeTree subsys=physics
extern "C" __declspec(noinline) void Physics_PurgeTree_1405A03D0(Tree* tree)
{
    RemoveAllNodes(tree);
    tree->m_FirstFree = 0xffff;
    auto* storage = reinterpret_cast<Storage*>(&tree->m_pElements);
    storage->Purge();
    tree->m_LastAlloc = 0xffff;
}
