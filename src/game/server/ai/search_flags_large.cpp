// Server AI search flag string parser.
#include <intrin.h>
#include <malloc.h>
#include <string.h>

// @decomp va=0x140efc1c0 symbol=AI_ParseSearchFlags_140EFC1C0 status=cleaned name=AI_ParseSearchFlags subsys=ai_and_nav
extern "C" __declspec(noinline) unsigned AI_ParseSearchFlags_140EFC1C0(const char* text, __int64 length)
{
    __int64 size = length + 1;
    char* token = static_cast<char*>(_alloca(size));
    __int64 n = _mm_cvtsi128_si64(_mm_cvtsi64_si128(size));
    strncpy(token, text, size);
    if (size > 0)
        token[n - 1] = 0;
    _strlwr(token);
    if (strstr("none", token))
        return 0;
    unsigned flags = 0;
    if (strstr("visible", token))
        flags |= 1;
    if (strstr("nearest", token))
        flags |= 2;
    if (strstr("random", token))
        flags |= 4;
    if ((flags & 6) == 6)
        flags &= ~4u;
    return flags;
}
