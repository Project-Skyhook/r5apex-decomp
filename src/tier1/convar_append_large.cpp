// Source Engine tier1: AppendFormatted implementation.
#include <intrin.h>
#include "tier0/platform.h"
#include <stdarg.h>
#include <string.h>

extern "C" u64* PrintfOptions_1401B5A00();
extern "C" int Format_1411ABF48(u64, char*, size_t, const char*, void*, va_list);
extern "C" char* Append_1411C1A80(char*, const char*, size_t);

static FORCEINLINE void FormatText(char* dest, const char* fmt, va_list args)
{
    Format_1411ABF48(*PrintfOptions_1401B5A00() | 1, dest, 1023, fmt, nullptr, args);
}

// @decomp va=0x1404707d0 symbol=AppendFormatted_1404707D0 status=cleaned name=AppendFormatted subsys=engine_core
extern "C" DECOMP_NOINLINE void AppendFormatted_1404707D0(char* dest, size_t capacity, const char* format, ...)
{
    char text[1024];
    va_list args;
    va_start(args, format);
    FormatText(text, format, args);
    va_end(args);
    text[sizeof(text) - 1] = 0;
    size_t used = strlen(dest);
    size_t count = strlen(text);
    if (used + _mm_cvtsi128_si64(_mm_cvtsi64_si128(count)) >= capacity)
        count = capacity - used - 1;
    if (count)
        Append_1411C1A80(dest, text, count)[capacity - 1] = 0;
}
