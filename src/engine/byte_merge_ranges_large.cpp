// Source Engine: Buffered in-place merge and rotate-merge helpers for byte arrays.

#include "tier0/platform.h"
#include <algorithm>

using Scratch = std::_Temporary_buffer<u8>;
using Compare = std::less<u8>;

extern "C" void RotateAndMerge_140229070(u8*, u8*, u8*, s64, s64, Scratch&, Compare, u8*, u8*, s64, s64);

// @decomp va=0x140228970 symbol=MergeRanges_140228970 status=cleaned name=MergeRanges_140228970 subsys=engine_core
extern "C" DECOMP_NOINLINE void MergeRanges_140228970(u8* first, u8* mid, u8* last, s64 left, s64 right, Scratch& scratch, Compare compare)
{
    s64 capacity = scratch._Capacity;
    if (left <= right && left <= capacity)
        std::_Inplace_merge_buffer_left(first, mid, last, left, scratch, compare);
    else if (right <= capacity)
        std::_Inplace_merge_buffer_right(first, mid, last, right, scratch, compare);
    else if (left <= right)
    {
        s64 half = left >> 1;
        u8* split = first + half;
        u8* match = std::lower_bound(mid, last, *split, compare);
        RotateAndMerge_140229070(first, mid, last, left, right, scratch, compare, split, match, half, match - mid);
    }
    else
    {
        s64 half = right >> 1;
        u8* split = mid + half;
        u8* match = std::upper_bound(first, mid, *split, compare);
        RotateAndMerge_140229070(first, mid, last, left, right, scratch, compare, match, split, match - first, half);
    }
}

extern "C" void Merge_1402277F0(u8*, u8*, u8*, s64, s64, Scratch&, Compare);

// @decomp va=0x140229070 symbol=RotateAndMerge_140229070 status=cleaned name=RotateAndMerge_140229070 subsys=engine_core
extern "C" DECOMP_NOINLINE void RotateAndMerge_140229070(u8* first, u8* mid, u8* last, s64 left, s64 right, Scratch& scratch, Compare compare,
    u8* splitLeft, u8* splitRight, s64 leftPrefix, s64 rightPrefix)
{
    u8* center = std::_Buffered_rotate_unchecked(splitLeft, mid, splitRight, left - leftPrefix, rightPrefix, scratch);
    Merge_1402277F0(first, splitLeft, center, leftPrefix, rightPrefix, scratch, compare);
    Merge_1402277F0(center, splitRight, last, left - leftPrefix, right - rightPrefix, scratch, compare);
}
