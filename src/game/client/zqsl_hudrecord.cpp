#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
namespace
{
struct String
{
    const char* data;
    u64 capacity, grow, size;
};
struct Array
{
    void* data;
    u64 capacity, grow;
    int count;
};
struct List
{
    void** vtable;
    Array array;
};
struct Record
{
    String name;
    List lists[4];
};
struct Node
{
    u16 left, right, parent, color;
    Record record;
};
static_assert(sizeof(Node) == 200, "Record tree node stride");
struct Tree
{
    bool (*less)(const Record*, const Record*);
    Node* nodes;
    u64 capacity, grow;
    u16 root, count;
};
extern "C" const Node* GetNode_1409C51E0(Tree*, u16);
extern "C" u16 AllocateNode_1409C4FA0(Tree*);
extern "C" void Rebalance_1409C5D90(Tree*, u16);
extern "C" void CopyString_14047FA30(String*, const char*, u64);
extern "C" void CopyArray_1409B4950(Array*, void*, int);
extern "C" void* g_ListTable_141491C58[];

static FORCEINLINE void Copy(List& dst, const List& src)
{
    Array* array = &dst.array;
    array->data = nullptr;
    array->capacity = 0;
    array->grow = 0;
    array->count = 0;
    dst.vtable = g_ListTable_141491C58;
    CopyArray_1409B4950(array, src.array.data, src.array.count);
}
}

// @decomp va=0x1409b4a90 symbol=InsertHudRecord_1409B4A90 status=cleaned name=InsertHudRecord subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u16 InsertHudRecord_1409B4A90(Tree* tree, const Record* value)
{
    u16 index = tree->root;
    u16 parent = 0xffff;
    bool left = false;
    while (index != 0xffff)
    {
        parent = index;
        if (tree->less(value, &tree->nodes[index].record))
        {
            index = GetNode_1409C51E0(tree, index)->left;
            left = true;
        }
        else
        {
            index = GetNode_1409C51E0(tree, index)->right;
            left = false;
        }
    }
    u16 id = AllocateNode_1409C4FA0(tree);
    Node& node = tree->nodes[id];
    node.parent = parent;
    node.left = node.right = 0xffff;
    node.color = 0;
    if (parent != 0xffff)
    {
        if (left)
            tree->nodes[parent].left = id;
        else
            tree->nodes[parent].right = id;
    }
    else
        tree->root = id;
    Rebalance_1409C5D90(tree, id);
    ++tree->count;
    Record& dst = tree->nodes[id].record;
    dst.name.data = nullptr;
    dst.name.capacity = 0;
    dst.name.grow = 0;
    dst.name.size = 0;
    const char* text = !value->name.size ? "" : value->name.data;
    CopyString_14047FA30(&dst.name, text, text ? strlen(text) + 1 : 0);
    Copy(dst.lists[0], value->lists[0]);
    Copy(dst.lists[1], value->lists[1]);
    Copy(dst.lists[2], value->lists[2]);
    Copy(dst.lists[3], value->lists[3]);
    return id;
}
