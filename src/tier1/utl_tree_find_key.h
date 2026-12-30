#pragma once

#include "tier1/utl_tree_ops.h"

namespace UtlTree
{
template <size_t NodeSize, class Key, class LinksFn>
static FORCEINLINE u16 FindByKey(CUtlRBTree<u16, NodeSize>* tree, const Key& key, LinksFn links)
{
    struct Entry
    {
        Key key;
        byte payload[NodeSize - 8 - sizeof(Key)];
    };
    static_assert(sizeof(Entry) == NodeSize - 8, "Tree value size");

    Entry item;
    item.key = key;
    u16 i = tree->m_Root;
    while (i != 0xffff)
    {
        if (tree->m_LessFunc(&item, tree->m_pElements[i].m_pad))
            i = links(tree, i)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[i].m_pad, &item))
            i = links(tree, i)->m_Right;
        else
            break;
    }
    return i;
}
}
