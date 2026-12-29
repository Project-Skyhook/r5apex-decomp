// Source Engine materialsystem: UTF8_CopyTail implementation.
#include "tier0/platform.h"

#include <string.h>

// @decomp va=0x1404370f0 symbol=UTF8_CopyTail_1404370F0 status=cleaned name=UTF8_CopyTail subsys=rendering
extern "C" DECOMP_NOINLINE size_t UTF8_CopyTail_1404370F0(char* dest, const char* text, size_t capacity)
{
    const size_t length = strlen(text);
    const size_t limit = capacity - 1;
    if (length <= limit)
    {
        memcpy(dest, text, length + 1);
        return length;
    }
    text += length - limit;
    u32 skip = 0;
    while ((text[skip] & 0xc0) == 0x80)
        ++skip;
    memcpy(dest, text + skip, capacity - skip);
    return limit - skip;
}
