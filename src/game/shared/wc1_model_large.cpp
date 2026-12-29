// Source Engine game/shared: C_WeaponX::GetWeaponModel implementation.
#include "tier0/platform.h"

namespace
{
struct Entity;
struct Slot
{
    Entity* entity;
    unsigned serial;
    byte reserved[20];
};
extern "C" Slot g_EntityList_141F33F58[];

static FORCEINLINE Entity* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Slot& slot = g_EntityList_141F33F58[handle & 0xffff];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

struct Setting
{
    bool useWeapon;
    byte pad[255];
};
struct Data
{
    byte reserved[0x581d8];
    Setting settings[1];
};
struct Entity
{
    struct Methods
    {
        void* slots[19];
        int (*GetModel)(Entity*);
        void* slots2[131];
        bool (*IsPlayer)(Entity*);
        void* slots3[18];
        Entity* (*AsPlayer)(Entity*);
    }* methods;
    byte reserved[0x1300 - 8];
    unsigned owner;
    byte pad[0x1430 - 0x1304];
    int model;
    int config;
    byte pad2[0x16b8 - 0x1438];
    Data* data;
    byte pad3[0x2806 - 0x16c0];
    u16 flags;
    byte pad4[0x29c4 - 0x2808];
    int models[4];
    int defaultModel;
    byte pad5[0x3a92 - 0x29d8];
    bool firstPerson;
};
extern "C" bool IsThirdPerson_140674A50(Entity*);
extern "C" Entity* ViewModel_140678300(Entity*, Entity*);

static FORCEINLINE Entity* ViewModel(Entity* weapon)
{
    Entity* owner = Resolve(weapon->owner);
    Entity* player = owner ? owner->methods->AsPlayer(owner) : nullptr;
    if (player && player->methods->IsPlayer(player) && player->firstPerson && !IsThirdPerson_140674A50(player))
        return ViewModel_140678300(player, weapon);
    return nullptr;
}

static FORCEINLINE bool UseWeapon(Entity* weapon)
{
    return (weapon->config >= 0 && weapon->data->settings[weapon->config].useWeapon) || weapon->flags;
}
}

// @decomp va=0x140a357d0 symbol=GetWeaponModel_140A357D0 status=cleaned name=C_WeaponX::GetWeaponModel subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int GetWeaponModel_140A357D0(Entity* weapon)
{
    Entity* view = ViewModel(weapon);
    if (view)
        return view->methods->GetModel(view);
    if (UseWeapon(weapon))
        return weapon->models[weapon->model];
    return weapon->defaultModel;
}
