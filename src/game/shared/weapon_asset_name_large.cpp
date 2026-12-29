// Source Engine: Resolves a weapon asset entry index by key hash and name.
#include "tier0/platform.h"
#include <string.h>

namespace WeaponAssetNames
{
struct Asset
{
    u8 pad[0x28];
    const char** names;
    u8 reserved[0x10];
    u32 count;
};
struct Slot
{
    u64 key;
    u64 reserved;
    Asset* asset;
    u64 pad;
};
struct Registry
{
    u8 pad[0x1000];
    Slot entries[0x40000];
};
extern Registry g_Registry_16723FB30;

static FORCEINLINE Asset* FindAsset(u64 key)
{
    u32 index = u32(key) & 0x3ffff;
    while (g_Registry_16723FB30.entries[index].key != key)
    {
        if (!g_Registry_16723FB30.entries[index].key)
            return nullptr;
        index = (index + 1) & 0x3ffff;
    }
    return g_Registry_16723FB30.entries[index].asset;
}
}
using namespace WeaponAssetNames;

// @decomp va=0x140fb35f0 symbol=WeaponAsset_FindName_140FB35F0 status=cleaned name=WeaponAsset_FindName subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool WeaponAsset_FindName_140FB35F0(u64 key, const char* name, u64* index)
{
    const Asset* asset = FindAsset(key);
    for (u32 i = 0; i < asset->count; ++i)
    {
        const u64 position = i;
        if (!strcmp(name, asset->names[position]))
        {
            *index = position;
            return true;
        }
    }
    *index = ~0ull;
    return false;
}
