// Source Engine: Two-way sorted byte-range merge outputs into a temporary buffer iterator or raw array.

#include "tier0/platform.h"
#include <algorithm>

using ByteBuffer = std::_Temporary_range<u8>;
using Append = std::back_insert_iterator<ByteBuffer>;

// @decomp va=0x140228e80 symbol=MergeToBuffer_140228E80 status=cleaned name=MergeToBuffer_140228E80 subsys=engine_core
extern "C" DECOMP_NOINLINE Append* MergeToBuffer_140228E80(Append* result, u8* first, u8* end, u8* other, u8* last, Append out)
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
    out = std::_Move_unchecked(other, last, out);
    *result = out;
    return result;
}

// @decomp va=0x140228fa0 symbol=MergeToArray_140228FA0 status=cleaned name=MergeToArray_140228FA0 subsys=engine_core
extern "C" DECOMP_NOINLINE u8* MergeToArray_140228FA0(u8* first, u8* end, u8* other, u8* last, u8* out)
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
    out = std::_Move_unchecked(other, last, out);
    return out;
}
