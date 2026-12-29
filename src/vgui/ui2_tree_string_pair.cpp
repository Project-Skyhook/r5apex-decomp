// Source Engine vgui: InsertTreeTextPair implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Text
{
    const char* bytes;
    s64 capacity;
    s64 growth;
    s64 length;
};
struct Entry
{
    Text key;
    Text value;
};
struct Node
{
    u16 left;
    u16 right;
    u16 parent;
    u16 color;
    Entry entry;
};
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 growth;
    u16 root;
    u16 count;
    u16 free;
    u16 last;
};

extern "C" const char g_EmptyText_141324120[];
extern "C" void SetText_14047FA30(Text*, const char*, size_t);

__forceinline void CopyText(Text& destination, const Text& source)
{
    destination.bytes = nullptr;
    destination.capacity = 0;
    destination.growth = 0;
    destination.length = 0;
    const char* text = !source.length ? g_EmptyText_141324120 : source.bytes;
    SetText_14047FA30(&destination, text, text ? strlen(text) + 1 : 0);
}

extern "C" Node* RBTree_Links_14052EC30(Tree*, u16);
extern "C" u16 NewTreeNode_14052EA30(Tree*);
extern "C" void RebalanceAfterInsert_14052FE20(Tree*, u16);
}

// @decomp va=0x14052d410 symbol=InsertTreeTextPair_14052D410 status=cleaned name=InsertTreeTextPair subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u16 InsertTreeTextPair_14052D410(Tree* tree, const Entry* entry)
{
    constexpr u16 invalid = 0xffff;
    u16 parent = invalid;
    bool left = false;
    u16 i = tree->root;
    while (i != invalid)
    {
        parent = i;
        const bool less = tree->less(entry, &tree->nodes[i].entry);
        Node* links = RBTree_Links_14052EC30(tree, i);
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
    i = NewTreeNode_14052EA30(tree);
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
    RebalanceAfterInsert_14052FE20(tree, i);
    ++tree->count;

    Entry& target = tree->nodes[i].entry;
    CopyText(target.key, entry->key);
    CopyText(target.value, entry->value);
    return i;
}
