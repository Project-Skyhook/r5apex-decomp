#include "tier0/platform.h"
#include <cstring>

namespace
{
extern "C" int Compare_14047C3D0(const char*, const char*, size_t);
}

// @decomp va=0x1401e8500 symbol=Path_HasBaseName status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool Path_HasBaseName(const char* path, const char* name, size_t count)
{
    size_t length = strlen(path);
    if (length < 5)
        return false;
    if (path[length - 5] != '.')
        return false;
    if (count > length - 5)
        return false;
    size_t offset = length - count;
    const char* base = path + offset;
    if (Compare_14047C3D0(base - 5, name, count))
        return false;
    return offset - 5 == 0 || base[-6] == '/' || base[-6] == '\\';
}
