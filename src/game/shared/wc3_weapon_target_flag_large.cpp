// Source Engine game/shared: WeaponTargetFlag implementation.
#include "tier0/platform.h"
#include <intrin.h>

struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle != ~0u)
    {
        const EntityEntry& entry = g_Entries_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE Entity* Target(Entity* entity)
{
    using Get = Entity* (*)(Entity*);
    if (reinterpret_cast<Get*>(entity->methods)[0x488 / 8](entity))
        return reinterpret_cast<Get*>(entity->methods)[0x488 / 8](entity);
    return entity;
}

// @decomp va=0x1410187c0 symbol=WeaponTargetFlag_1410187C0 status=cleaned name=WeaponTargetFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool WeaponTargetFlag_1410187C0(byte* self, Entity* target)
{
    target = Target(target);
    for (int i = 0; i < Field<int>(self, 0x1348); ++i)
    {
        u32 handle = reinterpret_cast<u32*>(self + 0x134c)[i];
        if (handle == ~0u)
            continue;
        Entity* entity = Resolve(handle);
        _ReadWriteBarrier();
        if (entity && Target(entity) == target)
            return reinterpret_cast<int*>(self + 0x13cc)[i] != 0;
    }
    return false;
}
