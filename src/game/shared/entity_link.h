#pragma once
#include "tier0/platform.h"
#include <new>

namespace EntityLinks
{
struct Node
{
    u32 handle;
    Node* next;
    Node* previous;
};

struct Block { Block* next; };
struct Pool
{
    int blockSize;
    int capacity;
    int grow;
    int used;
    int peak;
    u16 alignment;
    u16 blobs;
    u8 reserved[8];
    Block* free;
};

extern "C" void AddBlob_1404795B0(Pool*);

template <Pool& storage, int* total>
static FORCEINLINE Node* AllocateNode()
{
    Pool& pool = storage;
    Block* block;
    if (sizeof(Node) > size_t(pool.blockSize))
        goto failed;
    if (!pool.free)
    {
        if (!pool.grow && pool.blobs > 0)
            goto failed;
        AddBlob_1404795B0(&pool);
        if (!pool.free)
            goto failed;
    }
    ++pool.used;
    pool.peak = pool.peak <= pool.used ? pool.used : pool.peak;
    if (total)
        ++*total;
    block = pool.free;
    pool.free = block->next;
    return ::new (block) Node;
failed:
    return nullptr;
}
}
