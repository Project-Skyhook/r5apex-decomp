#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace EntityHandles
{
// Keep the original handle intact for the slot and serial lookup.
static FORCEINLINE bool IsAssigned(u32 handle)
{
    return u32(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle))) != ~0u;
}
}
