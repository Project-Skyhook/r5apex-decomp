#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Player
{
    byte pad[0x5e70];
    int m_ammoPoolCapacity;
};

struct Entry
{
    Player* player;
    u32 serial;
    byte pad[0x24];
};

struct Globals
{
    byte pad[0x78];
    short* flags;
};

struct Settings
{
    byte pad[0x268];
    int ammoType;
};

extern "C" Globals* g_server_14D4EC368;
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void AmmoPoolSetInternal_140BE84D0(Player*, int type, int count);

struct Weapon
{
    byte pad[0x58];
    short edict;
    byte gap[0x11f0 - 0x5a];
    u32 owner;
    byte gap2[0x1228 - 0x11f4];
    u32 m_ammoInStockpile;
    byte gap3[0x15a8 - 0x122c];
    Settings* settings;
    byte gap4[0x1acc - 0x15b0];
    int capacity;

    FORCEINLINE Player* GetOwner() const
    {
        if (owner == ~0u)
            return nullptr;
        const Entry& entry = g_Entries_14241F1A8[u16(owner)];
        return entry.serial == owner >> 16 ? entry.player : nullptr;
    }

    FORCEINLINE void SetStockpile(u32 count)
    {
        if (m_ammoInStockpile != count)
        {
            if (edict != -1)
                _InterlockedOr16(g_server_14D4EC368->flags + edict + 32, 0x200);
            m_ammoInStockpile = count;
        }
    }
};
}

// @decomp va=0x14101da80 size=153 symbol=SetAmmoStockpile_14101DA80 status=cleaned subsys=weapons_and_combat
extern "C" void SetAmmoStockpile_14101DA80(Weapon* weapon, int usePool, u32 count)
{
    if (!usePool)
    {
        u32 limit = weapon->capacity > 0 ? weapon->capacity : 0;
        weapon->SetStockpile(count < limit ? count : limit);
    }
    else
    {
        Player* owner = weapon->GetOwner();
        AmmoPoolSetInternal_140BE84D0(owner, weapon->settings->ammoType, count);
    }
}

// @decomp va=0x14101db20 size=153 symbol=FillAmmoStockpile_14101DB20 status=cleaned subsys=weapons_and_combat
extern "C" void FillAmmoStockpile_14101DB20(Weapon* weapon, int usePool)
{
    if (!usePool)
    {
        u32 limit = weapon->capacity > 0 ? weapon->capacity : 0;
        weapon->SetStockpile(limit);
    }
    else
    {
        Player* owner = weapon->GetOwner();
        AmmoPoolSetInternal_140BE84D0(owner, weapon->settings->ammoType, owner->m_ammoPoolCapacity);
    }
}
