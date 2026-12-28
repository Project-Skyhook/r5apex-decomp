#include "tier0/platform.h"

#include <cstdarg>

extern "C" int V_vsnprintf_CRT(char*, size_t, const char*, va_list);

// @decomp va=0x140362aa0 symbol=FormatCount_260_140362AA0 status=cleaned name=sub_140362aa0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE size_t FormatCount_260_140362AA0(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = V_vsnprintf_CRT(buffer, 260, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 260)
    {
        buffer[260 - 1] = 0;
        return 260 - 1;
    }
    return count;
}

// @decomp va=0x140698750 symbol=FormatCount_128_140698750 status=cleaned name=sub_140698750 subsys=client_entities
extern "C" DECOMP_NOINLINE size_t FormatCount_128_140698750(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = V_vsnprintf_CRT(buffer, 128, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 128)
    {
        buffer[128 - 1] = 0;
        return 128 - 1;
    }
    return count;
}
