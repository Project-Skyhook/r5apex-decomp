#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct AssetIndex
{
    u32 count, capacity;
    u32* indices;
    int* buckets;
    u32 freeHead, allocated;
    u32 lastIndex, lastBucket;
    u32 mask;
};
struct Asset { const char* name; byte pad[24]; };
struct WeaponAssets
{
    u32 indices[1024];
    int buckets[2048];
    AssetIndex index;
};
extern "C" const Asset g_WeaponAssets_164C68DA0[];
extern "C" u32* FindWeaponAsset_1408FF8F0(AssetIndex*, u32*, const char*);
extern "C" u32 Hash_Aligned_14046CB70(const char*);
extern "C" u32 Hash_Unaligned_14046CC50(const char*);
extern "C" void* Fill_14119FFD0(void*, int, size_t);

static FORCEINLINE u32* Insert(AssetIndex& table, const char* name)
{
    auto hashName = (reinterpret_cast<u64>(name) & 3) ? Hash_Unaligned_14046CC50 : Hash_Aligned_14046CB70;
    u32 hash = hashName(name);
    u32* slot = FindWeaponAsset_1408FF8F0(&table, &hash, name);
    if (!slot && table.count < table.capacity)
    {
        auto* data = PointerOps::ThroughSimd(&table);
        u32 head = table.freeHead;
        _WriteBarrier();
        table.lastBucket = hash;
        _ReadBarrier();
        data->lastIndex = head;
        slot = data->indices + head;
        if (head == table.allocated)
        {
            ++table.allocated;
            table.freeHead = head + 1;
        }
        else
            table.freeHead = *slot;
    }
    return slot;
}
}

// @decomp va=0x1408e42c0 symbol=BuildWeaponAssetIndex_1408E42C0 status=cleaned name=BuildWeaponAssetIndex subsys=client_entities
extern "C" DECOMP_NOINLINE WeaponAssets* BuildWeaponAssetIndex_1408E42C0(WeaponAssets* self)
{
    AssetIndex& table = self->index;
    table.indices = self->indices;
    table.count = 0;
    table.capacity = 1024;
    table.buckets = self->buckets;
    table.mask = 2047;
    Fill_14119FFD0(table.buckets, -1, sizeof(self->buckets));
    table.freeHead = table.allocated = 0;
    table.lastIndex = table.lastBucket = 0;
    // The 983 source entries fit in the 1024-slot index.
    for (unsigned i = 1; i < 984; ++i)
    {
        u32* entry = Insert(table, g_WeaponAssets_164C68DA0[i].name);
        *entry = i;
        _ReadBarrier();
        table.buckets[table.lastBucket] = table.lastIndex;
        ++table.count;
    }
    return self;
}
