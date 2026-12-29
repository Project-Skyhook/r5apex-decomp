// Shared weapons: evaluates whether SmartAmmo can lock onto a target.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[20];
};

extern "C" EntityEntry g_Entries_141F33F58[];

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_141F33F58[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


template<class T>
static FORCEINLINE T& Field(Entity* entity, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(entity) + offset);
}

template<class T, class... Args>
static FORCEINLINE T Call(Entity* entity, int offset, Args... args)
{
    using Method = T (*)(Entity*, Args...);
    return reinterpret_cast<Method*>(entity->methods)[offset / 8](entity, args...);
}

extern "C" bool SameTeam_14082D9C0(int, int);

}

// @decomp va=0x1409f4e60 symbol=SmartAmmoCanTarget_1409F4E60 status=cleaned name=SmartAmmoCanTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SmartAmmoCanTarget_1409F4E60(Entity* self, Entity* entity)
{
    Entity* target = Call<Entity*>(entity, 0x3b8);
    if (target)
        entity = target;
    Entity* owner = Resolve(Field<u32>(self, 0x1300));
    if (!owner || entity == owner || Field<byte>(entity, 0x730) || (byte(Field<u32>(entity, 0x394) >> 8) & 1))
        return false;
    if (!Call<bool>(owner, 0x4c0) && (byte(Field<u32>(entity, 0x394) >> 9) & 1))
        return false;
    if (Field<u32>(entity, 0x758) > 0 || !Field<byte>(entity, 0x754))
        return false;
    if (!(Field<u64>(entity, 0x9e8) & Field<u64>(owner, 0x9e8)) || Call<bool>(entity, 0x6b8))
        return false;
    if (!Field<byte>(self, 0x23ff) && Call<bool>(entity, 0x6a0, true))
        return false;
    if (Call<bool>(entity, 0x3c0))
        return false;
    if (Call<bool>(entity, 0x620) && Field<byte>(entity, 0x2490) && !Field<byte>(entity, 0x1fcd))
        return false;
    if (byte(Field<u32>(entity, 0x394) >> 4) & 1)
    {
        if (SameTeam_14082D9C0(Call<int>(entity, 0x2c0), Call<int>(owner, 0x2c0)))
            return false;
        Entity* actor = Call<Entity*>(entity, 0x110);
        if (actor && !Call<bool>(actor, 0x7e8, owner, self, Field<int>(self, 0x27fc)))
            return false;
    }
    else
    {
        Entity* actor = Call<Entity*>(entity, 0x110);
        if (!actor || !Call<bool>(actor, 0x7e8, owner, self, Field<int>(self, 0x27fc)))
            return false;
    }
    return true;
}
