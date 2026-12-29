// Engine core: duplicates a null-terminated string via the global allocator.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* unused;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" char* CopyStringBounded_1411BD6D0(char*, const char*, size_t);

FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}
}

// @decomp va=0x140210bd0 symbol=DuplicateEngineString_140210BD0 status=cleaned name=DuplicateEngineString subsys=engine_core
extern "C" DECOMP_NOINLINE char* DuplicateEngineString_140210BD0(const char* source)
{
    const int length = int(strlen(source));
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
    {
        allocator = CreateAllocator_140462930();
        g_Allocator_14D40B538 = allocator;
    }
    const ptrdiff_t bytes = ptrdiff_t(length) + 1;
    auto* copy = static_cast<char*>(allocator->methods->Alloc(allocator, bytes));
    strncpy(copy, source, bytes);
    if (bytes > 0)
        copy[_mm_cvtsi128_si64(_mm_cvtsi64_si128(bytes)) - 1] = '\0';
    return copy;
}
