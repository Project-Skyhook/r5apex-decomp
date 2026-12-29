// Source Engine engine: FormatTemporaryString and CEngineClient::FormatTemporaryClientString helpers.
#include "tier0/platform.h"
#include <stdarg.h>

extern "C" u64* PrintfOptions_1401B5A00();
extern "C" int Vsnprintf_1411ABF48(u64, char*, size_t, const char*, void*, va_list);

static FORCEINLINE int FormatTemporary(const char* message, va_list arguments)
{
    char buffer[4096];
    const u64 options = *PrintfOptions_1401B5A00() | 1;
    return Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, arguments);
}

// @decomp va=0x1402159a0 symbol=FormatTemporaryString_1402159A0 status=cleaned name=FormatTemporaryString subsys=engine_core
extern "C" DECOMP_NOINLINE int FormatTemporaryString_1402159A0(const char* format, ...)
{
    const char* message = format;
    va_list args;
    va_start(args, format);
    char buffer[4096];
    auto savedArgs = args;
    const u64 options = *PrintfOptions_1401B5A00() | 1;
    int count = Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, savedArgs);
    va_end(args);
    return count;
}

// @decomp va=0x1402044d0 symbol=FormatTemporaryClientString_1402044D0 status=cleaned name=CEngineClient::FormatTemporaryClientString subsys=engine_core
extern "C" DECOMP_NOINLINE int FormatTemporaryClientString_1402044D0(void*, uintptr_t, const char* format, ...)
{
    const char* message = format;
    va_list args;
    va_start(args, format);
    char buffer[4096];
    const auto savedArgs = args;
    const u64 options = *PrintfOptions_1401B5A00() | 1;
    int count = Vsnprintf_1411ABF48(options, buffer, sizeof(buffer), message, nullptr, savedArgs);
    va_end(args);
    return count;
}
