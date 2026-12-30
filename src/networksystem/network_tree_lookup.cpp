#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 160>;
extern "C" UtlTree::RBNode<u16, 160>* Links_14033FDE0(Tree*, u16);
struct Entry
{
    u64 key;
    byte payload[144];
};
}

// @decomp va=0x14033f5e0 symbol=NetworkTree_FindKey status=cleaned subsys=network
extern "C" DECOMP_NOINLINE u16 NetworkTree_FindKey(Tree* tree, const u64& key)
{
    Entry item;
    item.key = key;
    u16 i = tree->m_Root;
    while (i != 0xffff)
    {
        if (tree->m_LessFunc(&item, tree->m_pElements[i].m_pad))
            i = Links_14033FDE0(tree, i)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[i].m_pad, &item))
            i = Links_14033FDE0(tree, i)->m_Right;
        else
            break;
    }
    return i;
}
