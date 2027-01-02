#include "tier0/wide_bits.h"
namespace {
struct BucketNode
{
    u8 pad00[0x08];
    u16 prev; // +0x08
    u16 next; // +0x0a
    u32 pad0C;
}; // size 0x10

struct BucketHead
{
    u16 first; // +0x00
    u16 last;  // +0x02
    u16 count; // +0x04
    u16 pad06;
    u16 pad08;
}; // size 0x0a

struct BucketTable
{
    BucketNode* nodes;   // +0x00
    u8 pad08[0x10];
    BucketHead* heads;   // +0x18
    u8 pad20[0x28];
    u16* map;            // +0x48
    u32 pad50;
    s32 numNodes;        // +0x54
};

static_assert(sizeof(BucketNode) == 0x10, "Bucket node stride");
static_assert(sizeof(BucketHead) == 0xa, "Bucket head stride");

}

// @decomp va=0x14058e9f0 symbol=BucketTable_Unlink status=cleaned name=BucketTable_Unlink subsys=physics
extern "C" DECOMP_NOINLINE void BucketTable_Unlink(BucketTable* self, u16 bucketIdx, u16 nodeIdx)
{
    if ((s32)nodeIdx >= self->numNodes)
        return;
    const u16 prev = self->nodes[nodeIdx].prev;
    if (prev == nodeIdx)
        return;
    const u64 bucket = WideOps::ThroughCarry(u64(bucketIdx));
    BucketNode* node = &self->nodes[WideOps::ThroughCarry(u64(nodeIdx))];
    if (prev != 0xFFFFu)
        self->nodes[prev].next = node->next;
    else
        self->heads[bucket].first = node->next;
    if (node->next != 0xFFFFu)
        self->nodes[node->next].prev = node->prev;
    else
        self->heads[bucket].last = node->prev;
    node->next = nodeIdx;
    node->prev = nodeIdx;
    self->heads[bucket].count--;
    if (self->map)
        self->map[nodeIdx] = 0xFFFFu;
}
