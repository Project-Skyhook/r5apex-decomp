#include "tier0/platform.h"
#include <cstdarg>

namespace
{
extern "C" int V_vsnprintf_1402292C0(char*, size_t, const char*, va_list);
extern "C" size_t V_strnlen_140437F50(const char*, size_t);
}

// @decomp va=0x140269cf0 symbol=FormatAppend1024_140269CF0 status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE size_t FormatAppend1024_140269CF0(char* buffer, size_t* cursor, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    char* dst = buffer + *cursor;
    size_t avail = 0x400 - *cursor;
    if (!avail)
    {
        va_end(args);
        return 0;
    }
    int count = V_vsnprintf_1402292C0(dst, avail, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= avail)
    {
        size_t last = avail - 1;
        dst[last] = 0;
        size_t n = V_strnlen_140437F50(dst, last);
        *cursor += n;
        return n;
    }
    *cursor += count;
    return count;
}
