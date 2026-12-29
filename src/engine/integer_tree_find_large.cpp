// Source Engine: Searches an integer-keyed red-black tree and returns the node index.
#include "tier0/platform.h"

namespace
{
struct Links
{
    u16 left, right, parent, color;
};

struct Entry
{
    Links links;
    int key, value;
};

struct Tree
{
    bool (*less)(const int&, const int&);
    Entry* nodes;
    s64 capacity, grow;
    u16 root;
};

extern "C" Links* GetLinks_1402244B0(Tree*, u16);
}

// @decomp va=0x140222040 symbol=FindIntegerKey_140222040 status=cleaned name=FindIntegerKey subsys=engine_core
extern "C" DECOMP_NOINLINE u16 FindIntegerKey_140222040(Tree* tree, const int& key)
{
    int search = key;
    u16 index = tree->root;
    while (index != 0xffff)
    {
        if (tree->less(search, tree->nodes[index].key))
            index = GetLinks_1402244B0(tree, index)->left;
        else if (tree->less(tree->nodes[index].key, search))
            index = GetLinks_1402244B0(tree, index)->right;
        else
            break;
    }
    return index;
}
