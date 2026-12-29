#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Storage
{
    byte reserved[24];
    void* data;
    ptrdiff_t capacity, grow;
    ptrdiff_t size;

    FORCEINLINE void Purge()
    {
        size = 0;
        if (grow < 0)
            return;
        if (data)
        {
            auto* allocator = g_allocator_14D40B538;
            auto* storage = data;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                storage = data;
                g_allocator_14D40B538 = allocator;
            }
            allocator->free(storage);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct StorageArray
{
    Storage* data;
    ptrdiff_t capacity, grow;
    int count;
};
}

// @decomp va=0x14059a7b0 symbol=ClearNestedStorage_14059A7B0 status=cleaned name=ClearNestedStorage subsys=physics
extern "C" DECOMP_NOINLINE void ClearNestedStorage_14059A7B0(StorageArray* array)
{
    for (int i = array->count - 1; i >= 0; --i)
        array->data[i].Purge();
    array->count = 0;
}
