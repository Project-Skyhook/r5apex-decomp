// Source Engine tier1: CStringPool__Find implementation.
#include "tier0/platform.h"
namespace StringPoolTree
{
struct Node
{
    u16 left, right, parent, color;
    const char* item;
};
struct Tree
{
    bool (*less)(const char* const&, const char* const&);
    Node* nodes;
    ptrdiff_t capacity, grow;
    u16 root, count, free, last;
    Node* elements;
    u16 invalid, reserved;
};
extern "C" Node* At_140481D30(Tree*, u16);
}
using namespace StringPoolTree;

extern "C" u16 Find_140480FF0(Tree*, const char* const&);

// @decomp va=0x14047bd30 symbol=StringPool_Find status=cleaned name=CStringPool__Find subsys=engine_core
extern "C" DECOMP_NOINLINE const char* StringPool_Find(Tree* pool, const char* text)
{
    u16 index = Find_140480FF0(pool, text);
    if (index < u16(pool->capacity) && index <= pool->last && At_140481D30(pool, index)->left != index)
        return pool->nodes[index].item;
    return nullptr;
}
