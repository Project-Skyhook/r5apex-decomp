// Shared weapons: looks up a weapon model and updates a value field.
#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[170];
        byte* (*GetPlayer)(Entity*);
    }* methods;
};
struct Entry { Entity* entity; u32 serial; byte reserved[20]; };
extern "C" Entry g_Entries_141F33F58[];
extern "C" byte* FindWeaponModel_140678300(byte*, byte*);
extern "C" void SetModelValue_14062B350(byte*, int);
}

// @decomp va=0x140a5c4c0 symbol=WeaponSetModelValue_140A5C4C0 status=cleaned name=WeaponSetModelValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponSetModelValue_140A5C4C0(byte* weapon, int value)
{
    int& setting = *reinterpret_cast<int*>(weapon + 0x2ab0);
    setting = value;
    u32 handle = *reinterpret_cast<u32*>(weapon + 0x1300);
    if (handle == ~0u)
        return;
    const Entry& entry = g_Entries_141F33F58[u16(handle)];
    if (entry.serial != handle >> 16 || !entry.entity)
        return;
    byte* player = entry.entity->methods->GetPlayer(entry.entity);
    if (player)
        if (byte* model = FindWeaponModel_140678300(player, weapon))
            SetModelValue_14062B350(model, setting);
}
