#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: C_WeaponX::SetWeaponName.
// ---------------------------------------------------------------------------

namespace
{
struct Weapon
{
    byte data[0x16a0];
    int nameIndex;
};
struct Entity
{
    struct Methods
    {
        void* slots[26];
        void (*Precache)(Entity*);
        void* reserved[166];
        Weapon* (*GetWeapon)(Entity*);
    }* methods;
};
struct Factory
{
    struct Methods
    {
        void* slots[3];
        Entity* (*Create)(Factory*, const char*);
    }* methods;
};
struct WeaponNames
{
    struct Methods
    {
        void* slots[9];
        int (*Find)(WeaponNames*, const char*);
    }* methods;
};
extern "C" int g_Precaching_14D4138EC;
extern "C" WeaponNames* g_Names_14D415010;
extern "C" Factory* GetClassMap_1405C4DE0();
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void Remove_1406207F0(Entity*);
}

// @decomp va=0x1405c37e0 symbol=PrecacheWeapon_1405C37E0 status=cleaned name=C_WeaponX::SetWeaponName subsys=client_entities
extern "C" DECOMP_NOINLINE bool PrecacheWeapon_1405C37E0(const char* name)
{
    ++g_Precaching_14D4138EC;
    Factory* factory = GetClassMap_1405C4DE0();
    Entity* entity = factory->methods->Create(factory, "weaponx");
    --g_Precaching_14D4138EC;
    if (!entity)
        return false;
    Weapon* weapon = entity->methods->GetWeapon(entity);
    weapon->nameIndex = g_Names_14D415010->methods->Find(g_Names_14D415010, name);
    if (weapon->nameIndex == 0xffff)
        Warning_1408DDB70("Client script tried to precache weapon %s, which was not precached on the server. Make sure it is precached (PrecacheWeapon()) on the server.", name);
    entity->methods->Precache(entity);
    Remove_1406207F0(entity);
    return true;
}
