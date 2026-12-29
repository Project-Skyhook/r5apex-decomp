// Source Engine materialsystem: WriteMaterialFloat implementation.
#include "tier0/platform.h"
#include <xmmintrin.h>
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

// @decomp va=0x1403db930 symbol=WriteMaterialFloat_1403DB930 status=cleaned name=WriteMaterialFloat subsys=rendering
extern "C" DECOMP_NOINLINE unsigned WriteMaterialFloat_1403DB930(void*, Format* format, void* output, float value)
{
    const __m128 splat = _mm_set1_ps(value);
    auto* numbers = static_cast<float*>(output);
    switch (format->type)
    {
    case 9:
        format->type = 1;
        numbers[0] = _mm_cvtss_f32(splat);
        return 4;
    case 0:
        *static_cast<int*>(output) = _mm_cvttss_si32(splat);
        return 4;
    case 1:
        numbers[0] = _mm_cvtss_f32(splat);
        return 4;
    case 2:
        numbers[0] = _mm_cvtss_f32(splat);
        numbers[1] = _mm_cvtss_f32(splat);
        return 8;
    case 3:
        numbers[0] = _mm_cvtss_f32(splat);
        numbers[1] = _mm_cvtss_f32(splat);
        numbers[2] = _mm_cvtss_f32(splat);
        return 12;
    case 4:
        _mm_storeu_ps(numbers, splat);
        return 16;
    case 7:
    {
        auto* current = *static_cast<char**>(output);
        if (current)
        {
            auto* allocator = GetAllocator();
            reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, current);
        }
        char text[64];
        Format_14047CBE0(text, sizeof(text), "%.8g", static_cast<double>(_mm_cvtss_f32(splat)));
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
