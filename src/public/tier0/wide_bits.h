#pragma once

#include "tier0/platform.h"
#include <intrin.h>

namespace WideOps
{
template<class T>
static FORCEINLINE T ThroughSimd(T n)
{
    static_assert(sizeof(T) == sizeof(u64), "Integer width");
    return static_cast<T>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<u64>(n))));
}

template<class T>
static FORCEINLINE T ThroughCarry(T n)
{
    static_assert(sizeof(T) == sizeof(u64), "Integer width");
    u64 result;
    _addcarry_u64(0, static_cast<u64>(n), 0, &result);
    return static_cast<T>(result);
}
}
