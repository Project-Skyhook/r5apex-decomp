// Source Engine filesystem: Zip_RemoveAll implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entry
{
    u16 name;
    u16 reserved;
    u32 size;
    void* data;
    u8 pad[0x20];
};

struct Node
{
    int left, right, parent, tag;
    Entry entry;
};
struct Tree
{
    bool (*less)(const Entry*, const Entry*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    int root, count, freeHead, last;
};
extern "C" Node* TreeLinks_140392C90(Tree*, int);

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*free)(Allocator*, void*);
    }* ops;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
}

// @decomp va=0x1403928f0 symbol=Zip_RemoveAll_1403928F0 status=cleaned name=Zip_RemoveAll subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Zip_RemoveAll_1403928F0(Tree* tree)
{
    if (tree->last == -1)
        return;

    int index = 0;
    index = u32(index) >= u32(tree->capacity) ? -1 : index;
    while (index != -1)
    {
        if (u32(index) < u32(tree->capacity) && index <= tree->last && TreeLinks_140392C90(tree, index)->left != index)
        {
            Node& node = tree->nodes[index];
            void* data = node.entry.data;
            if (data)
            {
                Allocator* allocator = g_Allocator_14D40B538;
                if (!allocator)
                {
                    allocator = CreateAllocator_140462930();
                    data = node.entry.data;
                    g_Allocator_14D40B538 = allocator;
                }
                allocator->ops->free(allocator, data);
            }
            reinterpret_cast<Node*>(reinterpret_cast<u64>(tree->nodes) + sizeof(Node) * index)->right = tree->freeHead;
            tree->nodes[index].left = index;
            tree->freeHead = index;
        }
        if (index == tree->last)
            break;
        int next = index + 1;
        index = u32(next) < u32(tree->capacity) ? next : -1;
    }
    tree->root = -1;
    tree->count = 0;
}
