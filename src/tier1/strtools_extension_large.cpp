// Source Engine tier1: V_StripExtension implementation.
#include "tier0/platform.h"
#include <string.h>

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

static FORCEINLINE bool Separator(char c)
{
    return c == '\\' || c == '/';
}

static FORCEINLINE void CopyText(char* out, const char* text, ptrdiff_t size)
{
    CopyText_1411BD6D0(out, text, size);
    if (size > 0)
        out[size - 1] = 0;
}

// @decomp va=0x14047d030 symbol=V_StripExtension_14047D030 status=cleaned name=V_StripExtension subsys=engine_core
extern "C" DECOMP_NOINLINE void V_StripExtension_14047D030(const char* path, char* out, ptrdiff_t size)
{
    ptrdiff_t dot = strlen(path) - 1;
    while (dot > 0 && path[dot] != '.' && (path[dot] != '/' && path[dot] != '\\'))
        --dot;
    if (dot > 0 && !Separator(path[dot]) && dot < size)
    {
        ptrdiff_t count = dot < size - 1 ? dot : size - 1;
        if (out != path)
            Copy_14119E100(out, path, count);
        out[count] = 0;
    }
    else if (out != path)
        CopyText(out, path, size);
}
