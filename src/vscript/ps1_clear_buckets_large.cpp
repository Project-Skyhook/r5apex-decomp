// Source Engine vscript: ClearBuckets implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* unused[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}


struct Storage
{
    void* data;
    s64 capacity;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (void* allocation = data)
        {
            auto mem = Memory();
            mem->methods->Free(mem, allocation);
            data = nullptr;
        }
        capacity = 0;
    }
    FORCEINLINE ~Storage() { Purge(); }
};
struct Bucket : Storage
{
    int count;
    FORCEINLINE ~Bucket()
    {
        count = 0;
        Purge();
    }
};
extern "C" Bucket* g_Buckets_1660AB280;
extern "C" int g_Count_1660AB298;
}

// @decomp va=0x1410989f0 symbol=ClearBuckets_1410989F0 status=cleaned name=ClearBuckets subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void ClearBuckets_1410989F0()
{
    for (int i = g_Count_1660AB298 - 1; i >= 0; --i)
        g_Buckets_1660AB280[i].~Bucket();
    g_Count_1660AB298 = 0;
}
