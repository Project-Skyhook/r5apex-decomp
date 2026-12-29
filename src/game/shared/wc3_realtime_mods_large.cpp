// Source Engine game/shared: ScriptRealtimeModAdd and ScriptRealtimeModRemove helpers.
#include "tier0/platform.h"

extern "C" __declspec(noalias) bool FindMod_140C77910(const char*, void*, int*);
extern "C" u32 GetModBits_141002860(byte*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void AddMod_1410019B0(byte*, int);
extern "C" void RemoveMod_141001BB0(byte*, int);

// @decomp va=0x141001db0 symbol=ScriptRealtimeModAdd_141001DB0 status=cleaned name=ScriptRealtimeModAdd subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptRealtimeModAdd_141001DB0(byte* weapon, const char* name)
{
    int index;
    if (!FindMod_140C77910(name, *reinterpret_cast<void**>(weapon + 0x15a8), &index))
        return Error_1408DDB70("%s: Invalid mod %s specified for weapon type %s.", "CWeaponX::Script_RealtimeMod_Add", name, weapon + 0x15b0);
    if (GetModBits_141002860(weapon) & (1u << index))
        return Error_1408DDB70("%s: Weapon already has mod %s. Cannot add duplicate weapon mods.", "CWeaponX::Script_RealtimeMod_Add", name);
    AddMod_1410019B0(weapon, index);
}

// @decomp va=0x141001e50 symbol=ScriptRealtimeModRemove_141001E50 status=cleaned name=ScriptRealtimeModRemove subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ScriptRealtimeModRemove_141001E50(byte* weapon, const char* name)
{
    int index;
    if (!FindMod_140C77910(name, *reinterpret_cast<void**>(weapon + 0x15a8), &index))
        return Error_1408DDB70("%s: Invalid mod %s specified for weapon %s.", "CWeaponX::Script_RealtimeMod_Remove", name, weapon + 0x15b0);
    if (!(GetModBits_141002860(weapon) & (1u << index)))
        return Error_1408DDB70("%s: Weapon does not have mod %s to remove.", "CWeaponX::Script_RealtimeMod_Remove", name);
    RemoveMod_141001BB0(weapon, index);
}
