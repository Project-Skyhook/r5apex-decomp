// @decomp-flags /d2SSAOptimizer-
#include "tier1/utl_tree_ops.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CKeyBindingListenerMgr::RemoveListener.
// ---------------------------------------------------------------------------

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 56>;
using Links = UtlTree::RBNode<int, 56>;
struct ListenerList
{
    void** entries;
    s64 capacity, growth;
    int count;
};
struct KeyBindingListenerManager
{
    void** methods;
    ListenerList listeners[310];
    Tree namedBindings;
};

extern "C" Links* TreeLinks_1406BA860(Tree*, int);
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

FORCEINLINE int First(Tree* tree, int index)
{
    while (TreeLinks_1406BA860(tree, index)->m_Left != -1)
        index = TreeLinks_1406BA860(tree, index)->m_Left;
    return index;
}

FORCEINLINE int Next(Tree* tree, int index)
{
    int right = TreeLinks_1406BA860(tree, index)->m_Right;
    Links* current = TreeLinks_1406BA860(tree, index);
    if (right != -1)
        return First(tree, current->m_Right);

    int parent = current->m_Parent;
    while (TreeLinks_1406BA860(tree, TreeLinks_1406BA860(tree, index)->m_Parent)->m_Right == index)
    {
        index = parent;
        if (parent == -1)
            break;
        parent = TreeLinks_1406BA860(tree, index)->m_Parent;
    }
    return parent;
}

FORCEINLINE int Find(const ListenerList& list, const void* listener)
{
    for (int index = 0; index < list.count; ++index)
    {
        if (list.entries[index] == listener)
            return index;
    }
    return -1;
}

FORCEINLINE void RemoveOne(ListenerList& list, const void* listener)
{
    const int index = Find(list, listener);
    if (index != -1)
    {
        int count = list.count;
        const ptrdiff_t moved = count - index - 1;
        if (moved > 0)
        {
            MoveBytes_14119E100(list.entries + index, list.entries + (index + 1), moved * sizeof(void*));
            count = list.count;
        }
        list.count = count - 1;
    }
}
}

// @decomp va=0x1405c1350 symbol=RemoveKeyBindingListener_1405C1350 status=cleaned name=CKeyBindingListenerMgr::RemoveListener subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveKeyBindingListener_1405C1350(KeyBindingListenerManager* manager, const void* listener)
{
    ListenerList* list = manager->listeners;
    for (size_t remaining = 310; remaining; --remaining, ++list)
        RemoveOne(*list, listener);

    Tree* tree = &manager->namedBindings;
    for (int index = First(tree, tree->m_Root); index != -1; index = Next(tree, index))
    {
        Links& node = manager->namedBindings.m_pElements[index];
        auto* namedListeners = reinterpret_cast<ListenerList*>(node.m_pad + 8);
        RemoveOne(*namedListeners, listener);
    }
}
