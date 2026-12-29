// Source Engine materialsystem: WriteMaterialInt implementation.
#include "tier0/platform.h"
#include <emmintrin.h>
#include <cstring>

namespace
{
struct Allocator
{
    void** methods;
};
struct Format
{
    u32 reserved;
    u8 type;
    u8 flags;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);

FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    return allocator;
}
}

// @decomp va=0x1403db760 symbol=WriteMaterialInt_1403DB760 status=cleaned name=WriteMaterialInt subsys=rendering
extern "C" DECOMP_NOINLINE unsigned WriteMaterialInt_1403DB760(void*, Format* format, void* output, int value)
{
    auto* numbers = static_cast<float*>(output);
    switch (format->type)
    {
    case 9:
        format->flags |= 0x80;
        format->type = 0;
        *static_cast<int*>(output) = value;
        return 4;
    case 0:
        *static_cast<int*>(output) = value;
        return 4;
    case 1:
    {
        const float converted = static_cast<float>(value);
        numbers[0] = converted;
        return 4;
    }
    case 2:
    {
        const float converted = static_cast<float>(value);
        numbers[0] = converted;
        numbers[1] = converted;
        return 8;
    }
    case 3:
    {
        const float converted = static_cast<float>(value);
        numbers[0] = converted;
        numbers[1] = converted;
        numbers[2] = converted;
        return 12;
    }
    case 4:
    {
        _mm_storeu_ps(numbers, _mm_set1_ps(static_cast<float>(value)));
        return 16;
    }
    case 7:
    {
        auto* current = *static_cast<char**>(output);
        if (current)
        {
            auto* allocator = GetAllocator();
            reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, current);
        }
        char text[16];
        Format_14047CBE0(text, sizeof(text), "%d", value);
        auto* allocator = GetAllocator();
        auto* replacement = reinterpret_cast<char* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, std::strlen(text) + 1);
        std::strcpy(replacement, text);
        *static_cast<char**>(output) = replacement;
        return 8;
    }
    default:
        return 0;
    }
}

