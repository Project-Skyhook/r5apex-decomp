#include "tier1/utlvector.h"
#include <string.h>

namespace
{
using ByteVector = CUtlVector<byte>;
extern "C" void Grow_1401E1080(ByteVector*, int);
}

// @decomp va=0x140269670 symbol=ByteVector_CopyArray status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void ByteVector_CopyArray(ByteVector* self, const byte* src, int count)
{
    self->RemoveAll();
    if (count != 0)
    {
        Grow_1401E1080(self, count);
        ptrdiff_t tail = self->Count() - count;
        if (tail > 0 && count > 0)
            memmove(self->Base() + count, self->Base(), size_t(tail));
    }
    for (int i = 0; i < count; ++i)
        (*self)[i] = src[i];
}
