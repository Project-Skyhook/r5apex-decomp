// Source Engine materialsystem: RSON_ReportErrorLocation implementation.
#include "tier0/platform.h"

extern "C" const char* FormatLocation_140437B60(const char*, ...);

// @decomp va=0x140444af0 symbol=RSON_ReportErrorLocation status=cleaned name=RSON_ReportErrorLocation subsys=rendering
extern "C" DECOMP_NOINLINE const char* RSON_ReportErrorLocation(const char* path, const char* text, u32 offset)
{
    u32 line = 1;
    u32 column = 1;
    for (u32 pos = 0; pos != offset; ++pos)
    {
        const char ch = text[pos];
        if (ch == '\n')
        {
            ++line;
            column = 1;
        }
        else if (ch == '\t')
        {
            column = (column & ~3u) + 5;
        }
        else
        {
            ++column;
        }
    }
    return FormatLocation_140437B60("%s(%u,%u)", path, line, column);
}
