// Source Engine engine: InsertCacheTreeEntry implementation.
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
extern "C" Node* TreeLinks_1401F8A50(Tree*, int);

extern "C" int NewNode_1401F88A0(Tree*);
extern "C" void Rebalance_1401F8AE0(Tree*, int);
}

// @decomp va=0x1401f87a0 symbol=InsertCacheTreeEntry_1401F87A0 status=cleaned name=InsertCacheTreeEntry subsys=engine_core
extern "C" DECOMP_NOINLINE int InsertCacheTreeEntry_1401F87A0(Tree* tree, const Entry* entry)
{
    int parent = -1;
    int index = tree->root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->less(entry, &tree->nodes[index].entry))
        {
            index = TreeLinks_1401F8A50(tree, index)->left;
            left = true;
        }
        else
        {
            index = TreeLinks_1401F8A50(tree, index)->right;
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
    Rebalance_1401F8AE0(tree, index);
    ++tree->count;
    tree->nodes[index].entry = *entry;
    return index;
}
