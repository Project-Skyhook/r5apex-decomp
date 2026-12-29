// Source Engine game/shared: FullscreenViewport::ViewportFindPanel implementation.
#include "tier0/platform.h"

namespace
{
struct Panel;
struct Pair
{
    const char* name;
    Panel* panel;
};
struct Node
{
    int left, right, parent, tag;
    Pair value;
};
struct Tree
{
    bool (*Less)(const Pair&, const Pair&);
    Node* nodes;
    s64 capacity, grow;
    int root;
};
struct Viewport
{
    byte reserved[0x20];
    Tree tree;
};
extern "C" Node* GetNode_140A6D860(Tree*, int);

static FORCEINLINE int Find(Tree& tree, const Pair& key)
{
    int index = tree.root;
    while (index != -1)
    {
        if (tree.Less(key, tree.nodes[index].value))
            index = GetNode_140A6D860(&tree, index)->left;
        else if (tree.Less(tree.nodes[index].value, key))
            index = GetNode_140A6D860(&tree, index)->right;
        else
            break;
    }
    return index;
}
}

// @decomp va=0x140a6c510 symbol=ViewportFindPanel_140A6C510 status=cleaned name=FullscreenViewport::ViewportFindPanel subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Panel* ViewportFindPanel_140A6C510(Viewport* self, const char* name)
{
    if (name)
    {
        Pair key;
        key.name = name;
        int index = Find(self->tree, key);
        if (index != -1)
            return self->tree.nodes[index].value.panel;
    }
    return nullptr;
}
