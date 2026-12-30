#pragma once

#include "tier0/platform.h"
#include <intrin.h>

// Keep the address unchanged across both integer and SIMD register transfers.
namespace PointerOps
{
template<class T>
static FORCEINLINE T* ThroughSimd(T* value)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(value))));
}

template<class T>
static FORCEINLINE T* ThroughCarry(T* value)
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(value), 0, &address);
    return reinterpret_cast<T*>(address);
}
}
