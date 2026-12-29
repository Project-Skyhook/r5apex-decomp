// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine tier1: V_pretifymem implementation.
#include "tier0/platform.h"
#include <math.h>
#include <string.h>

extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" size_t g_MemBufferIndex_16A289BB0;
extern "C" char g_MemBuffers_16A289FC0[8][64];

// @decomp va=0x14047cd00 symbol=V_pretifymem status=cleaned name=V_pretifymem subsys=engine_core
extern "C" DECOMP_NOINLINE char* V_pretifymem(float value, int decimals, bool binary)
{
    const float kb = binary ? 1024.f : 1000.f;
    const float mb = kb * kb;
    const float gb = mb * kb;
    const float tb = gb * kb;
    char* out = g_MemBuffers_16A289FC0[g_MemBufferIndex_16A289BB0];
    g_MemBufferIndex_16A289BB0 = (g_MemBufferIndex_16A289BB0 + 1) & 7;

    const char* unit;
    if (value > tb)
    {
        value /= tb;
        unit = binary ? "TiB" : "TB";
    }
    else if (value > gb)
    {
        value /= gb;
        unit = binary ? "GiB" : "GB";
    }
    else if (value > mb)
    {
        value /= mb;
        unit = binary ? "MiB" : "MB";
    }
    else if (value > kb)
    {
        value /= kb;
        unit = binary ? "KiB" : "KB";
    }
    else
        unit = "bytes";

    char text[64];
    if (float(fabs(double(value - int(value)))) < 0.00001)
        Format_14047CBE0(text, sizeof(text), "%i %s", int(value), unit);
    else
    {
        char fmt[32];
        Format_14047CBE0(fmt, sizeof(fmt), "%%.%if %s", decimals > 0 ? decimals : 0, unit);
        Format_14047CBE0(text, sizeof(text), fmt, value);
    }

    char* src = text;
    char* dst = out;
    char* dot = strstr(src, ".");
    if (!dot)
        dot = strstr(src, " ");
    ptrdiff_t pos = dot - src - 3;
    while (*src)
    {
        if (pos >= 0 && pos % 3 == 0 && dst != out)
            *dst++ = ',';
        *dst = *src++;
        --pos;
        ++dst;
    }
    *dst = 0;
    return out;
}
