// @decomp-flags /d2SSAOptimizer- /GA /fp:precise
#include "game/client/local_player_lookup.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Player
{
    byte reserved[0x16f4];
    u32 weapon;
};

struct Weapon
{
    byte reserved[0x1334];
    s32 remaining;
    byte pad1338[0x820];
    s32 capacity;
};

static FORCEINLINE void* ResolvePlayer()
{
    const u32 handle = ClientHandles::g_LocalPlayer_14172E9CC.value;
    if (handle == ~0u)
        return nullptr;
    const u32 index = IndexOps::ThroughCarry<u32>(ClientHandles::g_LocalPlayer_14172E9CC.fields.index);
    auto* entry = &ClientHandles::g_ClientEntList_141F33F58[index];
    if (entry->serial != ClientHandles::g_LocalPlayer_14172E9CC.fields.serial)
        return nullptr;
    return PointerOps::ThroughCarry(entry->entity);
}

static FORCEINLINE void* ResolveWeapon(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    return ClientHandles::g_ClientEntList_141F33F58[handle & 0xffffu].serial == (handle >> 16)
        ? ClientHandles::g_ClientEntList_141F33F58[handle & 0xffffu].entity : nullptr;
}

extern "C" void SetVecResult_1406E7C30(void*, float, float, float, float);
}

// @decomp va=0x14073c340 symbol=WeaponClipColor_OnBind_14073C340 status=cleaned name=WeaponClipColor_OnBind subsys=client_entities
extern "C" DECOMP_NOINLINE void WeaponClipColor_OnBind_14073C340(void* self)
{
    auto* player = reinterpret_cast<Player*>(ResolvePlayer());
    if (!player)
        return;

    auto* weapon = reinterpret_cast<Weapon*>(ResolveWeapon(player->weapon));
    if (weapon && weapon->capacity > 0)
    {
        const u32 ammo = IndexOps::ThroughSimd<u32>(weapon->remaining);
        const u32 capacity = IndexOps::ThroughCarry<u32>(weapon->capacity);
        if (ammo * 10u <= capacity)
            SetVecResult_1406E7C30(self, 1.0f, 0.29f, 0.26f, 0.0f);
        else if (static_cast<float>(ammo) < static_cast<float>(capacity) * 0.4f)
            SetVecResult_1406E7C30(self, 1.0f, 0.5f, 0.25f, 0.0f);
        else
            SetVecResult_1406E7C30(self, 0.52f, 0.905f, 1.0f, 0.0f);
        return;
    }
    SetVecResult_1406E7C30(self, 1.0f, 1.0f, 1.0f, 0.0f);
}
