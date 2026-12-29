#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Frame { byte data[0x4d8]; };
struct Frames { Frame* data; s64 capacity, grow; int count; };
struct Record
{
    void* model;
    int index, flags;
    void* methods;
    Frames frames;
};
struct Node { u16 left, right, parent, tag; Record entry; };
struct Tree
{
    bool (*less)(const Record*, const Record*);
    Node* nodes;
    u64 capacity, grow;
    u16 root, count;
};
extern "C" Node* TreeLinks_140911CB0(Tree*, u16);
extern "C" u16 NewTreeNode_140911AC0(Tree*);
extern "C" void Tree_InsertRebalanceShort_140911D60(Tree*, u16);
extern "C" void UtlVec4D8_Grow_911980(Frames*, int);
extern "C" void* g_RecordMethods_14147A830[];
static_assert(sizeof(Node) == 64, "Tree node size");
}

// @decomp va=0x140911640 symbol=InsertModelRecord_140911640 status=cleaned name=InsertModelRecord subsys=client_entities
extern "C" DECOMP_NOINLINE u16 InsertModelRecord_140911640(Tree* tree, const Record* record)
{
    u16 parent = 0xffff;
    u16 index = tree->root;
    bool left = false;
    while (index != 0xffff)
    {
        parent = index;
        if (tree->less(record, &tree->nodes[index].entry))
        {
            index = TreeLinks_140911CB0(tree, index)->left;
            left = true;
        }
        else
        {
            index = TreeLinks_140911CB0(tree, index)->right;
            left = false;
        }
    }

    index = NewTreeNode_140911AC0(tree);
    Node& node = tree->nodes[index];
    node.parent = parent;
    node.left = node.right = 0xffff;
    node.tag = 0;
    if (parent != 0xffff)
    {
        Node& branch = tree->nodes[parent];
        if (left)
            branch.left = index;
        else
            branch.right = index;
    }
    else
        tree->root = index;
    Tree_InsertRebalanceShort_140911D60(tree, index);
    ++tree->count;
    record = reinterpret_cast<const Record*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)record)));
    Record& entry = tree->nodes[index].entry;
    entry.model = record->model;
    entry.index = record->index;
    entry.flags = record->flags;
    Frames& dest = entry.frames;
    dest.data = nullptr;
    dest.capacity = 0;
    dest.grow = 0;
    static_cast<volatile Frames&>(dest).count = 0;
    entry.methods = g_RecordMethods_14147A830;
    int count = record->frames.count;
    Frame* src = record->frames.data;
    dest.count = 0;
    if (count)
    {
        UtlVec4D8_Grow_911980(&dest, count);
        s64 move = dest.count - count;
        if (move > 0 && count > 0)
            memmove(dest.data + count, dest.data, move * sizeof(Frame));
        for (int i = 0; i < count; ++i)
            memset(dest.data + i, 0, sizeof(Frame));
    }
    for (int i = 0; i < count; ++i)
        dest.data[i] = src[i];
    return index;
}
