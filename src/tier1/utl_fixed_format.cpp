// @decomp-flags /d2SSAOptimizer-
// Source Engine tier1: fixed-capacity formatted string helpers across engine subsystems.
#include "tier0/platform.h"
#include <cstdarg>

extern "C" int FormatV_1402292C0(char*, size_t, const char*, va_list);

// @decomp va=0x140222150 symbol=FormatString_8_140222150 status=cleaned name=FormatString_8 subsys=engine_core
extern "C" DECOMP_NOINLINE char* FormatString_8_140222150(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = FormatV_1402292C0(buffer, 8, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 8)
    {
        buffer[7] = 0;
    }
    return buffer;
}

// @decomp va=0x14029a4d0 symbol=FormatString_256_14029A4D0 status=cleaned name=FormatString_256 subsys=engine_core
extern "C" DECOMP_NOINLINE char* FormatString_256_14029A4D0(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = FormatV_1402292C0(buffer, 256, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 256)
    {
        buffer[255] = 0;
    }
    return buffer;
}

// @decomp va=0x1403280d0 symbol=FormatString_32_1403280D0 status=cleaned name=FormatString_32 subsys=network
extern "C" DECOMP_NOINLINE char* FormatString_32_1403280D0(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = FormatV_1402292C0(buffer, 32, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 32)
    {
        buffer[31] = 0;
    }
    return buffer;
}

// @decomp va=0x140362950 symbol=FormatString_260_140362950 status=cleaned name=FormatString_260 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE char* FormatString_260_140362950(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = FormatV_1402292C0(buffer, 260, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 260)
    {
        buffer[259] = 0;
    }
    return buffer;
}

// @decomp va=0x1403f4910 symbol=FormatString_1024_1403F4910 status=cleaned name=FormatString_1024 subsys=rendering
extern "C" DECOMP_NOINLINE char* FormatString_1024_1403F4910(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = FormatV_1402292C0(buffer, 1024, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 1024)
    {
        buffer[1023] = 0;
    }
    return buffer;
}

// @decomp va=0x140709320 symbol=FormatString_74_140709320 status=cleaned name=FormatString_74 subsys=client_entities
extern "C" DECOMP_NOINLINE char* FormatString_74_140709320(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = FormatV_1402292C0(buffer, 74, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 74)
    {
        buffer[73] = 0;
    }
    return buffer;
}

// @decomp va=0x1407094f0 symbol=FormatString_64_1407094F0 status=cleaned name=FormatString_64 subsys=client_entities
extern "C" DECOMP_NOINLINE char* FormatString_64_1407094F0(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = FormatV_1402292C0(buffer, 64, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 64)
    {
        buffer[63] = 0;
    }
    return buffer;
}
