#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptNumeric
{
// Capture the reference bit before clearing a stack value's tag.
class ReferenceFlag
{
public:
    FORCEINLINE explicit ReferenceFlag(u32 type) : m_flag(_mm_cvtsi32_si128(type & 0x08000000)) {}
    FORCEINLINE explicit operator bool() const { return _mm_cvtsi128_si32(m_flag) != 0; }

private:
    __m128i m_flag;
};
}
