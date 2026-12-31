#include "tier0/platform.h"
#include <string.h>
#include "tier0/pointer_bits.h"

extern "C" const char* FindLastChar_14119ea10(const char*, int);
extern "C" char* FindChar_14119e744(char*, int);

namespace
{
FORCEINLINE const char* FindFileName(const char* path)
{
    const char* separator = FindLastChar_14119ea10(path, '\\');
    const char* slash = FindLastChar_14119ea10(path, '/');
    if (slash > separator)
        separator = slash;
    if (separator)
        ++separator;
    else
        separator = path;
    return separator;
}
}

// @decomp va=0x1402bf090 symbol=CopyFileStem_1402BF090 status=cleaned name=CopyFileStem subsys=network
extern "C" DECOMP_NOINLINE void CopyFileStem_1402BF090(const char* path, char* name, int capacity)
{
    // Capacity includes the terminator and must be positive.
    auto* suffix = FindFileName(path);
    auto* dest = PointerOps::ThroughSimd(name);
    strncpy(dest, suffix, capacity);
    if (capacity > 0)
        dest[capacity - 1] = '\0';
    char* extension = FindChar_14119e744(dest, '.');
    if (extension)
        *extension = '\0';
}
