#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots0[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE void Release(void* data)
{
    if (data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateGlobalMemAlloc();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, data);
    }
}

struct Resource
{
    virtual ~Resource() = default;
};
struct Entry
{
    byte reserved[0x58];
    void* extra;
    void* data;
    int count;
    int flags;
    void* reserved2;
    Resource* resource;
};
struct Pair
{
    void* left;
    void* right;
    byte pad[0x20];
};
struct Owner
{
    void* data;
    void* reserved;
    Entry* entries;
    void** buffers;
    Pair* pairs;
    byte pad[0x54 - 0x28];
    unsigned numBuffers;
    unsigned numPairs;
    byte pad5c[0x74 - 0x5c];
    int numEntries;
};
}

// @decomp va=0x140f44320 symbol=ReleaseResources_140F44320 status=cleaned name=ReleaseResources subsys=particles
extern "C" DECOMP_NOINLINE void ReleaseResources_140F44320(Owner* self)
{
    u64 address;
    _addcarry_u64(0, u64(self), 0, &address);
    self = reinterpret_cast<Owner*>(address);
    for (int i = 0; i < self->numEntries; ++i)
    {
        Entry& item = self->entries[i];
        if (item.flags & 1)
        {
            if (item.flags & 2)
                Release(item.extra);
            Release(item.data);
            item.data = nullptr;
            item.count = 0;
            delete item.resource;
        }
    }
    Release(self->data);
    Release(self->entries);
    for (unsigned i = 0; i < self->numBuffers; ++i)
        Release(self->buffers[i]);
    Release(self->buffers);
    for (unsigned i = 0; i < self->numPairs; ++i)
    {
        Pair& pair = self->pairs[i];
        Release(pair.left);
        Release(pair.right);
    }
    Release(self->pairs);
}
