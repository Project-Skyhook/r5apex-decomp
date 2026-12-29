// VGui: inserts an entry into a 32-bit indexed panel red-black tree.
#include "tier0/platform.h"

namespace
{
using Entry = void*;

struct Node
{
    int left, right, parent, tag;
    Entry entry;
};
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    int root, count, freeHead, last;
};
extern "C" Node* RBTree_Links32_1404966d0(Tree*, int);

extern "C" int NewNode_1401F88A0(Tree*);
extern "C" void UtlTree_InsertRebalance_140496760(Tree*, int);
}

// @decomp va=0x1404964a0 symbol=InsertPanelTreeEntry_1404964A0 status=cleaned name=InsertPanelTreeEntry subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int InsertPanelTreeEntry_1404964A0(Tree* tree, const Entry* entry)
{
    int parent = -1;
    int index = tree->root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->less(entry, &tree->nodes[index].entry))
        {
            index = RBTree_Links32_1404966d0(tree, index)->left;
            left = true;
        }
        else
        {
            index = RBTree_Links32_1404966d0(tree, index)->right;
            left = false;
        }
    }
    index = NewNode_1401F88A0(tree);
    Node& node = tree->nodes[index];
    node.parent = parent;
    node.left = node.right = -1;
    node.tag = 0;
    if (parent != -1)
    {
        Node& branch = tree->nodes[parent];
        if (left)
            branch.left = index;
        else
            branch.right = index;
    }
    else
        tree->root = index;
    UtlTree_InsertRebalance_140496760(tree, index);
    ++tree->count;
    tree->nodes[index].entry = *entry;
    return index;
}
