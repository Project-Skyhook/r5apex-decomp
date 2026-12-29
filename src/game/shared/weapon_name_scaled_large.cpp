// Source Engine: Looks up a hashed weapon entry by name and returns a scaled float value.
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
extern "C" void Apply_14103D4A0(u64, void*, float, float, void*);
}
using namespace WeaponNameLookup;

static FORCEINLINE const Entry* Find(u64 hash)
{
    const Table& table = g_Table_165E58260;
    const Entry* entry = &table.entries[table.buckets[hash & 0x1fff]];
    while (entry->hash != hash)
    {
        if (!entry->next)
        {
            entry = nullptr;
            break;
        }
        entry = &table.entries[entry->next];
    }

    return entry;
}

// @decomp va=0x14103f550 symbol=Weapon_LookupScaled_14103F550 status=cleaned name=Weapon_LookupScaled subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_LookupScaled_14103F550(void* self, float scale, const char* name, void* context)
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

    const Entry* entry = Find(hash);
    float value = entry ? entry->value : -1.0f;
    Apply_14103D4A0(hash, self, scale, value, context);
    return value;
}
