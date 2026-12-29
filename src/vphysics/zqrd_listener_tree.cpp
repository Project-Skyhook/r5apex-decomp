// VPhysics: inserts an entry into a 32-bit indexed physics listener red-black tree.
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
extern "C" Node* TreeLinks_14059ae70(Tree*, int);

extern "C" int NewNode_1401F88A0(Tree*);
extern "C" void Phys2_RB24InsertRebalance(Tree*, int);
}

// @decomp va=0x14059a880 symbol=InsertPhysicsTreeEntry_14059A880 status=cleaned name=InsertPhysicsTreeEntry subsys=physics
extern "C" DECOMP_NOINLINE int InsertPhysicsTreeEntry_14059A880(Tree* tree, const Entry* entry)
{
    int parent = -1;
    int index = tree->root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->less(entry, &tree->nodes[index].entry))
        {
            index = TreeLinks_14059ae70(tree, index)->left;
            left = true;
        }
        else
        {
            index = TreeLinks_14059ae70(tree, index)->right;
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
    Phys2_RB24InsertRebalance(tree, index);
    ++tree->count;
    tree->nodes[index].entry = *entry;
    return index;
}
