#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"
#include <string.h>

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 88>;
using Node = UtlTree::RBNode<int, 88>;
struct ImageEntry
{
    int id;
    void* bitmap;
    void* mask;
    void* resources[2];
    int width;
    int height;
    u64 reserved[2];
    const char* path;
};
static_assert(sizeof(ImageEntry) == sizeof(Node::m_pad), "Image record size");
struct Surface
{
    byte reserved[0x170];
    ImageEntry* current;
    Tree images;
};
extern "C" Node* GetTreeLinks_14052E050(Tree*, int);
extern "C" int NewTreeNode_14052DEA0(Tree*);
extern "C" void UtlTree_InsertRebalance_14052F510(Tree*, int);
}

// @decomp va=0x140513550 symbol=Win32Surface_FindImageEntry status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Win32Surface_FindImageEntry(Surface* self, int id)
{
    ImageEntry key = { id };

    Tree& tree = self->images;
    int index = tree.m_Root;

    while (index != -1)
    {
        if (tree.m_LessFunc(&key, tree.m_pElements[index].m_pad))
            index = GetTreeLinks_14052E050(&tree, index)->m_Left;
        else if (tree.m_LessFunc(tree.m_pElements[index].m_pad, &key))
            index = GetTreeLinks_14052E050(&tree, index)->m_Right;
        else
            break;
    }
    if (u32(index) < u32(tree.m_nNumAllocated) && index <= tree.m_LastAlloc &&
        GetTreeLinks_14052E050(&tree, index)->m_Left != index)
        return self->images.m_pElements[index].m_pad;
    return nullptr;
}

// @decomp va=0x140513650 symbol=Win32Surface_InsertImageEntry status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Win32Surface_InsertImageEntry(Surface* self, int id)
{
    ImageEntry key = { id };

    Tree& tree = self->images;
    int index = tree.m_Root;
    int parent = -1;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree.m_LessFunc(&key, tree.m_pElements[index].m_pad))
        {
            index = GetTreeLinks_14052E050(&tree, index)->m_Left;
            left = true;
        }
        else
        {
            index = GetTreeLinks_14052E050(&tree, index)->m_Right;
            left = false;
        }
    }

    int added = NewTreeNode_14052DEA0(&tree);

    Node& node = tree.m_pElements[added];
    node.m_Parent = parent;
    node.m_Left = -1;
    node.m_Right = -1;
    node.m_Tag = 0;
    if (parent != -1)
    {
        if (left)
            tree.m_pElements[parent].m_Left = added;
        else
            tree.m_pElements[parent].m_Right = added;
    }
    else
    {
        tree.m_Root = added;
    }
    UtlTree_InsertRebalance_14052F510(&tree, added);
    ++tree.m_NumElements;
    memcpy(tree.m_pElements[added].m_pad, &key, sizeof(key));
    return self->images.m_pElements[added].m_pad;
}
