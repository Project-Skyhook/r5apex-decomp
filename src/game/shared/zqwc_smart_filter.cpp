// Smart ammo trace filter.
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

extern "C" bool BaseFilter_1408AE210(Entity*, Entity*, int);
extern "C" bool SpecialTarget_1407BE620(Entity*);
extern "C" int Compare_1411C3A50(const char*, const char*);

// @decomp va=0x1409f5340 symbol=SmartAmmoTraceFilter_1409F5340 status=cleaned name=SmartAmmoTraceFilter subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SmartAmmoTraceFilter_1409F5340(Entity* self, Entity* handle, int mask)
{
    if (!BaseFilter_1408AE210(self, handle, mask))
        return false;
    Entity* target = Call<Entity*>(handle, 0x30);
    if (!target)
        return false;
    if (Call<bool>(target, 0x4d8))
        return false;
    if (!Call<bool>(target, 0x4c0))
    {
        Entity* parent = Resolve(Field<u32>(target, 0x118));
        if (parent && Call<bool>(parent, 0x4c0))
            target = parent;
    }
    if (Call<bool>(target, 0x4c0))
    {
        Entity* weapon = Field<Entity*>(self, 0xd8);
        return Field<byte*>(weapon, 0x16b8)[0x2a9] != 0;
    }
    if (SpecialTarget_1407BE620(target))
        return true;
    if (!(Field<byte>(target, 0x4dc) & 2))
    {
        int group = Field<int>(target, 0x4d8);
        if (group == 19)
            return true;
        if (group == 20)
            return true;
        int team = Field<int>(Field<Entity*>(self, 0xd0), 0x3f0);
        if (!SameTeam_14082D9C0(Call<int>(target, 0x2c0), team))
            return true;
    }
    if (!Compare_1411C3A50(Call<const char*>(target, 0x450), "trace_volume"))
        return true;
    if (!Compare_1411C3A50(Call<const char*>(target, 0x450), "prop_script"))
        return true;
    return !Compare_1411C3A50(Call<const char*>(target, 0x450), "class C_ScriptProp");
}
