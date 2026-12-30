// Source Engine networksystem: CUtlMemory::EnsureCapacity implementation.
#include "tier1/utl_int_memory.h"
#include "tier0/platform.h"

namespace NetworkStorage
{
struct Allocator;

struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
    void* reserved2;
    void* (*resize)(Allocator*, void*, size_t);
    void* reserved3;
    void (*release)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
}

struct Storage
{
    void* data;
    s64 capacity, growSize;
};

extern "C" void Error_140464C60(const char*, ...);
}
using namespace NetworkStorage;

// @decomp va=0x140317430 symbol=EnsureCapacity_140317430 status=cleaned name=CUtlMemory::EnsureCapacity subsys=network
extern "C" DECOMP_NOINLINE void EnsureCapacity_140317430(void* __restrict memory, s64 count)
{
    auto* storage = static_cast<Storage*>(memory);
    if (storage->capacity >= count)
        return;
    if (storage->growSize < 0)
        Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", count, storage->capacity);

    storage->capacity = count;
    if (storage->data)
    {
        EnsureAllocator();
        storage->data = g_Allocator_14D40B538->methods->resize(g_Allocator_14D40B538, storage->data, storage->capacity * 4);
    }
    else
    {
        size_t bytes = storage->capacity * 4;
        EnsureAllocator();
        storage->data = g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, bytes);
    }
}
