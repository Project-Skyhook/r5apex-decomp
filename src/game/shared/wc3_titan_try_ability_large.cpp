// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: TitanTryAbility implementation.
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
    return handle != ~0u && g_Entries_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? g_Entries_14241F1A8[u16(handle)].entity : nullptr;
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

extern "C" float* g_Globals_14D4EC368;
extern "C" bool Busy_140B55BB0(Entity*);
extern "C" bool IsRestricted_140B52D20(Entity*, Entity*);
extern "C" bool IsActive_140B531B0(Entity*, int);
extern "C" int CheckWeapon_140E9BB90(Entity*, Entity*);
extern "C" int CheckAbility_140E9BE10(Entity*, Entity*);
extern "C" void UseWeapon_140B53910(Entity*, int, Entity*);
extern "C" void Activate_14100E950(Entity*);

// @decomp va=0x14102e080 symbol=TitanTryAbility_14102E080 status=cleaned name=TitanTryAbility subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int TitanTryAbility_14102E080(Entity* self)
{
    Entity* target = Call<Entity*>(self, 0x480);
    if (!target || Field<float>(target, 0xb54) < 1.f)
        return 0;
    Entity* weapon = Resolve(Field<u32>(self, 0x6abc));
    if (!weapon || Field<float>(weapon, 0x1ca4) == 0.f || !(byte(Field<u32>(self, 0x5a34) >> 20) & 1))
        return 0;
    if (!Call<Entity*>(self, 0x3f8) || Call<bool>(self, 0x6d0, true) || Busy_140B55BB0(self))
        return 0;
    int slot = Field<int>(weapon, 0x2754);
    if (!Field<byte>(weapon, 0x1238))
        return 0;
    float primary = Field<float>(weapon, 0x11f8);
    float secondary = Field<float>(weapon, 0x11fc);
    if ((primary > secondary ? primary : secondary) >= g_Globals_14D4EC368[4])
        return 0;
    if (IsRestricted_140B52D20(Call<Entity*>(self, 0xa58), weapon) || IsActive_140B531B0(self, slot))
        return 0;
    if (!CheckWeapon_140E9BB90(self, weapon) || !CheckAbility_140E9BE10(self, weapon))
        return 0;
    Field<u64>(self, 0x163c) = 0;
    Field<int>(self, 0x1638) = 0;
    UseWeapon_140B53910(self, slot, weapon);
    Activate_14100E950(weapon);
    return 22;
}
