#pragma once
#include "tier0/platform.h"
#include <utility>
#include <emmintrin.h>

namespace RecordCopy
{
template<typename T, size_t... I>
static FORCEINLINE void Copy(volatile u8* dest, const volatile u8* src, size_t offset, std::index_sequence<I...>*)
{
    auto d = reinterpret_cast<volatile T*>(dest + offset);
    auto s = reinterpret_cast<const volatile T*>(src + offset);
    int copied[] = { (d[I] = s[I], 0)... };
    (void)copied;
}

template<typename T, size_t count = 1>
static FORCEINLINE void Copy(volatile u8* dest, const volatile u8* src, size_t offset)
{
    Copy<T>(dest, src, offset, static_cast<std::make_index_sequence<count>*>(nullptr));
}

static FORCEINLINE void CopyPair(u8* dest, const u8* src, size_t offset)
{
    _mm_store_sd(reinterpret_cast<double*>(dest + offset),
                 _mm_load_sd(reinterpret_cast<const double*>(src + offset)));
}

template<bool packed>
static FORCEINLINE void CopyTail(u8* dest, const u8* src)
{
    Copy<u8>(dest, src, 0);
    Copy<u32, 3>(dest, src, 4);
    // Overlapping fields are copied independently.
    Copy<u32>(dest, src, 0x10);
    Copy<u32>(dest, src, 0x10);
    Copy<u32>(dest, src, 0x10);
    Copy<u32>(dest, src, 0x14);
    Copy<u8>(dest, src, 0x14);
    Copy<u32, 2>(dest, src, 0x14);
    Copy<u8>(dest, src, 0x1c);
    Copy<u32>(dest, src, 0x20);
    if (packed)
        CopyPair(dest, src, 0x24);
    else
        Copy<u32, 2>(dest, src, 0x24);
    Copy<u32>(dest, src, 0x2c);
    Copy<u8>(dest, src, 0x30);
    Copy<u32>(dest, src, 0x34);
}
}
