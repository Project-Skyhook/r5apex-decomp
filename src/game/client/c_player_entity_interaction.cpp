#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity;

struct EntityMethods
{
    void* reserved[0x2c0 / 8];
    int (*GetTeam)(const Entity*);
};

struct Entity
{
    EntityMethods* methods;
    byte reserved08[0x124 - 8];
    unsigned owner;
    byte reserved128[0x43c - 0x128];
    unsigned alternateOwner;
    byte reserved440[0x8c4 - 0x440];
    unsigned interactionFlags;
};

struct Player
{
    byte reserved[0x3f0];
    int team;
    byte reserved3f4[0x2240 - 0x3f4];
    const byte* scriptData;
};

struct Slot
{
    const Entity* entity;
    unsigned serial;
    byte reserved[0x14];
};

extern "C" unsigned g_PlayerInteractionEnabledOffset_142385AD8;
extern "C" unsigned g_PlayerClassDataOffset_1423880E0;
extern "C" Slot g_Entities_141F33F58[];
extern "C" bool CompareInteractionTeams_14082D8A0(int, int);

FORCEINLINE const Entity* Resolve(unsigned handle, const Slot* slots)
{
    if (handle != ~0u)
    {
        const Slot& slot = slots[static_cast<u16>(handle)];
        return slot.serial == handle >> 16 ? slot.entity : nullptr;
    }
    return nullptr;
}

FORCEINLINE const Entity* ResolveAlternate(unsigned handle, const Slot* slots)
{
    unsigned bits;
    _addcarry_u32(0, handle, 0, &bits);
    return Resolve(bits, slots);
}
}

// @decomp va=0x140867910 symbol=PlayerCanInteractWithEntity_140867910 status=cleaned name=PlayerCanInteractWithEntity subsys=client_entities
extern "C" DECOMP_NOINLINE bool PlayerCanInteractWithEntity_140867910(const Player* player, const Entity* target)
{
    const byte* settings = player->scriptData;
    if (!settings[g_PlayerInteractionEnabledOffset_142385AD8] &&
        !(static_cast<byte>(target->interactionFlags >> 20) & 1))
        return false;

    u64 playerBits;
    _addcarry_u64(0, reinterpret_cast<u64>(player), 0, &playerBits);
    player = reinterpret_cast<const Player*>(playerBits);
    const unsigned flags = target->interactionFlags;
    if (!flags)
        return false;
    if ((flags & 0x1b) == 0x1b)
        return true;

    const int playerClass = *reinterpret_cast<const int*>(settings + g_PlayerClassDataOffset_1423880E0);
    if (((static_cast<unsigned>(playerClass) - 1u) & ~2u) == 0 && !(flags & 2))
        return false;
    if ((static_cast<unsigned>(playerClass) & ~6u) == 0 && playerClass != 6 && !(flags & 1))
        return false;

    if (flags & 4)
    {
        auto* slots = g_Entities_141F33F58;
        if (reinterpret_cast<const Entity*>(player) == Resolve(target->owner, slots) ||
            reinterpret_cast<const Entity*>(player) == ResolveAlternate(target->alternateOwner, slots))
            return true;
    }
    if ((flags & 0x18) == 0x18)
        return true;
    if (flags & 8)
    {
        const int team = player->team;
        return team == target->methods->GetTeam(target);
    }
    if (flags & 0x10)
    {
        const int team = player->team;
        return CompareInteractionTeams_14082D8A0(team, target->methods->GetTeam(target));
    }
    return false;
}
