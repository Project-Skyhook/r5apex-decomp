// Source Engine materialsystem: PurgeShaderTables implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    void** methods;
};

struct ArrayStorage
{
    void* allocation;
    size_t capacity;
    ptrdiff_t growth;
};

struct ShaderTables
{
    u8 prefix[0x28];
    ArrayStorage lookup;
    u8 middle[0x40];
    ArrayStorage vertex;
    int vertexCount;
    u32 pad;
    ArrayStorage pixel;
    int pixelCount;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

FORCEINLINE void Purge(ArrayStorage& storage)
{
    if (storage.growth >= 0)
    {
        if (void* memory = storage.allocation)
        {
            Allocator* allocator = g_pMemAlloc_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                memory = storage.allocation;
                _ReadWriteBarrier();
                g_pMemAlloc_14D40B538 = allocator;
            }
            reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, memory);
            storage.allocation = nullptr;
        }
        storage.capacity = 0;
    }
}
}

// @decomp va=0x140417f20 symbol=PurgeShaderTables_140417F20 status=cleaned name=PurgeShaderTables subsys=rendering
extern "C" DECOMP_NOINLINE void PurgeShaderTables_140417F20(ShaderTables* tables)
{
    tables->pixelCount = 0;
    Purge(tables->pixel);
    Purge(tables->pixel);

    tables->vertexCount = 0;
    Purge(tables->vertex);
    Purge(tables->vertex);

    Purge(tables->lookup);
}
