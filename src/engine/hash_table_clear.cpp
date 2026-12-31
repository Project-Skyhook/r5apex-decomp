#include "tier0/pointer_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include "tier0/memalloc.h"

namespace
{
struct HashEntry
{
    void* ptr;      // 0x00
    u32 hash : 24;  // 0x08
    u32 flags : 8;  // 0x0b
};
static_assert(sizeof(HashEntry) == 0x10, "HashEntry");

struct HashTbl
{
    u8 pad0[0x08];
    s32* buckets;             // 0x08
    u8 pad10[0x10];
    u32 bucketCount;          // 0x20
    u32 pad24;
    HashEntry* elems;  // 0x28
    u8 pad30[0x10];
    s32 elemCount;            // 0x40
    u32 pad44;
    s32 used;                  // 0x48
};

extern "C" void UtlVec16_AddToTail_140481800(void* vec); // 0x140481800

}

// @decomp va=0x14047c140 symbol=HashTbl_Clear status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void HashTbl_Clear(HashTbl* self)
{
    u32 bucketIndex = 0;
    size_t bucketOffset = 0;
    while (bucketIndex != self->bucketCount)
    {
        self->buckets[bucketOffset] = 0;
        ++bucketOffset;
        ++bucketIndex;
    }
    self->used = 0;
    for (s32 i = 0; i < self->elemCount; ++i)
    {
        HashEntry* e = &self->elems[i];
        void* p = e->ptr;
        if (p)
            MemAlloc_Get()->FreeImpl(p);
        e->flags = 0;
        e->hash = 0;
        e->ptr = nullptr;
    }
    self->elemCount = 0;
    auto* selfRef = PointerOps::ThroughCarry(self);
    UtlVec16_AddToTail_140481800(&self->elems);
    self->elems[0].ptr = nullptr;
    selfRef->elems[0].flags = 0;
    self->elems[0].hash = 0;
}
