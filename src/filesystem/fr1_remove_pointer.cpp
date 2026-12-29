// Source Engine filesystem: PointerVector_Remove implementation.
#include "tier0/platform.h"

namespace
{
struct PointerVector
{
    void** items;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

extern "C" void MoveMemory_14119E100(void*, const void*, size_t);
}

// @decomp va=0x14038d5c0 symbol=PointerVector_Remove_14038D5C0 status=cleaned name=PointerVector_Remove subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void PointerVector_Remove_14038D5C0(PointerVector* vector, int index)
{
    const ptrdiff_t item = index;
    const int count = vector->count;
    const ptrdiff_t remaining = count - index - 1;
    if (remaining > 0)
    {
        void** items = vector->items;
        MoveMemory_14119E100(items + item, items + (index + 1), remaining * sizeof(*items));
        --vector->count;
    }
    else
        vector->count = count - 1;
}
