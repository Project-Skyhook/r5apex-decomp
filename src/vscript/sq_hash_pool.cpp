#include "tier0/memalloc.h"
#include <intrin.h>

extern "C" size_t g_memTotal_14d4f38f8;
extern "C" size_t g_memBuckets_14d4f3900[];

struct SQPoolNode
{
    u64         type;
    u64         val;
    s32         tag;
    u32         pad14;
    SQPoolNode* volatile next;
};
static_assert(sizeof(SQPoolNode) == 0x20, "SQPoolNode size");


// @decomp va=0x140b348f0 symbol=SQAllocHashPool_140B348F0 status=cleaned name=sub_140b348f0 subsys=particles
extern "C" DECOMP_NOINLINE void SQAllocHashPool_140B348F0(u8* self, u32 n)
{
    s32 bucket = *reinterpret_cast<s32*>(self + 0x20);
    u32 bytes = n * 0x28u;
    g_memBuckets_14d4f3900[bucket] += bytes;
    u8* mem = static_cast<u8*>(MemAlloc_Get()->AllocImpl(bytes));
    g_memTotal_14d4f38f8 += bytes;
    void** slots = reinterpret_cast<void**>(mem);
    SQPoolNode* nodes = reinterpret_cast<SQPoolNode*>(mem + static_cast<size_t>(n) * 8);
    SQPoolNode* cur = nodes;
    u32 i = 0;
    for (; i < n - 1; ++i)
    {
        slots[i] = nullptr;
        cur->tag = 0;
        cur->type = 0x1000001ULL;
        cur->val = 0;
        cur->next = cur + 1;
        cur = cur + 1;
    }
    slots[i] = nullptr;
    cur->tag = 0;
    cur->val = 0;
    cur->type = 0x1000001ULL;
    _ReadWriteBarrier();
    cur->next = nullptr;
    *reinterpret_cast<u32*>(self + 4) = 0;
    *reinterpret_cast<SQPoolNode**>(self + 0x10) = nodes;
    *reinterpret_cast<SQPoolNode**>(self + 0x08) = nodes;
    *reinterpret_cast<void***>(self + 0x18) = slots;
    *reinterpret_cast<u32*>(self) = n;
}
