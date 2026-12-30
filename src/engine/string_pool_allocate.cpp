#include "tier0/platform.h"

namespace
{
struct PoolNode { u16 left, right, parent, color; const char* item; };
struct PoolTree {
    bool (*less)(const char* const&, const char* const&);
    PoolNode* nodes;
    s64 capacity, growSize;
    u16 root, count, free, last;
};
extern "C" PoolNode* PoolAt_140481D30(PoolTree*, u16);
extern "C" u16 PoolAlloc_1402242E0(PoolTree*);
extern "C" void PoolBalance_140482310(PoolTree*, u16);
extern "C" u16 PoolFind_140480FF0(PoolTree*, const char* const&);

extern "C" char* CopyString_1401B3310(const char*);
}

// @decomp va=0x14047bda0 symbol=StringPool_Allocate_14047BDA0 status=cleaned name=CStringPool::Allocate subsys=engine_core
extern "C" DECOMP_NOINLINE const char* __fastcall StringPool_Allocate_14047BDA0(PoolTree* self, const char* text)
{
    auto tree = self;
    u16 found = PoolFind_140480FF0(self, text);
    if (found != 0xffff)
        return tree->nodes[found].item;
    const char* key = CopyString_1401B3310(text);
    u16 parent = 0xffff;
    u16 i = tree->root;
    bool left = false;
    while (i != 0xffff)
    {
        parent = i;
        if (tree->less(key, tree->nodes[i].item))
        {
            i = PoolAt_140481D30(self, i)->left;
            left = true;
        }
        else
        {
            i = PoolAt_140481D30(self, i)->right;
            left = false;
        }
    }
    i = PoolAlloc_1402242E0(self);
    PoolNode& node = tree->nodes[i];
    node.parent = parent;
    node.left = node.right = 0xffff;
    node.color = 0;
    if (parent != 0xffff)
    {
        if (left)
            tree->nodes[parent].left = i;
        else
            tree->nodes[parent].right = i;
    }
    else
        tree->root = i;
    PoolBalance_140482310(self, i);
    ++tree->count;
    tree->nodes[i].item = key;
    return key;
}
