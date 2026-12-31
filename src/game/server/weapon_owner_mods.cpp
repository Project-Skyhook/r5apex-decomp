#include "game/server/weapon_clip_network.h"
#include <intrin.h>

namespace
{
struct Weapon
{
    byte pad[0x1574];
    u32 ownerMods;
    u32 localMods;
    u32 mods;
    byte pad2[0x28];
    const byte* info;
};

struct Player
{
    byte pad[0x71c8];
    const char* names[8];
    size_t count;
};
static_assert(offsetof(Player, count) == 0x7208, "Owner mod name count");
static_assert(offsetof(Weapon, info) == 0x15a8, "Weapon settings");
}

extern "C" bool FindEntityNameIndex_140C77910(const char* name, const byte* settings, u32* index);
extern "C" bool RefreshWeaponMods_14101B6B0(byte* weapon);

// @decomp va=0x141000020 symbol=SetOwner_141000020 status=cleaned name=UpdateOwnerMods subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetOwner_141000020(byte* self, byte* player)
{
    auto* weapon = reinterpret_cast<Weapon*>(self);
    const auto* owner = reinterpret_cast<const Player*>(player);
    u32 ownerMask = weapon->ownerMods;
    if (ownerMask)
    {
        NetworkScript::MarkNetworkChange(self + 0x58);
        weapon->ownerMods = 0;
        ownerMask = 0;
    }

    if (owner)
    {
        const Player* current = owner;
        NetworkScript::MarkNetworkChange(self + 0x58);
        const size_t count = current->count;
        ownerMask = 0;
        const byte* info = weapon->info;
        for (size_t i = 0; i < count; ++i)
        {
            u32 index;
            if (FindEntityNameIndex_140C77910(current->names[i], info, &index))
            {
                // The weapon settings loader accepts at most 31 mod definitions.
                const u32 raw = 1u << index;
                const u32 bit = _mm_cvtsi128_si32(_mm_cvtsi32_si128(raw));
                ownerMask |= bit;
            }
        }
        weapon->ownerMods = ownerMask;
    }

    const u32 mods = ownerMask | weapon->localMods;
    if (mods != weapon->mods)
    {
        NetworkScript::MarkNetworkChange(self + 0x58);
        weapon->mods = mods;
        RefreshWeaponMods_14101B6B0(self);
    }
}
