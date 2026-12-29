// Source Engine tier1: V_snprintf, V_snwprintf, and V_snprintfTruncated implementations.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>

// @decomp va=0x14047cbe0 symbol=Format_14047CBE0 status=cleaned name=V_snprintf subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t Format_14047CBE0(char* dst, ptrdiff_t capacity, const char* format, ...)
{
    if (capacity <= 0)
        return 0;
    va_list args;
    va_start(args, format);
    ptrdiff_t length = _vsnprintf(dst, capacity, format, args);
    va_end(args);
    if (length < 0 || length >= capacity)
    {
        length = capacity - 1;
        dst[length] = 0;
    }
    return length;
}

// @decomp va=0x14047cac0 symbol=FormatWide_14047CAC0 status=cleaned name=V_snwprintf subsys=engine_core
extern "C" DECOMP_NOINLINE ptrdiff_t FormatWide_14047CAC0(wchar_t* dst, ptrdiff_t capacity, const wchar_t* format, ...)
{
    if (capacity <= 0)
        return 0;
    va_list args;
    va_start(args, format);
    ptrdiff_t length = _vsnwprintf(dst, capacity, format, args);
    va_end(args);
    if (length < 0 || length >= capacity)
    {
        length = capacity - 1;
        dst[length] = 0;
    }
    return length;
}

// @decomp va=0x14047cb50 symbol=FormatTruncated_14047CB50 status=cleaned name=V_snprintfTruncated subsys=engine_core
extern "C" DECOMP_NOINLINE bool FormatTruncated_14047CB50(char* dst, ptrdiff_t capacity, const char* format, ...)
{
    if (capacity <= 0)
        return true;
    va_list args;
    va_start(args, format);
    ptrdiff_t length = _vsnprintf(dst, capacity, format, args);
    va_end(args);
    if (length < 0 || length >= capacity)
    {
        dst[capacity - 1] = 0;
        return true;
    }
    return false;
}
