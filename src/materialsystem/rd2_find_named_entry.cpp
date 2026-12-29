// Source Engine materialsystem: FindNamedEntry implementation.
#include "tier0/platform.h"

#include <string.h>

namespace
{
struct NamedEntry
{
    const char* name;
    byte reserved[16];
    size_t capacity;
};

struct NamedArray
{
    const NamedEntry* entries;
    byte reserved[16];
    int count;
};
}

// @decomp va=0x140427480 symbol=FindNamedEntry_140427480 status=cleaned name=FindNamedEntry subsys=rendering
extern "C" DECOMP_NOINLINE int FindNamedEntry_140427480(const NamedArray& array, const char* name)
{
    for (int index = 0; index < array.count; ++index)
    {
        const NamedEntry& entry = array.entries[index];
        const char* entryName = "";
        if (entry.capacity)
            entryName = entry.name;
        if (strcmp(name, entryName) == 0)
            return index;
    }
    return -1;
}
