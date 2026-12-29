// Engine RBTree RemoveAll and per-node buffer cleanup twin.
#include "tier0/platform.h"

namespace AgW2jEngTwinsC
{

struct Node
{
    int left, right, parent, tag;
    void* data;
    s64 capacity;
    s64 grow;
    s64 count;
};
static_assert(sizeof(Node) == 0x30, "Node size");

struct Tree
{
    bool (*less)(const void*, const void*);
    Node* nodes;
    u64 capacity;
    s64 grow;
    int root, count, freeHead, last;
};

extern "C" Node* TreeLinks_14026B570(Tree*, int);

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

} // namespace AgW2jEngTwinsC

using namespace AgW2jEngTwinsC;

// @decomp va=0x14026b460 symbol=Tree_RemoveAll_14026B460 status=cleaned name=Tree_RemoveAll_14026B460 subsys=engine_core
extern "C" DECOMP_NOINLINE void Tree_RemoveAll_14026B460(Tree* tree)
{
    if (tree->last == -1)
        return;

    int index = 0;
    index = u32(index) >= u32(tree->capacity) ? -1 : index;
    while (index != -1)
    {
        if (u32(index) < u32(tree->capacity) && index <= tree->last && TreeLinks_14026B570(tree, index)->left != index)
        {
            Node& node = tree->nodes[index];
            node.count = 0;
            if (node.grow >= 0)
            {
                void* data = node.data;
                if (data)
                {
                    Allocator* allocator = g_Allocator_14D40B538;
                    if (!allocator)
                    {
                        allocator = CreateAllocator_140462930();
                        data = node.data;
                        g_Allocator_14D40B538 = allocator;
                    }
                    allocator->ops->free(allocator, data);
                    node.data = nullptr;
                }
                node.capacity = 0;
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
