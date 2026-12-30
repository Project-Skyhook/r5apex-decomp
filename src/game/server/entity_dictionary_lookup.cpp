#include "tier1/utl_tree_ops.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 24>;
using Node = UtlTree::RBNode<u16, 24>;
struct Entry
{
    void* key;
    int value;
};
struct Dictionary
{
    Tree* tree;
};
extern "C" Node* NodeAt_1401B5460(Tree*, u16);
constexpr u16 invalid = 0xffff;

static FORCEINLINE u16 Find(Tree* tree, void* key)
{
    Entry entry;
    entry.key = key;
    u16 i = tree->m_Root;
    while (i != invalid)
    {
        if (tree->m_LessFunc(&entry, tree->m_pElements[i].m_pad))
            i = NodeAt_1401B5460(tree, i)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[i].m_pad, &entry))
            i = NodeAt_1401B5460(tree, i)->m_Right;
        else
            break;
    }
    return i;
}
}

// @decomp va=0x140c95e10 size=256 symbol=EntityDictionary_FindValue_140C95E10 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int EntityDictionary_FindValue_140C95E10(Dictionary* self, void* key)
{
    u16 i = key ? Find(self->tree, key) : invalid;
    Tree* tree = self->tree;
    if (i >= u16(tree->m_nNumAllocated) || i > tree->m_LastAlloc || NodeAt_1401B5460(tree, i)->m_Left == i)
        return -1;
    return reinterpret_cast<const Entry*>(self->tree->m_pElements[i].m_pad)->value;
}
