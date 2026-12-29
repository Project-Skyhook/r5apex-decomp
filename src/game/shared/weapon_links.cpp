// Source Engine: Traverses linked weapon entity handle chains to resolve attached targets.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity;
struct Methods
{
    void* reserved[174];
    void* (*get)(Entity*);
};
struct Entity
{
    Methods* methods;
    u8 gap[0x9d8];
    u32 first, second;
    u8 reserved[0x1c];
    u32 next[256];
    u32 targets[256];
};
struct Entities
{
    u8 reserved[0xa94];
    u32 groups[64];
    u32 count;
};
struct Entry { Entity* entity; u32 serial; u8 reserved[20]; };
extern "C" Entry Entries_141F33F58[];
extern "C" Entities* Entities_168160A78;

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        Entry& entry = Entries_141F33F58[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

static FORCEINLINE void* Find(u32 link)
{
    while (link != 0x3fff)
    {
        u32 index = link >> 8;
        // Keep the byte-sized link slot independent of the group index.
        u32 slot;
        _addcarry_u32(0, u8(link), 0, &slot);
        if (index < Entities_168160A78->count)
        {
            Entity* group = Resolve(Entities_168160A78->groups[index]);
            if (group)
            {
                Entity* target = Resolve(group->targets[slot]);
                if (target)
                {
                    if (auto* result = target->methods->get(target))
                        return result;
                }
            }
        }
        Entity* group = Resolve(Entities_168160A78->groups[size_t(link) >> 8]);
        if (!group)
            break;
        link = group->next[slot];
    }
    return nullptr;
}
}

// @decomp va=0x140a23560 symbol=WeaponField_FindFirst status=cleaned name=WeaponField_FindFirst subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* WeaponField_FindFirst(Entity* self)
{
    return Find(self->first);
}

// @decomp va=0x140a23650 symbol=WeaponField_FindSecond status=cleaned name=WeaponField_FindSecond subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* WeaponField_FindSecond(Entity* self)
{
    return Find(self->second);
}
