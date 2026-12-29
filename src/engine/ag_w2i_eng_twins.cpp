// Engine core exact sscanf wrapper and wide-char copy twins.
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

extern "C" {
    void* __cdecl memmove_14119e100(void* dst, const void* src, size_t bytes); // 0x14119e100
}

extern "C" {

// @decomp va=0x1401dbd60 size=81 status=cleaned symbol=V_sscanf_1401DBD60
DECOMP_NOINLINE s32 V_sscanf_1401DBD60(const char* text, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    s32 ret = vsscanf(text, fmt, args);
    va_end(args);
    return ret;
}

} // extern "C"
