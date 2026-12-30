#include "tier1/utl_tree_ops.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 24>;
using Node = UtlTree::RBNode<u16, 24>;

struct Item
{
    void* key;
    void* value;
};
struct Registry
{
    byte pad[0x70];
    Tree active;
    byte gap[8];
    Tree pending;
};

extern "C" u16 FindIndex_140C7C610(Tree*, const Item&);
extern "C" void Tree_Unlink_140C8ECF0(Tree*, u16);
extern "C" Node* TreeLinks_140C8EFA0(Tree*, u16);
extern "C" void Tree_Unlink_140C8F050(Tree*, u16);

static FORCEINLINE void FreeNode(Tree* tree, u16 index)
{
    tree->m_pElements[index].m_Left = index;
    tree->m_pElements[index].m_Right = tree->m_FirstFree;
    --tree->m_NumElements;
    tree->m_FirstFree = index;
}

static FORCEINLINE u16 FindPending(Tree* tree, const Item& item)
{
    u16 i = tree->m_Root;
    while (i != 0xffff)
    {
        if (tree->m_LessFunc(&item, tree->m_pElements[i].m_pad))
            i = TreeLinks_140C8EFA0(tree, i)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[i].m_pad, &item))
            i = TreeLinks_140C8EFA0(tree, i)->m_Right;
        else
            break;
    }
    return i;
}
}

// @decomp va=0x140bd5460 symbol=RemoveRegistryEntry_140BD5460 status=cleaned name=RemoveRegistryEntry subsys=particles
extern "C" DECOMP_NOINLINE void RemoveRegistryEntry_140BD5460(Registry* self, void* key)
{
    Tree* activeTree = &self->active;
    Item item;
    item.key = key;
    u16 index = FindIndex_140C7C610(activeTree, item);
    if (index != 0xffff)
    {
        Tree_Unlink_140C8ECF0(activeTree, index);
        FreeNode(activeTree, index);
        return;
    }
    Tree* pendingTree = &self->pending;
    item.key = key;
    u16 pending = FindPending(pendingTree, item);
    if (pending != 0xffff)
    {
        Tree_Unlink_140C8F050(pendingTree, pending);
        FreeNode(pendingTree, pending);
    }
}
