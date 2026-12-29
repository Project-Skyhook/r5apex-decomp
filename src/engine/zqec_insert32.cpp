// Engine core: inserts an entry into a 32-bit indexed engine tree.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Entry
{
    void *data;
    int index;
};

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
extern "C" Node* TreeLinks_140226540(Tree*, int);

extern "C" int NewNode_1402262F0(Tree*);
extern "C" void Rebalance_140227E80(Tree*, int);
}

// @decomp va=0x140223970 symbol=EngineInsertEntry_140223970 status=cleaned name=EngineInsertEntry subsys=engine_core
extern "C" DECOMP_NOINLINE int EngineInsertEntry_140223970(Tree* tree, const Entry* entry)
{
    int parent = -1;
    int index = tree->root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->less(entry, &tree->nodes[index].entry))
        {
            index = TreeLinks_140226540(tree, index)->left;
            left = true;
        }
        else
        {
            index = TreeLinks_140226540(tree, index)->right;
            left = false;
        }
    }
    index = NewNode_1402262F0(tree);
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
    Rebalance_140227E80(tree, index);
    ++tree->count;
    Entry& dest = tree->nodes[index].entry;
    dest.data = entry->data;
    dest.index = entry->index;
    return index;
}
