#include "tier0/platform.h"
#include <algorithm>
#include <string.h>

namespace StringOrder
{
struct Record
{
    const char* name;
    byte data[24];
};

static FORCEINLINE int CompareInline(const char* a, const char* b, size_t n)
{
    while (n--)
    {
        int x = *a++, y = *b++;
        if (x != y)
        {
            if (x >= 'a' && x <= 'z') x -= 32;
            if (y >= 'a' && y <= 'z') y -= 32;
            if (x != y)
                return x < y ? -1 : 1;
        }
        if (!x)
            return 0;
    }
    return 0;
}

extern "C" int Compare_14047C3D0(const char*, const char*, size_t);

template<bool Inline>
static FORCEINLINE bool Less(const Record& a, const Record& b)
{
    size_t left = strlen(a.name);
    size_t right = strlen(b.name);
    if (left != right)
        return left < right;
    return (unsigned)(Inline ? CompareInline(a.name, b.name, left) : Compare_14047C3D0(a.name, b.name, left)) >> 31;
}
}
using namespace StringOrder;

// @decomp va=0x14026e1b0 symbol=InsertionSort_14026E1B0 status=cleaned name=StringOrder::InsertionSort subsys=engine_core
extern "C" DECOMP_NOINLINE void InsertionSort_14026E1B0(Record* first, Record* last)
{
    if (first == last)
        return;
    for (Record* next = first + 1; next != last; ++next)
    {
        Record* hole = next;
        Record value = *hole;
        if (Less<false>(value, *first))
        {
            std::_Move_backward_unchecked(first, next, next + 1);
            *first = value;
        }
        else
        {
            for (Record* prev = hole; Less<true>(value, *--prev); hole = prev)
                *hole = *prev;
            *hole = value;
        }
    }
}
