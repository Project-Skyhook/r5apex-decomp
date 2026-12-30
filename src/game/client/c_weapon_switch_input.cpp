// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
union Handle
{
    unsigned value;
    struct { u16 index, serial; };
};

struct EntityInfo
{
    void* entity;
    unsigned serial;
    byte reserved[20];
};

struct Player
{
    byte reserved[0x16dc];
    unsigned slots[6];
    byte reserved16F4[0x1bec - 0x16f4];
    int field1BEC;
    byte reserved1BF0[0x2184 - 0x1bf0];
    u8 blocked;
};

struct Weapon
{
    byte reserved0[0x1344];
    unsigned state;
    byte reserved1[0x27e0 - 0x1348];
    int kind, mode;
};

struct WeaponSwitch;
struct SwitchVtable
{
    void* beforeConfirm[0x60 / sizeof(void*)];
    void (*confirm)(WeaponSwitch*);
    void* beforeGetTime[(0x210 - 0x68) / sizeof(void*)];
    float (*getTime)(WeaponSwitch*);
    void (*setTime)(WeaponSwitch*, float);
};

struct WeaponSwitch
{
    SwitchVtable* vtable;
};

struct Timing
{
    byte reserved[16];
    float current;
};

extern "C"
{
    extern volatile Handle g_hLocalPlayer_141732B04;
    extern EntityInfo g_EntityList_141F33F58[];
    extern WeaponSwitch g_WeaponSwitch_1422D0710;
    extern Timing* g_Timing_14171F448;

    bool IsBlocked_140867F10(Player*);
    bool CheckWeaponMode_1407D12C0(Player*, int);
}

static FORCEINLINE Weapon* GetWeapon(unsigned index, const unsigned* current)
{
    if (index >= 6)
        return nullptr;
    if (*current == ~0u)
        return nullptr;
    if (g_EntityList_141F33F58[u16(*current)].serial != *current >> 16)
        return nullptr;
    return static_cast<Weapon*>(g_EntityList_141F33F58[u16(*current)].entity);
}
}

// @decomp va=0x1407008d0 symbol=UpdateWeaponSwitch_1407008D0 status=cleaned name=UpdateWeaponSwitch subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateWeaponSwitch_1407008D0()
{
    const unsigned local = g_hLocalPlayer_141732B04.value;
    if (local == ~0u)
        return;
    const auto& info = g_EntityList_141F33F58[static_cast<u16>(local)];
    if (info.serial != g_hLocalPlayer_141732B04.serial)
        return;
    auto* player = static_cast<Player*>(info.entity);
    if (!player || IsBlocked_140867F10(player) || player->blocked == 1)
        return;

    unsigned index = 0;
    for (s64 slot = 0; slot < 6; ++index, ++slot)
    {
        auto* weapon = GetWeapon(index, &player->slots[slot]);
        if (!weapon || weapon->kind != 3)
            continue;

        if (CheckWeaponMode_1407D12C0(player, weapon->mode))
            return;
        const float oldTime = g_WeaponSwitch_1422D0710.vtable->getTime(&g_WeaponSwitch_1422D0710);
        const float now = g_Timing_14171F448->current;
        const float delta = now - oldTime;
        if (delta < 0.0f || delta > 0.25f)
        {
            g_WeaponSwitch_1422D0710.vtable->setTime(&g_WeaponSwitch_1422D0710, now);
            return;
        }
        g_WeaponSwitch_1422D0710.vtable->setTime(&g_WeaponSwitch_1422D0710, 0.0f);
        if (player->field1BEC <= 0)
        {
            switch (weapon->state)
            {
            case 14: case 15: case 16: break;
            default: return;
            }
        }
        g_WeaponSwitch_1422D0710.vtable->confirm(&g_WeaponSwitch_1422D0710);
        return;
    }
}
