#include "game/client/entity_handle_lookup.h"
#include "vscript/script_variant.h"

namespace
{
using ClientHandles::g_ClientEntList_141F33F58;
using ScriptCallback::Variant;

struct Weapon
{
    byte pad[0x1300];
    u32 owner;
    byte pad1304[0x7e4];
    s32 tier;
};

struct Owner
{
    void** methods;
};

extern "C" bool StartCustomActivity_140A3BEA0(Weapon*, int, byte);
extern "C" void* T13_7D9330(void*);
extern "C" void* g_TierCallback_141722FB8;
}

// @decomp va=0x140a5b180 symbol=TriggerWeaponTierEvent_140A5B180 status=cleaned name=TriggerWeaponTierEvent subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TriggerWeaponTierEvent_140A5B180(Weapon* weapon)
{
    s32 tier = weapon->tier;
    tier = tier < 1 ? 1 : tier;
    tier = tier < 3 ? tier : 3;
    StartCustomActivity_140A3BEA0(weapon, tier + 0x1ec, 4);

    const u32 handle = weapon->owner;
    if (handle == ~0u)
        return;
    const auto& entry = g_ClientEntList_141F33F58[static_cast<u16>(handle)];
    if (entry.serial != (handle >> 16))
        return;
    auto* owner = reinterpret_cast<Owner*>(entry.entity);
    if (!owner)
        return;
    void* player = reinterpret_cast<void* (*)(Owner*)>(owner->methods[0x550 / 8])(owner);
    if (!player)
        return;
    void* callback = g_TierCallback_141722FB8;
    if (!callback)
        return;

    void* weaponInstance = T13_7D9330(weapon);
    void* playerInstance = T13_7D9330(player);
    auto* vm = ScriptCallback::g_ClientVM_14D4D9700;
    Variant args[2];
    args[0].kind = 35;
    args[0].flags = 0;
    args[1].kind = 35;
    args[1].flags = 0;
    args[0].object = playerInstance;
    args[1].object = weaponInstance;
    ScriptCallback::ScriptCall_141055BF0(vm, callback, args, 2, nullptr, nullptr);
}
