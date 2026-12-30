#include "tier1/utlvector.h"

extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

// @decomp va=0x1404e1c40 symbol=UtlVector16_ShiftElementsLeft status=cleaned name=CUtlVector16::ShiftElementsLeft
extern "C" DECOMP_NOINLINE void UtlVector16_ShiftElementsLeft(CUtlVector<u16>* vec, int first, int count)
{
    s64 tail = vec->Count() - first - count;
    if (tail > 0 && count > 0)
    {
        u16* data = vec->Base();
        MoveBytes_14119E100(data + first, data + (first + count), tail * sizeof(u16));
    }
}
