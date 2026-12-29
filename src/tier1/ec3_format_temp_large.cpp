// Source Engine tier1: FormatTemp implementation.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>

extern "C" int g_formatIndex_1696CC588;
extern "C" char g_formatText_16A184D30[8][512];

// @decomp va=0x14044b9f0 symbol=FormatTemp_14044B9F0 status=cleaned name=FormatTemp subsys=engine_core
extern "C" DECOMP_NOINLINE char* FormatTemp_14044B9F0(const char* fmt, ...)
{
    g_formatIndex_1696CC588 = (g_formatIndex_1696CC588 + 1) % 8;
    char* dst = g_formatText_16A184D30[g_formatIndex_1696CC588];
    va_list args;
    va_start(args, fmt);
    int length = _vsnprintf(dst, 512, fmt, args);
    va_end(args);
    if (unsigned(length) > 511)
        dst[511] = 0;
    return g_formatText_16A184D30[g_formatIndex_1696CC588];
}
