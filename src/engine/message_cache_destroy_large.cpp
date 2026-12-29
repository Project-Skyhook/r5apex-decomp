// Source Engine: Destroys a message cache index tree and releases allocated storage.
#include "tier0/platform.h"
#include <windows.h>

struct IndexTree
{
    bool (*less)(const u16 &, const u16 &);
    void *nodes;
    s64 capacity, grow;
    unsigned root;
    int freeHead;
    void *elements;
};

struct MessageCache
{
    byte pad[0x1c];
    byte flags[512];
    IndexTree incoming, outgoing;
    byte pad2[16];
    SRWLOCK lock;
};

struct CacheAllocator
{
    struct VTable
    {
        void *pad[5];
        void (*Free)(CacheAllocator *, void *);
    } *vtable;
};

extern CacheAllocator *g_Allocator_14D40B538;
extern "C" CacheAllocator *GetAllocator_140462930();

extern "C" void ClearTree_1402A6630(IndexTree *);

static FORCEINLINE void DestroyTree(IndexTree &tree)
{
    ClearTree_1402A6630(&tree);
    if (tree.grow < 0)
        return;
    if (tree.nodes)
    {
        auto *allocator = g_Allocator_14D40B538;
        auto *storage = tree.nodes;
        if (!allocator)
        {
            allocator = GetAllocator_140462930();
            storage = tree.nodes;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->vtable->Free(allocator, storage);
        tree.nodes = nullptr;
    }
    tree.capacity = 0;
}

// @decomp va=0x1402a5a70 symbol=DestroyMessageCache_1402A5A70 status=cleaned name=DestroyMessageCache subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyMessageCache_1402A5A70(MessageCache *cache)
{
    DestroyTree(cache->outgoing);
    DestroyTree(cache->incoming);
}
