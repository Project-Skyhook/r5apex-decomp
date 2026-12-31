// @decomp-ltcg
// Source Engine server_and_world: Purges all active entries and releases backing storage of a bucket map.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Allocator
{
    struct VTable
    {
        void* pad0[5];
        void (*Free)(Allocator*, void*);   // 0x28
    }* vtable;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct RawMem
{
    void* ptr;          // 0x00
    s64 capacity;       // 0x08
    s64 flags;          // 0x10

    FORCEINLINE void Purge()
    {
        if (flags >= 0)
        {
            if (ptr)
            {
                Allocator* alloc = g_Allocator_14D40B538;
                if (!alloc)
                {
                    alloc = CreateAllocator_140462930();
                    g_Allocator_14D40B538 = alloc;
                }
                alloc->vtable->Free(alloc, ptr);
                ptr = nullptr;
            }
            capacity = 0;
        }
    }
};

struct Bucket
{
    u16 next;           // 0x00
    u16 prev;           // 0x02
    u32 pad04;
    RawMem mem;         // 0x08 (0x18 bytes)
    s64 count;          // 0x20
};

static_assert(sizeof(Bucket) == 0x28, "Bucket size");

struct BucketMap
{
    void* pad00;
    Bucket* buckets;    // 0x08
    u16 capacity;       // 0x10
    u16 pad12;
    u32 pad14;
    s64 flags;          // 0x18
    u32 count;          // 0x20
    u16 head;           // 0x24
    u16 highWater;      // 0x26

    FORCEINLINE u16 First() const
    {
        return (0 >= capacity) ? 0xffff : 0;
    }

    FORCEINLINE u16 Next(u16 idx) const
    {
        u16 n = idx + 1;
        return (n < capacity) ? n : 0xffff;
    }
};

extern "C" Bucket* FindBucket_140D289A0(BucketMap* map, u16 idx);
}

// @decomp va=0x140d276f0 symbol=BucketMap_Purge_140D276F0 status=cleaned name=sub_140d276f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void BucketMap_Purge_140D276F0(BucketMap* self)
{
    if (self->highWater != 0xffff)
    {
        for (u16 idx = self->First(); idx != 0xffff; )
        {
            if (idx < self->capacity && idx <= self->highWater && FindBucket_140D289A0(self, idx)->next != idx)
            {
                Bucket& b = PointerOps::ThroughSimd(self->buckets)[idx];
                b.count = 0;
                b.mem.Purge();
                self->buckets[idx].prev = self->head;
                self->buckets[idx].next = idx;
                self->head = idx;
            }
            if (idx == self->highWater)
                break;
            idx = self->Next(idx);
        }
        self->count = 0xffff;
    }
    self->head = 0xffff;
    if (self->flags >= 0)
    {
        if (self->buckets)
        {
            Allocator* alloc = g_Allocator_14D40B538;
            if (!alloc)
            {
                alloc = CreateAllocator_140462930();
                g_Allocator_14D40B538 = alloc;
            }
            alloc->vtable->Free(alloc, self->buckets);
            self->buckets = nullptr;
        }
        self->capacity = 0;
        *reinterpret_cast<s64*>(&self->capacity) = 0;
    }
    self->highWater = 0xffff;
}
