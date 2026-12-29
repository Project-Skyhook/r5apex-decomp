// Source Engine: Validates a smart-ammo candidate target against an entity.
#include "tier0/platform.h"

namespace
{
struct Slot
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" Slot g_Entities_141F33F58[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle != ~0u)
    {
        auto& slot = g_Entities_141F33F58[handle & 0xFFFF];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" bool IsValidTarget_1409F4E60(byte*, byte*);
}

// @decomp va=0x1409f2f80 symbol=SmartAmmo_ValidateTarget_1409F2F80 status=cleaned name=SmartAmmo_ValidateTarget subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SmartAmmo_ValidateTarget_1409F2F80(byte* entity, byte* target)
{
    if (!entity)
    {
        ScriptError_1408DDB70("SmartAmmo_IsValidTarget(): No weapon entity given.\n");
        return false;
    }
    using Query = byte* (*)(byte*);
    auto weapon = (*reinterpret_cast<Query**>(entity))[0x608 / 8](entity);
    if (!weapon)
    {
        ScriptError_1408DDB70("SmartAmmo_IsValidTarget(): Weapon entity given is not a WeaponX.\n");
        return false;
    }
    if (!Resolve(*reinterpret_cast<unsigned*>(weapon + 0x1300)))
    {
        ScriptError_1408DDB70("SmartAmmo_IsValidTarget(): Weapon has no owner.\n");
        return false;
    }
    if (!target)
    {
        ScriptError_1408DDB70("SmartAmmo_IsValidTarget(): No entity given.\n");
        return false;
    }
    return IsValidTarget_1409F4E60(weapon, target);
}
