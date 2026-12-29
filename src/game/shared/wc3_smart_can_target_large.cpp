// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: SmartAmmoCanTarget implementation.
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

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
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

extern "C" bool SameTeam_140BB6A40(int, int);

// @decomp va=0x140fb7d80 symbol=SmartAmmoCanTarget_140FB7D80 status=cleaned name=SmartAmmoCanTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SmartAmmoCanTarget_140FB7D80(Entity* self, Entity* entity)
{
    Entity* target = Call<Entity*>(entity, 0x488);
    if (target)
        entity = target;
    Entity* owner = Resolve(Field<u32>(self, 0x11f0));
    if (!owner || entity == owner || Field<byte>(entity, 0x499) || (byte(Field<u32>(entity, 0xd8) >> 8) & 1))
        return false;
    if (!Call<bool>(owner, 0x2f0) && (byte(Field<u32>(entity, 0xd8) >> 9) & 1))
        return false;
    if (Field<u32>(entity, 0x4a8) > 0 || !Field<byte>(entity, 0x4a4))
        return false;
    if (!(Field<u64>(entity, 0xae8) & Field<u64>(owner, 0xae8)) || Call<bool>(entity, 0x6e8))
        return false;
    if (!Field<byte>(self, 0x236f) && Call<bool>(entity, 0x6d0, true))
        return false;
    if (Call<bool>(entity, 0x368) && Field<byte>(entity, 0x2388) && !Field<byte>(entity, 0x1ec5))
        return false;
    if (byte(Field<u32>(entity, 0xd8) >> 4) & 1)
    {
        if (SameTeam_140BB6A40(Field<int>(entity, 0x594), Field<int>(owner, 0x594)))
            return false;
        Entity* actor = Call<Entity*>(entity, 0x188);
        if (actor && !Call<bool>(actor, 0x8c0, owner, self, Field<int>(self, 0x276c)))
            return false;
    }
    else
    {
        Entity* actor = Call<Entity*>(entity, 0x188);
        if (!actor || !Call<bool>(actor, 0x8c0, owner, self, Field<int>(self, 0x276c)))
            return false;
    }
    return true;
}
