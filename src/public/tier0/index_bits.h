#pragma once

#include "tier0/platform.h"
#include <intrin.h>

namespace IndexOps
{
// Preserve the original width and signedness when moving an index through a SIMD register.
template<class T>
static FORCEINLINE T ThroughSimd(T index)
{
    static_assert(sizeof(T) <= sizeof(u32), "Index width");
    return static_cast<T>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(index)));
}

template<class T>
static FORCEINLINE T ThroughCarry(T index)
{
    static_assert(sizeof(T) <= sizeof(u32), "Index width");
    unsigned result;
    _addcarry_u32(0, index, 0, &result);
    return static_cast<T>(result);
}
}
