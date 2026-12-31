// @decomp-flags /d2SSAOptimizer- /GA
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
    u32 remaining;
    byte pad1338[0x820];
    s32 capacity;
};

static FORCEINLINE void* ResolveAmmoWeapon(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    return ClientHandles::g_ClientEntList_141F33F58[handle & 0xffffu].serial == (handle >> 16)
        ? ClientHandles::g_ClientEntList_141F33F58[handle & 0xffffu].entity : nullptr;
}

extern "C" void SetVecResult_1406E7C30(void*, float, float, float, float);
}

// @decomp va=0x14073c060 symbol=UpdateAmmoColor_14073C060 status=cleaned name=UpdateAmmoColor subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateAmmoColor_14073C060(void* self)
{
    auto* player = reinterpret_cast<Player*>(ClientHandles::ResolveLocalByIndex(ClientHandles::g_LocalPlayer_14172E9CC));
    if (!player)
        return;
    auto* weapon = reinterpret_cast<Weapon*>(ResolveAmmoWeapon(player->weapon));
    if (weapon && weapon->capacity > 0)
    {
        if (weapon->remaining * 10u <= static_cast<u32>(weapon->capacity))
            SetVecResult_1406E7C30(self, 1.0f, 0.69f, 0.65f, 0.0f);
        else
            SetVecResult_1406E7C30(self, 1.0f, 1.0f, 1.0f, 0.0f);
        return;
    }
    SetVecResult_1406E7C30(self, 1.0f, 1.0f, 1.0f, 0.0f);
}
