// Source Engine materialsystem: UTF8_TruncatePartial implementation.
#include "tier0/platform.h"

// @decomp va=0x140437f50 symbol=UTF8_TruncatePartial_140437F50 status=cleaned name=UTF8_TruncatePartial subsys=rendering
extern "C" DECOMP_NOINLINE char* UTF8_TruncatePartial_140437F50(size_t length, char* text)
{
    if (text)
    {
        char* last = text + (length - 1);
        u32 continuation = 0;
        while ((static_cast<byte>(last[-static_cast<size_t>(continuation)]) & 0xc0) == 0x80)
            ++continuation;
        char* lead = last - continuation;
        const u32 required = (0xe5000000u >> ((static_cast<byte>(*lead) >> 3) & 0x1e)) & 3;
        if (continuation != required)
        {
            *lead = 0;
            text -= continuation;
        }
    }
    return text;
}
