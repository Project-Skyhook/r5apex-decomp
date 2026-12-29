// Source Engine tier1: V_FixDoubleSlashes, V_UnqualifiedFileName, and V_AppendSlash implementations.
#include "tier0/platform.h"
#include <string.h>

// @decomp va=0x14047d0f0 symbol=V_FixDoubleSlashes status=cleaned name=V_FixDoubleSlashes subsys=engine_core
extern "C" DECOMP_NOINLINE void V_FixDoubleSlashes(char* path)
{
    ptrdiff_t length = strlen(path);
    for (ptrdiff_t i = 1; i < length - 1; ++i)
    {
        if ((path[i] == '/' || path[i] == '\\') &&
            (path[i + 1] == '/' || path[i + 1] == '\\'))
        {
            memmove(path + i, path + i + 1, length - i);
            --length;
        }
    }
}

// @decomp va=0x14047d280 symbol=V_UnqualifiedFileName status=cleaned name=V_UnqualifiedFileName subsys=engine_core
extern "C" DECOMP_NOINLINE const char* V_UnqualifiedFileName(const char* path)
{
    if (!path || !*path)
        return path;
    const char* name = path + strlen(path) - 1;
    while (name > path && name[-1] != '\\' && name[-1] != '/')
        --name;
    return name;
}

extern "C" void Error_140464C60(const char*, ...);

// @decomp va=0x14047d470 symbol=V_AppendSlash status=cleaned name=V_AppendSlash subsys=engine_core
extern "C" DECOMP_NOINLINE void V_AppendSlash(char* path, ptrdiff_t capacity)
{
    const ptrdiff_t length = strlen(path);
    if (length > 0 && path[length - 1] != '\\' && path[length - 1] != '/')
    {
        if (length + 1 >= capacity)
            Error_140464C60("V_AppendSlash: ran out of space on %s.", path);
        path[length] = '\\';
        path[length + 1] = 0;
    }
}
