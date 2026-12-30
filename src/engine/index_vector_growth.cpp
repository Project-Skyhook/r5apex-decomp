// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>
#include "tier1/utlvector.h"

namespace
{
extern "C" void Grow_140225F70(CUtlVector<int>*, int);
extern "C" void* Move_14119E100(void*, const void*, size_t);
}

// @decomp va=0x140222470 symbol=Engine_ExpandIndexVector status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_ExpandIndexVector(CUtlVector<int>* vector, int size)
{
    int old = vector->m_Size;
    if (old < size)
    {
        int count = size - old;
        if (!count)
            return;
        Grow_140225F70(vector, count);
        unsigned remaining;
        _subborrow_u32(0, vector->m_Size, old, &remaining);
        remaining -= count;
        s64 tail = int(remaining);
        if (tail > 0 && count > 0)
            Move_14119E100(vector->Base() + size, vector->Base() + old, size_t(tail) * 4);
    }
}
