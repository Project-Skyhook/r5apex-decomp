// Source Engine tier1: V_FileBase implementation.
#include "tier0/platform.h"
#include <string.h>

extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void CopyText(char* out, const char* text, ptrdiff_t size)
{
    CopyText_1411BD6D0(out, text, size);
    if (size > 0)
        out[size - 1] = 0;
}

// @decomp va=0x14047cf50 symbol=V_FileBase_14047CF50 status=cleaned name=V_FileBase subsys=engine_core
extern "C" DECOMP_NOINLINE void V_FileBase_14047CF50(const char* path, char* out, ptrdiff_t capacity)
{
    if (!*path)
    {
        *out = 0;
        return;
    }
    ptrdiff_t length = strlen(path);
    ptrdiff_t last = length - 1;
    while (last && path[last] != '.' && (path[last] != '\\' && path[last] != '/'))
        --last;
    if (path[last] != '.')
        last = length - 1;
    else
        --last;

    ptrdiff_t first = length - 1;
    while (first >= 0 && (path[first] != '\\' && path[first] != '/'))
        --first;
    if (first < 0 || (path[first] != '\\' && path[first] != '/'))
        first = 0;
    else
        ++first;
    ptrdiff_t size = last - first + 2;
    CopyText(out, path + first, size < capacity ? size : capacity);
}
