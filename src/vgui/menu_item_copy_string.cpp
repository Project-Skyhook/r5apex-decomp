#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include "tier0/memalloc.h"

namespace
{
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
}

// @decomp va=0x1404bee10 symbol=MenuItem_CopyString status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE char* MenuItem_CopyString(const char* src)
{
    if (!src)
        return nullptr;
    s64 length = strlen(src);
    IMemAlloc* allocator = MemAlloc_Get();
    s64 size = length + 1;
    char* result = static_cast<char*>(allocator->AllocImpl(size));
    Copy_1411BD6D0(result, src, size);
    if (size > 0)
        result[_mm_cvtsi128_si64(_mm_cvtsi64_si128(size)) - 1] = 0;
    return result;
}
