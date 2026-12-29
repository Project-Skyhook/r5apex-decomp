// Source Engine: Byte insertion sort and top-level stable merge sort dispatcher.

#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Compare
{
    bool operator()(u8 a, u8 b) const { return a < b; }
};

struct Scratch
{
    u8* memory;
    s64 capacity;
};
}

extern "C" void BufferedSort_140227450(u8*, u8*, s64, Scratch&, Compare);
extern "C" void Merge_1402277F0(u8*, u8*, u8*, s64, s64, Scratch&, Compare);

// @decomp va=0x140225de0 symbol=ByteInsertionSort status=cleaned name=ByteInsertionSort subsys=engine_core
extern "C" DECOMP_NOINLINE void ByteInsertionSort(u8* first, u8* last)
{
    if (first != last)
    {
        for (u8* next = first + 1; next != last; ++next)
        {
            u8* hole = next;
            u8 value = *next;
            if (Compare{}(value, *first))
            {
                memmove(first + 1, first, next - first);
                *first = value;
            }
            else
            {
                for (u8* before = next; Compare{}(value, *--before); hole = before)
                    *hole = *before;
                *hole = value;
            }
        }
    }
}

// @decomp va=0x140225e80 symbol=ByteStableSort status=cleaned name=ByteStableSort subsys=engine_core
extern "C" DECOMP_NOINLINE void ByteStableSort(u8* first, u8* last, s64 count, Scratch& scratch, Compare compare)
{
    if (count <= 32)
        return ByteInsertionSort(first, last);
    s64 left = (count >> 1) + (count & 1);
    u8* mid = first + left;
    if (left <= scratch.capacity)
    {
        BufferedSort_140227450(first, mid, left, scratch, compare);
        BufferedSort_140227450(mid, last, count - left, scratch, compare);
    }
    else
    {
        ByteStableSort(first, mid, left, scratch, compare);
        ByteStableSort(mid, last, count - left, scratch, compare);
    }
    Merge_1402277F0(first, mid, last, left, count - left, scratch, compare);
}
