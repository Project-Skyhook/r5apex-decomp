#include "tier1/utl_tree_ops.h"
#include <string.h>

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 32>;
using Node = UtlTree::RBNode<int, 32>;
struct Localize
{
    byte pad[0x48];
    Tree tokens;
    byte state[0x68];
    Tree lookup;
    byte reserved[0x8a];
    bool active;
};
struct Key
{
    int index;
    const wchar_t* value;
};
extern "C" void TreeRemoveAll_1403A6B50(Tree*);
extern "C" int NewTreeNode_1402262F0(Tree*);
extern "C" Node* TreeLinks_1403A6F60(Tree*, int);
extern "C" void CUtlRBTree32_20_InsertRebalance_LocA(Tree*, int);
extern "C" Localize* g_Localize_14C199FB0;

static FORCEINLINE void Insert(Tree* tree, const Key& key)
{
    int parent = -1;
    bool left = false;
    int i = tree->m_Root;
    while (i != -1)
    {
        parent = i;
        if (tree->m_LessFunc(&key, tree->m_pElements[i].m_pad))
        {
            i = TreeLinks_1403A6F60(tree, i)->m_Left;
            left = true;
        }
        else
        {
            i = TreeLinks_1403A6F60(tree, i)->m_Right;
            left = false;
        }
    }
    int index = NewTreeNode_1402262F0(tree);
    i = index;
    Node& node = tree->m_pElements[index];
    node.m_Parent = parent;
    node.m_Left = node.m_Right = -1;
    node.m_Tag = 0;
    if (parent != -1)
    {
        if (left)
            tree->m_pElements[parent].m_Left = i;
        else
            tree->m_pElements[parent].m_Right = i;
    }
    else
        tree->m_Root = i;
    CUtlRBTree32_20_InsertRebalance_LocA(tree, i);
    ++tree->m_NumElements;
    memcpy(tree->m_pElements[i].m_pad, &key, sizeof(key));
}
}

// @decomp va=0x1403a5e60 symbol=BuildLookup_1403A5E60 status=cleaned name=CLocalize::vfunc_35 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void BuildLookup_1403A5E60(Localize* self)
{
    TreeRemoveAll_1403A6B50(&self->lookup);
    unsigned count = self->tokens.m_NumElements;
    g_Localize_14C199FB0 = self;
    for (unsigned i = 0; i < count; ++i)
    {
        Key key;
        key.index = *reinterpret_cast<int*>(self->tokens.m_pElements[i].m_pad);
        key.value = nullptr;
        Insert(&self->lookup, key);
    }
    self->active = true;
}
