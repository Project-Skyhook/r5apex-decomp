// Source Engine networksystem: SendFormattedText implementation.
#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>

extern "C" void SendText_1402671E0(int, void*, const char*, ...);

// @decomp va=0x140310230 symbol=SendFormattedText_140310230 status=cleaned name=SendFormattedText subsys=network
extern "C" DECOMP_NOINLINE void SendFormattedText_140310230(void*, int channel, void* address, const char* format, ...)
{
    char text[1024];
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    if (count < 0 || count >= 1024)
        text[sizeof(text) - 1] = 0;

    SendText_1402671E0(channel, address, "%c%s", 0x4b, text);
}
