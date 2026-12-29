// Rendering: inserts a named entry into the material tree.
#include "tier0/platform.h"


namespace
{
struct Entry { const char* key; void* value; };
struct Node { u16 left, right, parent, color; Entry entry; };
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    long long grow;
    u16 root, count, free, last;
};
extern "C" Node* LookupEntry_1403E7710(Tree*, u16);
extern "C" u16 Allocate_1401B5280(Tree*);
extern "C" char* CopyString_1401B3310(const char*);
extern "C" void Tree_InsertRebalanceShort_1403E8290(Tree*, u16);
}

// @decomp va=0x1403e6a30 symbol=InsertTreeEntry_1403E6A30 status=cleaned name=InsertTreeEntry subsys=rendering
extern "C" DECOMP_NOINLINE u16 InsertTreeEntry_1403E6A30(Tree* tree, const char* key, void* const* value)
{
    constexpr u16 invalid = 0xffff;
    Entry entry = {CopyString_1401B3310(key), *value};
    u16 parent = invalid;
    bool left = false;
    u16 i = tree->root;
    while (i != invalid)
    {
        parent = i;
        const bool less = tree->less(&entry, &tree->nodes[i].entry);
        Node* links = LookupEntry_1403E7710(tree, i);
        if (less)
        {
            i = links->left;
            left = true;
        }
        else
        {
            i = links->right;
            left = false;
        }
    }
    i = Allocate_1401B5280(tree);
    Node& node = tree->nodes[i];
    node.parent = parent;
    node.left = node.right = invalid;
    node.color = 0;
    if (parent != invalid)
    {
        if (left)
            tree->nodes[parent].left = i;
        else
            tree->nodes[parent].right = i;
    }
    else
        tree->root = i;
    Tree_InsertRebalanceShort_1403E8290(tree, i);
    ++tree->count;
    Entry& target = tree->nodes[i].entry;
    target.key = entry.key;
    target.value = entry.value;
    return i;
}
