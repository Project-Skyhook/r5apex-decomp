// Source Engine: Looks up a named weapon table entry and dispatches it with context.
#include "tier0/platform.h"

namespace WeaponNameLookup
{
struct Entry
{
    u64 hash;
    u32 next;
    u32 pad;
    float value;
    u32 reserved;
};
struct Table
{
    u8 reserved[0x410];
    Entry entries[(0x24a310 - 0x410) / sizeof(Entry)];

    u32 buckets[8192];
};
extern Table g_Table_165E58260;
extern "C" void Apply_14103DA70(u64, void*, float, void*);
}
using namespace WeaponNameLookup;

// @decomp va=0x14103fc40 symbol=Weapon_LookupName_14103FC40 status=cleaned name=Weapon_LookupName subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_LookupName_14103FC40(void* self, const char* name, void*, void* context)
{
    u64 hash = 0xcbf29ce484222325ull;
    while (*name)
    {
        u8 c = *name;
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
        else if (c == '.')
            c = '_';
        hash = hash * 0x100000001b3ull ^ c;
        ++name;
    }

    const Table& table = g_Table_165E58260;
    const Entry* entry = &table.entries[table.buckets[hash & 0x1fff]];
    while (entry->hash != hash)
    {
        if (!entry->next)
            return Apply_14103DA70(hash, self, -1.0f, context);
        entry = &table.entries[entry->next];
    }
    Apply_14103DA70(hash, self, entry->value, context);
}
