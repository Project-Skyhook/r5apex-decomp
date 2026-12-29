// Source Engine vscript (codecs/miles): Miles_InsertTree implementation.
#include "tier0/platform.h"


namespace
{
struct Entry { u64 key, value; };
struct Node { u16 left, right, parent, color; Entry entry; };
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    long long grow;
    u16 root, count, free, last;
};
extern "C" Node* Links_14105B150(Tree*, u16);
extern "C" u16 Allocate_1401B5280(Tree*);
extern "C" void Rebalance_14105B200(Tree*, u16);
}

// @decomp va=0x14105ad80 symbol=Miles_InsertTree_14105AD80 status=cleaned name=Miles_InsertTree subsys=audio_and_miles
extern "C" DECOMP_NOINLINE u16 Miles_InsertTree_14105AD80(Tree* tree, const u64* key, const u64* value)
{
    constexpr u16 invalid = 0xffff;
    Entry entry = {*key, *value};
    u16 parent = invalid;
    bool left = false;
    u16 i = tree->root;
    while (i != invalid)
    {
        parent = i;
        if (tree->less(&entry, &tree->nodes[i].entry))
        {
            i = Links_14105B150(tree, i)->left;
            left = true;
        }
        else
        {
            i = Links_14105B150(tree, i)->right;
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
    Rebalance_14105B200(tree, i);
    ++tree->count;
    Entry& target = tree->nodes[i].entry;
    target.key = entry.key;
    target.value = entry.value;
    return i;
}
