#include <intrin.h>
#include "tier0/platform.h"
#include "tier1/stricmp.h"

namespace
{
struct AssetIndex
{
    u64 reserved;
    u32* indices;
    int* buckets;
    byte pad[0x10];
    u32 mask;
};
struct Asset
{
    const char* name;
    byte pad[24];
};
extern "C" const Asset g_WeaponAssets_164C68DA0[];
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    _ReadWriteBarrier();
    return V_stricmp_Unrolled(left, right);
}
}

// @decomp va=0x1408ff8f0 symbol=FindWeaponAsset_1408FF8F0 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE u32* FindWeaponAsset_1408FF8F0(AssetIndex* self, u32* hash, const char* name)
{
    u32* indices = self->indices;
    const Asset* assets = g_WeaponAssets_164C68DA0;
    u32 probe = *hash;
    u32 available = 0;
    // Remember the first vacant bucket while probing past deleted entries.
    u32 select = ~0u;
    for (;; ++probe)
    {
        probe &= self->mask;
        int index = self->buckets[probe];
        if (index >= 0)
        {
            u32* value = indices + index;
            if (!Compare_140466D30(assets[*value].name, name))
            {
                *hash = probe;
                return value;
            }
        }
        else
        {
            select &= probe;
            select |= available;
            _addcarry_u32(0, select, 0, &available);
            if (index == -1)
            {
                *hash = available;
                return nullptr;
            }
            select = 0;
        }
    }
}
