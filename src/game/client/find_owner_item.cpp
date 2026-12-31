// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "game/client/entity_root_parent.h"

namespace
{
struct Weapon;
struct Entity
{
    struct Methods
    {
        void* pad00[0x110 / 8];
        Entity* (*GetItem)(Entity*);
        void* pad118[(0x140 - 0x118) / 8];
        bool (*IsAvailable)(Entity*);
        void* pad148[(0x550 - 0x148) / 8];
        void* (*GetPlayer)(Entity*);
        void* pad558[(0x608 - 0x558) / 8];
        Weapon* (*GetWeapon)(Entity*);
    }* methods;
};

struct Weapon
{
    byte pad[0x1300];
    u32 owner;
};

struct EntityRef
{
    struct Methods
    {
        void* pad00[6];
        Entity* (*GetEntity)(EntityRef*);
    }* methods;
};

struct EntitySystem
{
    struct Methods
    {
        void* pad00[3];
        EntityRef* (*Lookup)(EntitySystem*, u32*);
    }* methods;
};

struct ItemOwner
{
    byte pad[0x50];
    u32 handle;
};

extern "C" EntitySystem g_EntitySystem_1421B3FA8;
extern "C" bool WeaponOwnerFlag_140A3A8F0(Weapon*);
extern "C" void* CPlayer_GetViewModelByName_140678300(void*, const char*);
}

static FORCEINLINE Entity* ResolveOwner(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    _ReadWriteBarrier();
    EntSlot& slot = g_entList_141f33f58[u16(handle)];
    return slot.serial == (handle >> 16) ? reinterpret_cast<Entity*>(slot.ent) : nullptr;
}

// @decomp va=0x1406ee550 symbol=FindOwnerItem_1406EE550 status=cleaned name=FindOwnerItem subsys=client_entities
extern "C" DECOMP_NOINLINE void* FindOwnerItem_1406EE550(ItemOwner* self)
{
    u32 handle = self->handle;
    EntityRef* ref = g_EntitySystem_1421B3FA8.methods->Lookup(&g_EntitySystem_1421B3FA8, &handle);
    Entity* entity = ref ? ref->methods->GetEntity(ref) : nullptr;
    if (entity)
    {
        Entity* item = entity->methods->GetItem(entity);
        if (item && item->methods->IsAvailable(item))
            return item;
    }
    for (s32 slot = 0; slot == 0; ++slot)
    {
        if (!entity)
            continue;
        Weapon* weapon = entity->methods->GetWeapon(entity);
        if (!weapon || !WeaponOwnerFlag_140A3A8F0(weapon))
            continue;
        auto* owner = ResolveOwner(weapon->owner);
        if (!owner)
            continue;
        void* player = owner->methods->GetPlayer(owner);
        if (!player)
            continue;
        void* model = CPlayer_GetViewModelByName_140678300(player, reinterpret_cast<const char*>(weapon));
        if (model)
            return model;
    }
    return nullptr;
}
