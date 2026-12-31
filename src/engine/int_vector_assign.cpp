#include <intrin.h>
#include "tier1/utlvector.h"
#include <string.h>

namespace
{
using IntVector = CUtlVector<s32>;

extern "C" void UtlMem4_Grow(void* storage, ptrdiff_t count);
}

// @decomp va=0x1401e9470 symbol=AssignIntVector_1401E9470 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE IntVector* AssignIntVector_1401E9470(IntVector* destination, const IntVector* source)
{
    const int count = source->m_Size;
    destination->m_Size = 0;
    if (count != 0)
    {
        const ptrdiff_t growBy = static_cast<ptrdiff_t>(count) - destination->m_Memory.m_nAllocationCount;
        int previous = 0;
        if (growBy > 0)
        {
            UtlMem4_Grow(&destination->m_Memory, growBy);
            previous = destination->m_Size;
        }

        u64 liveBits;
        _addcarry_u64(0, static_cast<u64>(static_cast<ptrdiff_t>(previous)), 0, &liveBits);
        const ptrdiff_t live = static_cast<ptrdiff_t>(liveBits);
        destination->m_Size = previous + count;
        if (previous > 0 && count > 0)
            memmove(destination->m_Memory.m_pMemory + count, destination->m_Memory.m_pMemory, live * sizeof(s32));
    }

    for (ptrdiff_t i = 0; i < static_cast<ptrdiff_t>(count); ++i)
        destination->m_Memory.m_pMemory[i] = source->m_Memory.m_pMemory[i];

    return destination;
}
