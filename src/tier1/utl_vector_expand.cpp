#include <intrin.h>
#include "tier1/utlvector.h"

namespace
{
extern "C" void UtlMem2_Grow_1401EA950(CUtlMemory<u16>*, s64);
extern "C" void* Memmove_14119E100(void*, const void*, size_t);
}

// @decomp va=0x1401e9760 symbol=U16Vector_ExpandTo status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void U16Vector_ExpandTo(CUtlVector<u16>* vector, int size)
{
    int old = vector->m_Size;
    if (old < size)
    {
        int count = size - old;
        if (!count)
            return;
        int actual = old;
        s64 extra = size - vector->m_Memory.NumAllocated();
        if (extra > 0)
        {
            UtlMem2_Grow_1401EA950(&vector->m_Memory, extra);
            actual = vector->m_Size;
        }
        vector->m_Size = actual + count;

        unsigned remaining;
        _subborrow_u32(0, vector->m_Size, old, &remaining);
        remaining -= count;
        s64 tail = int(remaining);
        if (tail > 0 && count > 0)
            Memmove_14119E100(vector->Base() + size, vector->Base() + old, size_t(tail) * sizeof(u16));
    }
}
