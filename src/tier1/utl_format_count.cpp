#include "tier0/platform.h"
#include <cstdarg>

extern "C" int V_vsnprintf_CRT(char*, size_t, const char*, va_list);

// @decomp va=0x14022f1c0 symbol=FormatCount_Dynamic status=cleaned name=FormatCount_Dynamic subsys=engine_core
extern "C" DECOMP_NOINLINE size_t FormatCount_Dynamic(char* buffer, size_t capacity, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    if (!capacity)
    {
        va_end(args);
        return 0;
    }
    int count = V_vsnprintf_CRT(buffer, capacity, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= capacity)
    {
        buffer[capacity - 1] = 0;
        return capacity - 1;
    }
    return count;
}

// @decomp va=0x140269ca0 symbol=FormatCount_64 status=cleaned name=FormatCount_64 subsys=engine_core
extern "C" DECOMP_NOINLINE size_t FormatCount_64(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = V_vsnprintf_CRT(buffer, 64, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 64)
    {
        buffer[64 - 1] = 0;
        return 64 - 1;
    }
    return count;
}

// @decomp va=0x14029a840 symbol=FormatCount_256 status=cleaned name=FormatCount_256 subsys=engine_core
extern "C" DECOMP_NOINLINE size_t FormatCount_256(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = V_vsnprintf_CRT(buffer, 256, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 256)
    {
        buffer[256 - 1] = 0;
        return 256 - 1;
    }
    return count;
}

// @decomp va=0x1404487e0 symbol=FormatCount_512 status=cleaned name=FormatCount_512 subsys=engine_core
extern "C" DECOMP_NOINLINE size_t FormatCount_512(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = V_vsnprintf_CRT(buffer, 512, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 512)
    {
        buffer[512 - 1] = 0;
        return 512 - 1;
    }
    return count;
}

extern "C" size_t V_strnlen_140437F50(const char*, size_t);

// @decomp va=0x1402f33e0 symbol=FormatCount_Trimmed status=cleaned name=FormatCount_Trimmed subsys=network
extern "C" DECOMP_NOINLINE size_t FormatCount_Trimmed(char* buffer, size_t capacity, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    if (!capacity)
    {
        va_end(args);
        return 0;
    }
    int count = V_vsnprintf_CRT(buffer, capacity, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= capacity)
    {
        const size_t last = capacity - 1;
        buffer[last] = 0;
        return V_strnlen_140437F50(buffer, last);
    }
    return count;
}
