#include "tier1/utl_tree_ops.h"
#include <string.h>

namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 48>;
using Node = UtlTree::RBNode<u16, 48>;

struct Value
{
    const char* text;
    s64 capacity;
    s64 growth;
    s64 length;
    void* payload;
};

extern "C" void CUtlString_SetDirect(Value*, const char*, size_t);
extern "C" Node* TreeLinks_140A25410(Tree*, u16);
extern "C" u16 AllocateTreeRecord_140A25220(Tree*);
extern "C" void Tree_InsertRebalanceShort_140A25B50(Tree*, u16);
extern "C" const char g_EmptyString_141324120[];
}

// @decomp va=0x140a24c90 size=354 symbol=InsertTreeString_140A24C90 status=cleaned name=sub_140a24c90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u16 InsertTreeString_140A24C90(Tree* tree, const Value* key)
{
    u16 index = tree->m_Root;
    u16 parent = 0xffffu;
    bool left = false;
    while (index != 0xffffu)
    {
        parent = index;
        bool less = tree->m_LessFunc(key, tree->m_pElements[index].m_pad);
        auto* links = TreeLinks_140A25410(tree, index);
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

    u16 inserted = AllocateTreeRecord_140A25220(tree);
    auto& node = tree->m_pElements[inserted];
    node.m_Parent = parent;
    node.m_Left = 0xffffu;
    node.m_Right = 0xffffu;
    node.m_Tag = 0;
    if (parent != 0xffffu)
    {
        if (left)
            tree->m_pElements[parent].m_Left = inserted;
        else
            tree->m_pElements[parent].m_Right = inserted;
    }
    else
        tree->m_Root = inserted;

    Tree_InsertRebalanceShort_140A25B50(tree, inserted);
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
    size_t len = 0;
    if (text)
        len = strlen(text) + 1;
    CUtlString_SetDirect(value, text, len);
    value->payload = key->payload;
    return inserted;
}
