// Engine core: removes an element from an integer CUtlVector.
#include "tier0/platform.h"

namespace
{
struct IntVector
{
    int* items;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

extern "C" void MoveMemory_14119E100(void*, const void*, size_t);
}

// @decomp va=0x140222970 symbol=IntVector_Remove_140222970 status=cleaned name=IntVector_Remove subsys=engine_core
extern "C" DECOMP_NOINLINE void IntVector_Remove_140222970(IntVector* vector, int index)
{
    const ptrdiff_t item = index;
    const int count = vector->count;
    const ptrdiff_t remaining = count - index - 1;
    if (remaining > 0)
    {
        int* items = vector->items;
        MoveMemory_14119E100(items + item, items + (index + 1), remaining * sizeof(*items));
        --vector->count;
    }
    else
        vector->count = count - 1;
}
