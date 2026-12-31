// @decomp-flags /fp:precise
// @decomp-ltcg
#include "vscript/script_instance.h"
#include "game/server/weapon_clip_network.h"

using namespace ScriptBinding;
extern "C" void DevWarning_8ddb70(const char*, ...);

static DECOMP_NOINLINE void Net_Set_14101cbf0(u8* entity, u32 limit)
{
    NetworkScript::SetClip(entity, limit);
}

// @decomp va=0x141027fb0 size=245 symbol=SQ_WeaponSetAmmo_141027FB0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_WeaponSetAmmo_141027FB0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int count = arg.type == 0x05000002 ? arg.integer : static_cast<int>(arg.number);
    u8* weapon = static_cast<u8*>(receiver);
    int maxClip = *reinterpret_cast<int*>(weapon + 0x1ac8);
    if (maxClip <= 0)
        DevWarning_8ddb70("Weapon doesn't use an ammo clip.");
    else if (count > maxClip)
        DevWarning_8ddb70("[%d] is greater than the weapon's max clip size [%d].", count, maxClip);
    else if (count < 0)
        DevWarning_8ddb70("Count [%d] is negative.", count);
    else if (static_cast<u32>(count) >= *reinterpret_cast<u32*>(weapon + 0x1224) || !weapon[0x1af4])
    {
        Net_Set_14101cbf0(weapon, count);
        int& pending = *reinterpret_cast<int*>(weapon + 0x12ec);
        if (pending)
        {
            void* data = reinterpret_cast<u8*>(&pending) - 0x94;
            using Notify = void (*)(void*, int*);
            (*reinterpret_cast<Notify**>(data))[0](data, &pending);
            pending = 0;
        }
    }
    return Finish(vm, 0);
}

// @decomp va=0x141013130 size=146 symbol=ServerWeapon_SetClip_141013130 status=cleaned name=ServerWeapon_SetClip subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWeapon_SetClip_141013130(u8* weapon, int count)
{
    int maxClip = *reinterpret_cast<int*>(weapon + 0x1ac8);
    if (maxClip <= 0)
        return DevWarning_8ddb70("Weapon doesn't use an ammo clip.");
    if (count > maxClip)
        return DevWarning_8ddb70("[%d] is greater than the weapon's max clip size [%d].", count, maxClip);
    if (count < 0)
        return DevWarning_8ddb70("Count [%d] is negative.", count);
    if (static_cast<u32>(count) >= *reinterpret_cast<u32*>(weapon + 0x1224) || !weapon[0x1af4])
    {
        Net_Set_14101cbf0(weapon, count);
        int& pending = *reinterpret_cast<int*>(weapon + 0x12ec);
        if (pending)
        {
            void* data = reinterpret_cast<u8*>(&pending) - 0x94;
            using Notify = void (*)(void*, int*);
            (*reinterpret_cast<Notify**>(data))[0](data, &pending);
            pending = 0;
        }
    }
}

// @decomp va=0x141013010 size=251 symbol=ServerWeapon_SetClipWithCooldown_141013010 status=cleaned name=ServerWeapon_SetClipWithCooldown subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWeapon_SetClipWithCooldown_141013010(u8* weapon, int count, bool checkLess, bool resetCooldown)
{
    int maxClip = *reinterpret_cast<int*>(weapon + 0x1ac8);
    if (maxClip <= 0)
        return DevWarning_8ddb70("Weapon doesn't use an ammo clip.");
    if (count > maxClip)
        return DevWarning_8ddb70("[%d] is greater than the weapon's max clip size [%d].", count, maxClip);
    if (count < 0)
        return DevWarning_8ddb70("Count [%d] is negative.", count);
    if (resetCooldown && *reinterpret_cast<float*>(weapon + 0x1b10) > 0.0f)
    {
        float& chargeTime = *reinterpret_cast<float*>(weapon + 0x1548);
        if (chargeTime != -2.0f)
        {
            NetworkScript::MarkNetworkChange(weapon + 0x58);
            chargeTime = -2.0f;
        }
    }
    if (!checkLess || static_cast<u32>(count) >= *reinterpret_cast<u32*>(weapon + 0x1224) || !weapon[0x1af4])
    {
        Net_Set_14101cbf0(weapon, count);
        int& pending = *reinterpret_cast<int*>(weapon + 0x12ec);
        if (pending)
        {
            void* data = reinterpret_cast<u8*>(&pending) - 0x94;
            using Notify = void (*)(void*, int*);
            (*reinterpret_cast<Notify**>(data))[0](data, &pending);
            pending = 0;
        }
    }
}
