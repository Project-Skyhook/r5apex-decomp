// Source Engine: Scratch-buffered merge sort driver for byte ranges using 32-byte insertion runs.

#include "tier0/platform.h"
#include <algorithm>
#include <new>

using Scratch = std::_Temporary_buffer<u8>;
using ByteBuffer = std::_Temporary_range<u8>;
using Append = std::back_insert_iterator<ByteBuffer>;

extern "C" void ByteInsertionSort(u8*, u8*);
// The x64 ABI passes the Append return address before the input ranges.
extern Append MergeToBuffer_140228E80(u8*, u8*, u8*, u8*, Append);
extern "C" u8* MergeToArray_140228FA0(u8*, u8*, u8*, u8*, u8*);

struct MergeWorkspace
{
    // Keep the iterator return slot and temporary range at their original stack offsets.
    u8 reserved[16];
    alignas(Append) u8 result[sizeof(Append)];
    ByteBuffer buffer;

    explicit MergeWorkspace(Scratch& scratch) : buffer(scratch) {}
};

template<typename Output>
static FORCEINLINE Output MergeComplete(u8* first, u8* end, u8* other, u8* last, Output out)
{
    if (first != end && other != last)
    {
        for (;;)
        {
            if (*other < *first)
            {
                *out = std::move(*other);
                ++out;
                if (++other == last)
                    break;
            }
            else
            {
                *out = std::move(*first);
                ++out;
                if (++first == end)
                    break;
            }
        }
    }
    out = std::_Move_unchecked(first, end, out);
    return std::_Move_unchecked(other, last, out);
}

static FORCEINLINE u8* MergeComplete(u8* first, u8* end, u8* other, u8* last, u8* out)
{
    if (first != end && other != last)
    {
        for (;;)
        {
            u8 a = *other;
            u8 b = *first;
            if (a < b)
            {
                *out = a;
                ++out;
                if (++other == last)
                    break;
            }
            else
            {
                *out = b;
                ++out;
                if (++first == end)
                    break;
            }
        }
    }
    out = std::_Move_unchecked(first, end, out);
    return std::_Move_unchecked(other, last, out);
}

static FORCEINLINE void Partial(u8* first, u8* mid, u8* last, Append out, MergeWorkspace& work)
{
    new (work.result) Append(MergeToBuffer_140228E80(first, mid, mid, last, out));
}

static FORCEINLINE void Partial(u8* first, u8* mid, u8* last, u8* out, MergeWorkspace&)
{
    MergeToArray_140228FA0(first, mid, mid, last, out);
}

template<typename Output>
static FORCEINLINE void MergePass(u8* first, u8* last, Output out, s64 width, s64 count, MergeWorkspace& work)
{
    s64 pair = width << 1;
    while (pair <= count)
    {
        u8* mid = first + width;
        u8* end = mid + width;
        out = MergeComplete(first, mid, mid, end, out);
        first = end;
        count -= pair;
    }
    if (count <= width)
        std::_Move_unchecked(first, last, out);
    else
        Partial(first, first + width, last, out, work);
}

// @decomp va=0x140227450 symbol=BufferedSort_140227450 status=cleaned name=BufferedSort_140227450 subsys=engine_core
extern "C" DECOMP_NOINLINE void BufferedSort_140227450(u8* first, u8* last, s64 count, Scratch& scratch, std::less<u8>)
{
    constexpr s64 run = 32;
    u8* cursor = first;
    for (s64 remaining = count; remaining >= run; remaining -= run)
    {
        u8* end = cursor + run;
        std::_Insertion_sort_unchecked(cursor, end, std::less<u8>{});
        cursor = end;
    }
    ByteInsertionSort(cursor, last);

    for (s64 width = run; width < count; width <<= 1)
    {
        MergeWorkspace work(scratch);
        ByteBuffer& buffer = work.buffer;
        MergePass(first, last, std::back_inserter(buffer), width, count, work);
        width <<= 1;
        MergePass(buffer._Begin(), buffer._End(), first, width, count, work);
    }
}
