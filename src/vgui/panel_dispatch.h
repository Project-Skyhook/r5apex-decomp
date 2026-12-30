#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace PanelDispatch
{
// Keep the receiver available independently of the virtual method lookup.
template<typename T>
FORCEINLINE T* Receiver(T* panel)
{
    const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<s64>(panel));
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(address));
}
}
