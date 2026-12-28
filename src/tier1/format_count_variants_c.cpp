#include "tier0/platform.h"
#include <cstdarg>

extern "C" int V_vsnprintf_CRT(char*, size_t, const char*, va_list);

// @decomp va=0x140950610 symbol=FormatCount_32 status=matched name=sub_140950610 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE size_t FormatCount_32(char* buffer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int count = V_vsnprintf_CRT(buffer, 32, format, args);
    va_end(args);
    if (count < 0 || static_cast<size_t>(count) >= 32)
    {
        buffer[31] = 0;
        return 31;
    }
    return count;
}
