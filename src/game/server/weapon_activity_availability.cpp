#include "tier0/platform.h"
#include <stddef.h>
#include "tier0/index_bits.h"
#include "tier0/wide_bits.h"
#include "tier0/pointer_bits.h"

namespace ServerWeaponActivities
{
struct Entry { int activity, first, count, weight; };
struct Bucket { Entry* entries; byte pad[16]; int count, reserved; };
struct Table { Bucket* buckets; byte pad[16]; int count; };
struct Mapping { void* tuples; byte pad[8]; Table table; };
struct Studio { void* base; void* header; byte pad[2120]; Mapping* mapping; };
struct ModelInfo
{
    struct Methods { void* pad; void* (*Lookup)(ModelInfo*, int); };
    Methods* methods;
};
struct Server
{
    byte pad[222];
    short modelIndex;
    byte gap[4056-224];
    Studio* studio;
    byte gap2[10573-4064];
    bool available[8][3];
};
static_assert(offsetof(Server, studio) == 0xfd8, "Server model cache");
static_assert(offsetof(Server, available) == 0x294d, "Weapon activity availability");
static_assert(offsetof(Studio, mapping) == 0x858, "Studio activity mapping");
static_assert(sizeof(Bucket) == 32 && sizeof(Entry) == 16, "Activity table layout");

extern "C"
{
    void ResetAnimating_140CC9790(Server*);
    void LockStudio_140B4F170(Server*);
    extern ModelInfo* g_ModelInfo_14D4EC360;
    Mapping* CreateMapping_14033EC70(Studio*);
    unsigned FindActivity_14033F6A0(Table*, Entry*);
}

static FORCEINLINE Studio* GetStudio(Server* self)
{
    Studio* studio = self->studio;
    if (!studio)
    {
        if (g_ModelInfo_14D4EC360->methods->Lookup(g_ModelInfo_14D4EC360, self->modelIndex))
            LockStudio_140B4F170(self);
        studio = self->studio;
    }
    return studio && studio->header ? studio : nullptr;
}

// Each handle uses the high word for the bucket and the low word for its entry.
template<int Group>
static FORCEINLINE int SequenceCount(Mapping* map, int activity);

template<>
FORCEINLINE int SequenceCount<0>(Mapping* map, int activity)
{
    if (map->tuples)
    {
        Entry query = { activity, 0, 0, 0 };
        Table& table = map->table;
        unsigned handle = FindActivity_14033F6A0(&table, &query);
        int bucket = IndexOps::ThroughSimd(handle) >> 16;
        if (bucket < table.count)
        {
            Bucket* groups = PointerOps::ThroughCarry(table.buckets);
            u64 offset = WideOps::ThroughSimd(sizeof(Bucket) * IndexOps::ThroughSimd(bucket));
            const Bucket& list = *reinterpret_cast<Bucket*>(
                WideOps::ThroughSimd(offset) + reinterpret_cast<uintptr_t>(PointerOps::ThroughSimd(groups)));
            if (u16(handle) < list.count)
            {
                const Bucket& current = *reinterpret_cast<Bucket*>(
                    reinterpret_cast<byte*>(PointerOps::ThroughSimd(PointerOps::ThroughSimd(groups))) +
                    WideOps::ThroughSimd(offset));
                return IndexOps::ThroughSimd(current.entries[u16(IndexOps::ThroughSimd(handle))].count);
            }
        }
    }
    return 0;
}

template<>
FORCEINLINE int SequenceCount<1>(Mapping* map, int activity)
{
    if (map->tuples)
    {
        Entry query = { activity, 0, 0, 0 };
        Table& table = map->table;
        unsigned handle = FindActivity_14033F6A0(&table, &query);
        int bucket = IndexOps::ThroughSimd(handle) >> 16;
        if (bucket < table.count)
        {
            Bucket* groups = PointerOps::ThroughCarry(table.buckets);
            u64 offset = WideOps::ThroughSimd(sizeof(Bucket) * IndexOps::ThroughSimd(bucket));
            const Bucket& list = *reinterpret_cast<Bucket*>(
                WideOps::ThroughSimd(offset) + reinterpret_cast<uintptr_t>(PointerOps::ThroughSimd(groups)));
            if (u16(handle) < list.count)
            {
                const Bucket& current = *reinterpret_cast<Bucket*>(
                    WideOps::ThroughCarry(reinterpret_cast<uintptr_t>(groups)) +
                    WideOps::ThroughSimd(offset));
                return IndexOps::ThroughSimd(current.entries[u16(IndexOps::ThroughSimd(handle))].count);
            }
        }
    }
    return 0;
}

template<>
FORCEINLINE int SequenceCount<6>(Mapping* map, int activity)
{
    if (map->tuples)
    {
        Entry query = { activity, 0, 0, 0 };
        Table& table = map->table;
        unsigned handle = FindActivity_14033F6A0(&table, &query);
        int bucket = IndexOps::ThroughSimd(handle) >> 16;
        if (bucket < table.count)
        {
            Bucket* groups = PointerOps::ThroughCarry(table.buckets);
            u64 offset = WideOps::ThroughSimd(sizeof(Bucket) * IndexOps::ThroughSimd(bucket));
            const Bucket& list = *reinterpret_cast<Bucket*>(
                WideOps::ThroughSimd(offset) + reinterpret_cast<uintptr_t>(PointerOps::ThroughSimd(groups)));
            if (u16(handle) < list.count)
            {
                const Bucket& current = *reinterpret_cast<Bucket*>(
                    WideOps::ThroughSimd(reinterpret_cast<uintptr_t>(groups)) +
                    WideOps::ThroughSimd(offset));
                return IndexOps::ThroughSimd(current.entries[u16(IndexOps::ThroughSimd(handle))].count);
            }
        }
    }
    return 0;
}

template<>
FORCEINLINE int SequenceCount<7>(Mapping* map, int activity)
{
    if (map->tuples)
    {
        Entry query = { activity, 0, 0, 0 };
        Table& table = map->table;
        unsigned handle = FindActivity_14033F6A0(&table, &query);
        int bucket = IndexOps::ThroughSimd(handle) >> 16;
        if (bucket < table.count)
        {
            Bucket* groups = PointerOps::ThroughCarry(table.buckets);
            u64 offset = WideOps::ThroughCarry(sizeof(Bucket) * IndexOps::ThroughSimd(bucket));
            const Bucket& list = *reinterpret_cast<Bucket*>(
                WideOps::ThroughSimd(reinterpret_cast<uintptr_t>(groups)) +
                    WideOps::ThroughSimd(offset));
            if (u16(IndexOps::ThroughCarry(handle)) < list.count)
            {
                const Bucket& current = *reinterpret_cast<Bucket*>(
                    WideOps::ThroughSimd(offset) + WideOps::ThroughSimd(reinterpret_cast<uintptr_t>(groups)));
                return IndexOps::ThroughSimd(current.entries[u16(IndexOps::ThroughSimd(IndexOps::ThroughSimd(handle)))].count);
            }
        }
    }
    return 0;
}

template<int Group>
static FORCEINLINE bool HasActivity(Server* self, int activity)
{
    Studio* studio = GetStudio(self);
    if (studio)
    {
        Mapping* map = studio->mapping;
        if (!map)
        {
            map = PointerOps::ThroughSimd(CreateMapping_14033EC70(studio));
            studio->mapping = map;
        }
        return SequenceCount<Group>(map, activity) > 0;
    }
    return false;
}

// Refresh three consecutive activities in each of the eight weapon groups.
static FORCEINLINE void Update(Server* self)
{
    for (size_t i = 0; i < 3; ++i)
        self->available[0][i] = HasActivity<0>(self, 461 + int(i));
    for (size_t i = 0; i < 3; ++i)
        self->available[1][i] = HasActivity<0>(self, 465 + int(i));
    for (size_t i = 0; i < 3; ++i)
        self->available[2][i] = HasActivity<1>(self, 469 + int(i));
    for (size_t i = 0; i < 3; ++i)
        self->available[3][i] = HasActivity<1>(self, 485 + int(i));
    for (size_t i = 0; i < 3; ++i)
        self->available[4][i] = HasActivity<1>(self, 580 + int(i));
    for (size_t i = 0; i < 3; ++i)
        self->available[5][i] = HasActivity<1>(self, 584 + int(i));
    for (size_t i = 0; i < 3; ++i)
        self->available[6][i] = HasActivity<6>(self, 588 + int(i));
    for (size_t i = 0; i < 3; ++i)
        self->available[7][i] = HasActivity<7>(self, 594 + int(i));
}

// @decomp va=0x140ffb5b0 symbol=ServerWeaponActivities_140FFB5B0 status=cleaned name=ServerWeaponActivities subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWeaponActivities_140FFB5B0(Server* self)
{
    ResetAnimating_140CC9790(self);
    Update(self);
}
} // namespace ServerWeaponActivities
