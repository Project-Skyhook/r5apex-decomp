// Source Engine filesystem: Zip_InsertEntry implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Entry
{
    u16 name;
    u16 reserved;
    u32 size;
    void* data;
    u8 pad[0x20];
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
extern "C" Node* TreeLinks_140392C90(Tree*, int);

extern "C" int NewNode_140392AB0(Tree*);
extern "C" void Rebalance_1403931E0(Tree*, int);
extern "C" void CopyEntry_14038F480(Entry*, const Entry*);
}

// @decomp va=0x140392750 symbol=Zip_InsertEntry_140392750 status=cleaned name=Zip_InsertEntry subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int Zip_InsertEntry_140392750(Tree* tree, const Entry* entry)
{
    int parent = -1;
    int index = tree->root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->less(entry, &tree->nodes[index].entry))
        {
            index = TreeLinks_140392C90(tree, index)->left;
            left = true;
        }
        else
        {
            index = TreeLinks_140392C90(tree, index)->right;
            left = false;
        }
    }
    index = NewNode_140392AB0(tree);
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
    Rebalance_1403931E0(tree, index);
    ++tree->count;
    CopyEntry_14038F480(&tree->nodes[index].entry, entry);
    return index;
}
