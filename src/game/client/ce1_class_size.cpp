#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CClassMap::GetClassSize.
// ---------------------------------------------------------------------------

namespace
{
struct ClassEntry
{
    void* (*create)();
    int size;
    char name[60];
};

struct ClassEntryStorage
{
    byte reserved[16];
    ClassEntry entries[1];
};

struct ClassMap
{
    byte reserved00[16];
    ClassEntryStorage* storage;
    byte reserved18[0x12];
    u16 count;
};
}

// @decomp va=0x1405c53b0 symbol=GetClassSize_1405C53B0 status=cleaned name=CClassMap::GetClassSize subsys=client_entities
extern "C" DECOMP_NOINLINE int GetClassSize_1405C53B0(const ClassMap* map, const char* name)
{
    for (ptrdiff_t i = 0; i < map->count; ++i)
    {
        const ClassEntry* entry = &map->storage->entries[static_cast<u16>(i)];
        if (entry && strcmp(entry->name, name) == 0)
            return entry->size;
    }
    return -1;
}
