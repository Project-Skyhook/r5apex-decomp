#include "tier0/platform.h"
#include <intrin.h>
#include "tier1/utlvector.h"

namespace
{
extern "C" void* Move_14119E100(void*, const void*, size_t);
}

// @decomp va=0x1404e1a90 symbol=TextBuffer_RemoveRange status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextBuffer_RemoveRange(CUtlVector<u16>* chars, int index, int count)
{
    s64 dest = index;
    int afterInput = index + count;
    unsigned afterBits;
    _addcarry_u32(0, static_cast<unsigned>(afterInput), 0, &afterBits);
    int after = static_cast<int>(afterBits);
    s64 tail = chars->m_Size - index - count;
    if (tail > 0 && count > 0)
        Move_14119E100(chars->Base() + dest, chars->Base() + after, size_t(tail) * 2);
    chars->m_Size -= count;
}
