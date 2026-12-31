// @decomp-ltcg
// @decomp-flags /fp:precise
#include "game/server/entity_slot_handle.h"

namespace
{
struct Entity
{
    void* methods;
    u32 handle;
};

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? reinterpret_cast<Entity*>(entry.entity) : nullptr;
}

template<class T>
static FORCEINLINE T& Field(Entity* entity, ptrdiff_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(entity) + offset);
}

template<class T, class... Args>
static FORCEINLINE T Call(Entity* entity, int offset, Args... args)
{
    using Method = T (*)(Entity*, Args...);
    return reinterpret_cast<Method*>(entity->methods)[offset / 8](entity, args...);
}

extern "C" int CheckWeaponCondition_140E9BB90(Entity*, Entity*);
extern "C" int CheckAbility_140E9BE10(Entity*, Entity*);
extern "C" void CBaseEntity_OnEquipWeapon(Entity*, int, Entity*);
extern "C" int SelectTask_140ED71F0(Entity*, Entity*, Entity*);
extern "C" void ServerWep_StartLaserTrace_14100B460(Entity*);

}

// @decomp va=0x14102e230 symbol=TitanSelectAbility_14102E230 status=cleaned name=TitanSelectAbility subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int TitanSelectAbility_14102E230(Entity* self)
{
    Entity* target = Call<Entity*>(self, 0x480);
    if (!target || !(Field<float>(target, 0xb54) >= 1.f))
        goto noAbility;
    {
        Entity* weapon = Resolve(Field<u32>(self, 0x6abc));
        Entity* enemy = Call<Entity*>(self, 0x3f8);
        int slot = Field<int>(weapon, 0x2754);
        if (!Field<byte>(weapon, 0x1238))
            goto noAbility;
        if (Resolve(Field<u32>(Call<Entity*>(self, 0xa58), 0x44 + 4LL * slot)) == weapon)
            goto noAbility;
        Entity* active = Resolve(Field<u32>(Call<Entity*>(self, 0xa60), 0x44 + 4LL * slot));
        if (active && Field<u32>(active, 0x2750) - 1 <= 4)
            goto noAbility;
        if (!enemy || !CheckWeaponCondition_140E9BB90(self, weapon) || !CheckAbility_140E9BE10(self, weapon))
            goto noAbility;
        int task = SelectTask_140ED71F0(self, enemy, weapon);
        if (!task)
            goto noAbility;
        CBaseEntity_OnEquipWeapon(self, slot, Resolve(Field<u32>(self, 0x6abc)));
        if (Field<float>(weapon, 0x1d58) > 0.f)
            ServerWep_StartLaserTrace_14100B460(weapon);
        return task;
    }
noAbility:
    return 0;
}
