// Server navmesh node pool lookup helper.
#include "tier0/platform.h"

namespace
{
struct Node
{
    float pos[3], cost, total;
    unsigned parent : 19;
    unsigned state : 2;
    unsigned flags : 3;
    unsigned traversal : 8;
    unsigned id;
};
struct Pool
{
    Node* nodes;
    u16* first;
    u16* next;
    int limit, hashSize, count;
};
static FORCEINLINE unsigned Hash(unsigned id)
{
    id += ~(id << 15);
    id ^= id >> 10;
    id += id << 3;
    id ^= id >> 6;
    id += ~(id << 11);
    id ^= id >> 16;
    return id;
}
}

// @decomp va=0x140f4d690 symbol=GetNode_140F4D690 status=cleaned name=dtNodePool::GetPool subsys=server_and_world
extern "C" DECOMP_NOINLINE Node* GetNode_140F4D690(Pool* pool, unsigned id, byte state)
{
    unsigned bucket = Hash(id) & (pool->hashSize - 1);
    u16 index = pool->first[bucket];
    while (index != 0xffff)
    {
        if (pool->nodes[index].id == id && pool->nodes[index].state == state)
            return &pool->nodes[index];
        index = pool->next[index];
    }
    if (pool->count >= pool->limit)
        return nullptr;
    index = u16(pool->count++);
    Node* node = &pool->nodes[index];
    node->parent = 0;
    node->cost = 0;
    node->total = 0;
    node->id = id;
    node->state = state;
    node->flags = 0;
    pool->next[index] = pool->first[bucket];
    pool->first[bucket] = index;
    return node;
}
