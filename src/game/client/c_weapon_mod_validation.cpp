#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Weapon
{
    struct Methods { void* slots[190]; bool (*IsWeapon)(Weapon*); }* methods;
    byte pad[0x1300 - 8];
    u32 owner;
    byte pad2[0x16b8 - 0x1304];
    void* settings;
    char name[64];
};
struct Entry
{
    void* entity;
    u32 serial;
    byte pad[20];
};
struct Handle
{
    union { u32 value; struct { u16 index, serial; }; };
};
extern "C" Handle g_LocalPlayer_141732B04;
extern "C" Entry g_EntityList_141F33F58[];
extern "C" bool g_Pending_1422D088A;
extern "C" signed char g_Mod_1422D088B;
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" bool FindMod_1408E7080(const char*, void*, void*);

static FORCEINLINE void* Resolve(const u32& handle)
{
    if (handle == 0xffffffff)
        return nullptr;
    auto& entry = g_EntityList_141F33F58[handle & 0xffff];
    if (entry.serial == handle >> 16)
        return entry.entity;
    return nullptr;
}
}

// @decomp va=0x140701430 symbol=ValidateWeaponMod_140701430 status=cleaned name=ValidateWeaponMod subsys=client_entities
extern "C" bool ValidateWeaponMod_140701430(Weapon* weapon, const char* mod, void* out)
{
    if (!weapon->methods->IsWeapon(weapon))
    {
        Warning_1408DDB70("WeaponModCommand: invalid weapon entity.");
        return false;
    }
    void* player = Resolve(g_LocalPlayer_141732B04.value);
    if (Resolve(weapon->owner) != player)
    {
        Warning_1408DDB70("WeaponModCommand: Trying to change mods on a weapon not owned by the local client player.");
        return false;
    }
    bool pending = g_Pending_1422D088A && g_Mod_1422D088B >= 0;
    _ReadWriteBarrier();
    if (pending)
    {
        Warning_1408DDB70("WeaponModCommand: Changing multiple mods during the same command is not currently supported.");
        return false;
    }
    if (!FindMod_1408E7080(mod, weapon->settings, out))
    {
        Warning_1408DDB70("WeaponModCommand: Invalid mod %s specified for weapon type %s.", mod, weapon->name);
        return false;
    }
    return true;
}
