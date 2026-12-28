// @decomp-flags /d2ssa-sdsu-trees-
#include "tier0/platform.h"

namespace EngineMemoryOps
{
struct Allocator;
struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, u64);
    void* reserved1[3];
    void (*free)(Allocator*, void*);
    void* reserved2[15];
    void (*flushIfMarked)(Allocator*);
    void* reserved3[6];
    void (*slot28)(Allocator*);
    void* reserved4[3];
    void (*slot32)(Allocator*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = Allocator_14D40B538;
    if (!allocator)
        Allocator_14D40B538 = allocator = CreateAllocator_140462930();
    return allocator;
}

struct Buffer
{
    void* data;
    u32 count;
    void* storage;
};

struct Pool;
extern "C" Pool Pool_14D4F3B80;
extern "C" Pool Pool_14D4F3D20;
extern "C" void* (*Pop_141296488)(Pool*);
}

using namespace EngineMemoryOps;

// @decomp va=0x1401d1930 symbol=AcquireBlock_1401D1930 status=cleaned name=sub_1401d1930 subsys=engine_core
extern "C" DECOMP_NOINLINE void* AcquireBlock_1401D1930()
{
    if (void* cached = Pop_141296488(&Pool_14D4F3B80))
        return cached;
    auto* allocator = GetAllocator();
    void* base = allocator->methods->allocate(allocator, 0x3000 + 23);
    if (!base)
        return nullptr;
    auto* block = reinterpret_cast<void**>((reinterpret_cast<u64>(base) + 23) & ~15ull);
    block[-1] = base;
    return block;
}

// @decomp va=0x1401d1d80 symbol=FreeAligned_1401D1D80 status=cleaned name=sub_1401d1d80 subsys=engine_core
extern "C" DECOMP_NOINLINE void FreeAligned_1401D1D80(void* ptr)
{
    if (ptr)
    {
        void* base = reinterpret_cast<void**>(reinterpret_cast<u64>(ptr) & ~7ull)[-1];
        auto* allocator = GetAllocator();
        allocator->methods->free(allocator, base);
    }
}

// @decomp va=0x1401d71e0 symbol=FreeAligned_1401D71E0 status=cleaned name=CDataManager::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE void FreeAligned_1401D71E0(void*, void* ptr)
{
    if (ptr)
    {
        void* base = reinterpret_cast<void**>(reinterpret_cast<u64>(ptr) & ~7ull)[-1];
        auto* allocator = GetAllocator();
        allocator->methods->free(allocator, base);
    }
}

// @decomp va=0x1401dbc40 symbol=AcquireBlock_1401DBC40 status=cleaned name=sub_1401dbc40 subsys=engine_core
extern "C" DECOMP_NOINLINE void* AcquireBlock_1401DBC40()
{
    if (void* cached = Pop_141296488(&Pool_14D4F3D20))
        return cached;
    auto* allocator = GetAllocator();
    void* base = allocator->methods->allocate(allocator, 0xc00 + 23);
    if (!base)
        return nullptr;
    auto* block = reinterpret_cast<void**>((reinterpret_cast<u64>(base) + 23) & ~15ull);
    block[-1] = base;
    return block;
}

// @decomp va=0x1401fb430 symbol=EngineMemory_FreeBuffer status=cleaned name=sub_1401fb430 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineMemory_FreeBuffer(Buffer* self)
{
    void* storage = self->storage;
    auto* allocator = GetAllocator();
    allocator->methods->free(allocator, storage);
    self->storage = nullptr;
    self->data = nullptr;
    self->count = 0;
}

// @decomp va=0x14022f750 symbol=EngineMemory_flushIfMarked status=cleaned name=SV_FlushMemoryIfMarked subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineMemory_flushIfMarked()
{
    auto* allocator = GetAllocator();
    allocator->methods->flushIfMarked(allocator);
}

// @decomp va=0x14022f780 symbol=EngineMemory_slot28 status=cleaned name=sub_14022f780 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineMemory_slot28()
{
    auto* allocator = GetAllocator();
    allocator->methods->slot28(allocator);
}

// @decomp va=0x14022f7b0 symbol=EngineMemory_slot32 status=cleaned name=sub_14022f7b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineMemory_slot32()
{
    auto* allocator = GetAllocator();
    allocator->methods->slot32(allocator);
}

// @decomp va=0x14022f7e0 symbol=EngineMemory_AllocateMegabyte status=cleaned name=sub_14022f7e0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* EngineMemory_AllocateMegabyte()
{
    auto* allocator = GetAllocator();
    return allocator->methods->allocate(allocator, 1024 * 1024);
}
