#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Weapon;
struct Player;
struct Slot
{
    Weapon* entity;
    unsigned serial;
    byte pad[36];
};
struct Definition
{
    byte pad[0x264];
    int category;
};
struct Entry
{
    byte pad[0x10];
    Definition* definition;
};
struct Config
{
    byte pad[0x6c];
    int allowDuplicate;
};
extern "C" Slot g_Slots_14241F1A8[];
extern "C" Entry* g_Definitions_142391238;
extern "C" Config* g_Config_14232B748;
extern "C" Weapon* FindInventoryWeapon_140B544E0(void*, const char*);
extern "C" bool Player_MatchesWeaponName_140B52440(Player*, Weapon*);

template<class T, class Owner>
static FORCEINLINE const T& Field(const Owner* owner, size_t offset)
{
    return *reinterpret_cast<const T*>(reinterpret_cast<const byte*>(owner) + offset);
}

static FORCEINLINE Weapon* Resolve(unsigned handle)
{
    if (handle != ~0u)
    {
        const auto& slot = g_Slots_14241F1A8[static_cast<u16>(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    const auto* a = reinterpret_cast<const byte*>(left);
    const auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }
    }
}
}

// @decomp va=0x140be4610 symbol=AllowInventoryWeapon_140BE4610 status=matched name=AllowInventoryWeapon subsys=particles
extern "C" DECOMP_NOINLINE bool AllowInventoryWeapon_140BE4610(Weapon* weapon, Player* player)
{
    if (!(Field<u64>(player, 0xae8) & Field<u64>(weapon, 0xae8)) || Field<int>(weapon, 0x3a0) != -1 || Field<byte>(player, 0x6ecc))
        return false;

    Weapon* primary = Resolve(Field<unsigned>(player, 0x16cc));
    if (primary && static_cast<unsigned>(Field<int>(weapon, 0x2750) - 1) > 4)
    {
        int type = Field<int>(primary, 0x2750);
        if (static_cast<unsigned>(type - 1) <= 4 && type != 3)
            return false;
        auto* definitions = g_Definitions_142391238;
        u64 definitionWordIndex;
        _addcarry_u64(0, Field<u16>(primary, 0x2948) * 3ull, 0, &definitionWordIndex);
        const auto* definition = *reinterpret_cast<Definition* const*>(reinterpret_cast<const byte*>(definitions) + definitionWordIndex * sizeof(void*) + offsetof(Entry, definition));
        if (definition->category == 2 && definitions[Field<u16>(weapon, 0x2948)].definition->category != 2)
            return false;
        if (!Compare_140466D30(&Field<char>(primary, 0x15b0), &Field<char>(weapon, 0x15b0)) &&
            Field<int>(primary, 0x157c) == Field<int>(weapon, 0x157c))
            return false;
    }
    else
    {
        const ptrdiff_t index = Field<int>(weapon, 0x19a0);
        if (static_cast<unsigned>(index) < 6)
        {
            Weapon* existing = Resolve(Field<unsigned>(player, 0x16b4 + index * 4));
            if (existing)
            {
                const int compared = Compare_140466D30(&Field<char>(weapon, 0x15b0), &Field<char>(existing, 0x15b0));
                if (!compared)
                    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(compared));
            }
        }
    }

    if (!g_Config_14232B748->allowDuplicate)
    {
        Weapon* existing = FindInventoryWeapon_140B544E0(reinterpret_cast<byte*>(player) + 0x1688, &Field<char>(weapon, 0x15b0));
        if (existing && Field<int>(existing, 0x157c) == Field<int>(weapon, 0x157c))
            return false;
    }
    if (!Player_MatchesWeaponName_140B52440(player, weapon))
        return false;
    return (~Field<byte>(weapon, 0x230) & 1) != 0;
}


