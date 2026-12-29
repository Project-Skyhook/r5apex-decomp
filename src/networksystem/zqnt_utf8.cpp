// Network: UTF-8 encoding helper.
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x1402f3360 symbol=EncodeUtf8_1402F3360 status=cleaned name=EncodeUtf8 subsys=network
extern "C" DECOMP_NOINLINE int EncodeUtf8_1402F3360(unsigned codePoint, byte* output)
{
    if (codePoint <= 0x7f)
    {
        output[0] = static_cast<byte>(codePoint);
        return 1;
    }

    const byte tail = (codePoint & 0x3f) | 0x80;
    const unsigned next = codePoint >> 6;
    if (codePoint <= 0x7ff)
    {
        output[1] = tail;
        output[0] = static_cast<byte>(next | 0xc0);
        return 2;
    }

    const unsigned upper = codePoint >> 12;
    const byte middle = (next & 0x3f) | 0x80;
    if (codePoint <= 0xffff)
    {
        output[1] = middle;
        output[0] = static_cast<byte>(upper | 0xe0);
        output[2] = tail;
        return 3;
    }

    output[2] = middle;
    output[0] = static_cast<byte>((codePoint >> 18) | 0xf0);
    output[1] = (upper & 0x3f) | 0x80;
    output[3] = tail;
    return 4;
}
