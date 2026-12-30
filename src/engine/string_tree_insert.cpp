#include "tier1/utl_tree_ops.h"
#include <string.h>

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 48>;
using Node = UtlTree::RBNode<int, 48>;

struct Value
{
    const char* text;
    s64 capacity;
    s64 growth;
    s64 length;
};

extern "C" void CUtlString_SetDirect(Value*, const char*, size_t);
extern "C" Node* RBTree32_Links48_A(Tree*, int);
extern "C" int AllocateTreeRecord_14026B290(Tree*);
extern "C" void Tree_InsertRebalance_14026E3A0(Tree*, int);
extern "C" const char g_EmptyString_141324120[];
}

// @decomp va=0x140269840 symbol=InsertTreeString_140269840 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE int InsertTreeString_140269840(Tree* tree, const Value* key)
{
    int index = tree->m_Root;
    int parent = -1;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        bool less = tree->m_LessFunc(key, tree->m_pElements[index].m_pad);
        auto* links = RBTree32_Links48_A(tree, index);
        if (less)
        {
            index = links->m_Left;
            left = true;
        }
        else
        {
            index = links->m_Right;
            left = false;
        }
    }

    int inserted = AllocateTreeRecord_14026B290(tree);
    auto& node = tree->m_pElements[inserted];
    node.m_Parent = parent;
    node.m_Left = -1;
    node.m_Right = -1;
    node.m_Tag = 0;
    if (parent != -1)
    {
        if (left)
            tree->m_pElements[parent].m_Left = inserted;
        else
            tree->m_pElements[parent].m_Right = inserted;
    }
    else
        tree->m_Root = inserted;

    Tree_InsertRebalance_14026E3A0(tree, inserted);
    ++tree->m_NumElements;
    auto* value = reinterpret_cast<Value*>(tree->m_pElements[inserted].m_pad);
    value->text = nullptr;
    value->capacity = 0;
    value->growth = 0;
    value->length = 0;

    const char* text;
    if (!key->length)
        text = g_EmptyString_141324120;
    else
        text = key->text;
    size_t len = text ? strlen(text) + 1 : 0;
    CUtlString_SetDirect(value, text, len);
    return inserted;
}
