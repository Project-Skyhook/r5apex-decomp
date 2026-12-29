// Filesystem: destroys element arrays in search/container records.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};

static Allocator* allocator;
extern "C" Allocator* CreateGlobalMemAlloc();

struct Memory
{
    void* data;
    s64 capacity;
    s64 growSize;

    FORCEINLINE void Purge()
    {
        if (growSize >= 0)
        {
            if (data)
            {
                if (!allocator)
                    allocator = CreateGlobalMemAlloc();
                allocator->Free(data);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};

struct Vector
{
    Memory storage;
    int count;

    FORCEINLINE void Purge()
    {
        count = 0;
        storage.Purge();
    }

    FORCEINLINE void Destroy()
    {
        Purge();
        storage.Purge();
    }
};

extern "C" void FreeStorage_14117FCF0(void*, size_t);
}

// @decomp va=0x14038d200 symbol=DestroyElements_14038D200 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DestroyElements_14038D200(Vector* list)
{
    for (int i = 0; i < list->count; ++i)
        FreeStorage_14117FCF0(static_cast<void**>(list->storage.data)[i], 1);
    list->Purge();
}
