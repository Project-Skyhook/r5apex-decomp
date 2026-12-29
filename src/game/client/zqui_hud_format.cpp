// Source Engine tier1: FormatTemp implementation.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>

extern "C" int g_formatIndex_1696E9C74;
extern "C" char g_formatText_16A2F82A0[4][1024];

// @decomp va=0x1409a0210 symbol=FormatTemp_1409A0210 status=cleaned name=FormatTemp subsys=hud_and_rui
extern "C" DECOMP_NOINLINE char* FormatTemp_1409A0210(const char* fmt, ...)
{
    g_formatIndex_1696E9C74 = (g_formatIndex_1696E9C74 + 1) % 4;
    char* dst = g_formatText_16A2F82A0[g_formatIndex_1696E9C74];
    va_list args;
    va_start(args, fmt);
    int length = _vsnprintf(dst, 1024, fmt, args);
    va_end(args);
    if (unsigned(length) > 1023)
        dst[1023] = 0;
    return g_formatText_16A2F82A0[g_formatIndex_1696E9C74];
}
