// Source Engine tier1: StringToInt4 implementation.
#include "tier0/platform.h"

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" int ToInt_1411ADD80(const char*);

// @decomp va=0x14047d7f0 symbol=StringToInt4_14047D7F0 status=cleaned name=StringToInt4 subsys=engine_core
extern "C" DECOMP_NOINLINE void StringToInt4_14047D7F0(int* values, int, const char* input)
{
    char text[128];
    CopyText_1411BD6D0(text, input, sizeof(text));
    text[127] = 0;
    char* cursor = text;
    char* start = text;
    ptrdiff_t i;
    for (i = 0; i < 4; ++i)
    {
        values[i] = ToInt_1411ADD80(start);
        while (*cursor && *cursor != ' ')
            ++cursor;
        if (!*cursor)
            break;
        start = ++cursor;
    }
    for (++i; i < 4; ++i)
        values[i] = 0;
}
