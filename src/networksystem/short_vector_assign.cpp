#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct ShortVector
{
    u16* data;
    ptrdiff_t capacity;
    ptrdiff_t growSize;
    int count;
};

extern "C" void GrowShortVector_1401EA950(ShortVector*, ptrdiff_t);
}

// @decomp va=0x1403166f0 symbol=AssignShortVector_1403166F0 status=cleaned subsys=network
extern "C" DECOMP_NOINLINE ShortVector* AssignShortVector_1403166F0(ShortVector* destination, const ShortVector* source)
{
    const int count = source->count;
    destination->count = 0;
    if (count != 0)
    {
        const ptrdiff_t growBy = static_cast<ptrdiff_t>(count) - destination->capacity;
        int previous = 0;
        if (growBy > 0)
        {
            GrowShortVector_1401EA950(destination, growBy);
            previous = destination->count;
        }

        u64 liveBits;
        _addcarry_u64(0, static_cast<u64>(static_cast<ptrdiff_t>(previous)), 0, &liveBits);
        const ptrdiff_t live = static_cast<ptrdiff_t>(liveBits);
        destination->count = previous + count;
        if (previous > 0 && count > 0)
            memmove(destination->data + count, destination->data, live * sizeof(u16));
    }

    for (ptrdiff_t i = 0; i < static_cast<ptrdiff_t>(count); ++i)
        destination->data[i] = source->data[i];

    return destination;
}
