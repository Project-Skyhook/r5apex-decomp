// Engine core: formats text according to active option flags.
#include "tier0/platform.h"
#include <stdarg.h>

extern "C" u64 *GetOptions_1401B5A00();
extern "C" int Vsnprintf_1411ABF48(u64, char *, size_t, const char *, void *, va_list);

// @decomp va=0x1401dbd00 symbol=FormatText_1401DBD00 status=cleaned name=FormatText subsys=engine_core
extern "C" NOINLINE int FormatText_1401DBD00(char *buffer, const char *format, ...)
{
    const char *message = format;
    va_list args;
    va_start(args, format);
    const auto savedArgs = args;
    const u64 options = *GetOptions_1401B5A00() | 1;
    int count = Vsnprintf_1411ABF48(options, buffer, size_t(-1), message, nullptr, savedArgs);
    va_end(args);
    return count < 0 ? -1 : count;
}
