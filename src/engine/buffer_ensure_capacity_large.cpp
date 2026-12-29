// Source Engine: Grows byte buffer backing storage to hold the requested element count.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void* alloc(size_t) = 0;
    virtual void slot2() = 0;
    virtual void* resize(void*, size_t) = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

FORCEINLINE Allocator* GetAllocator()
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateAllocator_140462930();
    return g_allocator_14D40B538;
}

struct ByteStorage
{
    byte* data;
    ptrdiff_t capacity, growth;
};

extern "C" void Error_140464C60(const char*, ...);
}

// @decomp va=0x1401c78e0 symbol=EnsureByteCapacity_1401C78E0 status=cleaned name=EnsureByteCapacity subsys=engine_core
extern "C" DECOMP_NOINLINE void EnsureByteCapacity_1401C78E0(ByteStorage* __restrict storage, ptrdiff_t count)
{
    if (storage->capacity >= count)
        return;
    if (storage->growth < 0)
        Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", count, storage->capacity);
    storage->capacity = count;
    if (storage->data)
        storage->data = static_cast<byte*>(GetAllocator()->resize(storage->data, storage->capacity));
    else
        storage->data = static_cast<byte*>(GetAllocator()->alloc(count));
}
