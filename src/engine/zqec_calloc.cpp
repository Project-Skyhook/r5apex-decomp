// Engine core: zero-initialized allocation wrapper over the global allocator.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void *pad;
        void *(*Alloc)(Allocator *, size_t);
    } *methods;
};
extern "C" Allocator *g_Allocator_14D40B538;
extern "C" Allocator *GetAllocator_140462930();
}

// @decomp va=0x1404613c0 symbol=AllocateZeroed_1404613C0 status=cleaned name=AllocateZeroed subsys=engine_core
extern "C" NOINLINE void *AllocateZeroed_1404613C0(size_t count, size_t size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    count *= size;
    void *ptr = g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, count);
    memset(ptr, 0, count);
    return ptr;
}
