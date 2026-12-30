#include "tier0/platform.h"
#include <stdarg.h>

namespace
{
struct Output
{
    void* stream;
    bool reserved;
    bool echo;
};
extern "C" u64* PrintfOptions_1401B5A00();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);
extern "C" int WriteString_1411AC6DC(const char*, void*);
extern "C" void Warning(int, const char*, ...);
}

// @decomp va=0x14045e9a0 symbol=Output_Print_14045E9A0 status=cleaned name=Output_Print subsys=engine_core
extern "C" DECOMP_NOINLINE void Output_Print_14045E9A0(Output* self, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    char buffer[2048];
    const char* message = format;
    va_list arguments = args;
    const u64 options = *PrintfOptions_1401B5A00() | 2;
    Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, arguments);
    va_end(args);
    if (self->stream)
        WriteString_1411AC6DC(buffer, self->stream);
    if (self->echo)
        Warning(1, "%s", buffer);
}
