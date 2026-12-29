// Source Engine vphysics: ReleaseEntries implementation.
#include "tier0/platform.h"

namespace
{
struct Entry
{
    struct Methods
    {
        void* slots[13];
        void (*Release)(Entry*);
    }* methods;
};
struct Node
{
    u16 left, right, parent, color;
    Entry* item;
};
struct Tree
{
    void* less;
    Node* nodes;
    byte reserved[0x10];
    u16 root;
};
struct Manager
{
    void* methods;
    Tree entries;
};
extern "C" Node& Links_1406B6CA0(Tree*, u16);
extern "C" void Clear_140698A20(Tree*);

static FORCEINLINE u16 First(Tree* tree, u16 i)
{
    while (Links_1406B6CA0(tree, i).left != 0xffff)
        i = Links_1406B6CA0(tree, i).left;
    return i;
}

static FORCEINLINE u16 Next(Tree* tree, u16 i)
{
    if (Links_1406B6CA0(tree, i).right != 0xffff)
        return First(tree, Links_1406B6CA0(tree, i).right);
    u16 parent = Links_1406B6CA0(tree, i).parent;
    while (Links_1406B6CA0(tree, Links_1406B6CA0(tree, i).parent).right == i)
    {
        i = parent;
        if (i == 0xffff)
            break;
        parent = Links_1406B6CA0(tree, i).parent;
    }
    return parent;
}
}

// @decomp va=0x1405bdea0 symbol=ReleaseEntries_1405BDEA0 status=cleaned name=ReleaseEntries subsys=physics
extern "C" DECOMP_NOINLINE void ReleaseEntries_1405BDEA0(Manager* manager)
{
    for (int i = First(&manager->entries, manager->entries.root); i != 0xffff; i = Next(&manager->entries, u16(i)))
    {
        Entry* item = manager->entries.nodes[u16(i)].item;
        item->methods->Release(item);
    }
    Clear_140698A20(&manager->entries);
}
