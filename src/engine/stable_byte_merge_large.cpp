// Source Engine: Performs a stable merge over sorted byte ranges using scratch storage.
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

extern "C" void MergeRanges_140228970(u8*, u8*, u8*, s64, s64, Scratch&, Compare);

// @decomp va=0x1402277f0 symbol=Merge_1402277F0 status=cleaned name=StableByteMerge subsys=engine_core
extern "C" DECOMP_NOINLINE void Merge_1402277F0(u8* first, u8* mid, u8* last, s64 left, s64 right, Scratch& scratch, Compare compare)
{
    if (mid == last)
        return;
    for (;;)
    {
        if (first == mid)
            return;
        if (compare(*mid, *first))
            break;
        ++first;
        --left;
    }
    u8* highest = mid - 1;
    do
    {
        --last;
        --right;
        if (mid == last)
        {
            u8 value = *mid;
            ++last;
            s64 n = mid - first;
            last -= n;
            memmove(last, first, n);
            *first = value;
            return;
        }
    } while (!compare(*last, *highest));
    ++last;
    ++right;
    if (left == 1)
    {
        u8 value = *first;
        s64 n = last - mid;
        memmove(first, mid, n);
        first[n] = value;
        return;
    }
    MergeRanges_140228970(first, mid, last, left, right, scratch, compare);
}
