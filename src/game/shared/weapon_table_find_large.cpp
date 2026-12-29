// Source Engine: Finds an entry in a weapon lookup table by name.
#include "tier0/platform.h"
#include <string.h>

namespace WeaponTable
{
struct Entry
{
    u16 id;
    u16 name;
    u32 data;
};
struct Table
{
    u8 pad[8];
    Entry* entries;
    u8 reserved[8];
    u32 size;
    u8 pad2[8];
    u32 multiplier;
    u32 seed;
    u8 pad3[12];
    const char* names;
};
}
using namespace WeaponTable;

// @decomp va=0x140fb3e00 symbol=WeaponTable_Find_140FB3E00 status=cleaned name=WeaponTable_Find subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Entry* WeaponTable_Find_140FB3E00(const Table* __restrict table, const char* name)
{
    u32 hash = 0;
    for (const char* p = name; *p; ++p)
        hash = hash * table->multiplier + table->seed + *p;
    u32 probe = hash ^ (hash >> 4);

    const u32 mask = table->size - 1;
    Entry* entries = table->entries;
    for (;; ++probe)
    {
        Entry* entry = &entries[probe & mask];
        if (!entry->name)
            return nullptr;
        if (strcmp(name, table->names + entry->name) == 0)
            return entry;
    }
}
