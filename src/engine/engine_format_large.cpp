// Source Engine: Rotating 8x512 temp-string formatter and bounded vsnprintf wrapper.

#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>

extern "C" int g_formatIndex_1696A9BEC;
extern "C" char g_formatText_16992B820[8][512];
extern "C" unsigned g_overflows_1696A9C00;

// @decomp va=0x140210860 symbol=FormatTemp_140210860 status=cleaned name=FormatTemp_140210860 subsys=engine_core
extern "C" DECOMP_NOINLINE char* FormatTemp_140210860(const char* fmt, ...)
{
    g_formatIndex_1696A9BEC = (g_formatIndex_1696A9BEC + 1) % 8;
    char* dst = g_formatText_16992B820[g_formatIndex_1696A9BEC];
    va_list args;
    va_start(args, fmt);
    int length = _vsnprintf(dst, 512, fmt, args);
    va_end(args);
    if (unsigned(length) > 511)
        dst[511] = 0;
    return g_formatText_16992B820[g_formatIndex_1696A9BEC];
}


static FORCEINLINE bool TryFormat(char* dst, s64 capacity, const char* fmt, va_list args)
{
    if (capacity <= 0)
        return true;
    s64 length = _vsnprintf(dst, capacity, fmt, args);
    if (length < 0 || length >= capacity)
    {
        dst[capacity - 1] = 0;
        return true;
    }
    return false;
}

// @decomp va=0x1401fd7e0 symbol=FormatBounded_1401FD7E0 status=cleaned name=FormatBounded_1401FD7E0 subsys=engine_core
extern "C" DECOMP_NOINLINE void FormatBounded_1401FD7E0(char* dst, s64 size, bool allowTruncate, const char* fmt, va_list args)
{
    bool overflow = TryFormat(dst, size - 1, fmt, args);
    dst[size - 1] = 0;
    if (overflow && !allowTruncate && g_overflows_1696A9C00 < 5)
        ++g_overflows_1696A9C00;
}
