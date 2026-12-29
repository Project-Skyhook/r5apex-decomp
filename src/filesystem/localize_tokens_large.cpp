// Source Engine filesystem/localize: token index lookup and sequential iterator access.
#include "tier1/utl_tree_ops.h"

namespace
{
using Tree = UtlTree::CUtlRBTree<u32, 32>;
using Node = UtlTree::RBNode<u32, 32>;
constexpr u32 Invalid = ~u32(0);

struct Localize
{
    byte pad[0x48];
    Tree tokens;
};

struct Token
{
    const char* name;
    u16 file;
    u32 value;
};

extern "C" Node* TreeLinks_1403A6D90(Tree*, u32);
}

// @decomp va=0x1403a57c0 symbol=Localize_FindIndex_1403A57C0 status=cleaned name=CLocalize::FindIndex subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 Localize_FindIndex_1403A57C0(Localize* self, const char* name)
{
    if (!name)
        return Invalid;

    if (*name == '#')
        ++name;
    Token key;
    key.file = 0xFFFF;
    key.name = name;
    key.value = Invalid;

    Tree* tree = &self->tokens;
    u32 i = tree->m_Root;
    while (i != Invalid)
    {
        if (tree->m_LessFunc(&key, tree->m_pElements[i].m_pad))
            i = TreeLinks_1403A6D90(tree, i)->m_Left;
        else if (tree->m_LessFunc(tree->m_pElements[i].m_pad, &key))
            i = TreeLinks_1403A6D90(tree, i)->m_Right;
        else
            break;
    }
    return i;
}

// @decomp va=0x1403a5cd0 symbol=Localize_GetNextStringIndex_1403A5CD0 status=cleaned name=CLocalize::GetNextStringIndex subsys=files_and_rpak
extern "C" DECOMP_NOINLINE u32 Localize_GetNextStringIndex_1403A5CD0(Localize* self, u32 i)
{
    Tree* tree = &self->tokens;
    u32 next;
    if (TreeLinks_1403A6D90(tree, i)->m_Right != Invalid)
    {
        next = TreeLinks_1403A6D90(tree, i)->m_Right;
        while (TreeLinks_1403A6D90(tree, next)->m_Left != Invalid)
            next = TreeLinks_1403A6D90(tree, next)->m_Left;
    }
    else
    {
        next = TreeLinks_1403A6D90(tree, i)->m_Parent;
        while (TreeLinks_1403A6D90(tree, TreeLinks_1403A6D90(tree, i)->m_Parent)->m_Right == i)
        {
            i = next;
            if (i == Invalid)
                break;
            next = TreeLinks_1403A6D90(tree, i)->m_Parent;
        }
    }
    return next == Invalid ? Invalid : next;
}
