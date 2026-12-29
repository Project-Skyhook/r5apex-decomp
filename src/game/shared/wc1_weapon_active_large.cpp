// Source Engine game/shared: C_WeaponX::Weapon_SetActive implementation.
#include "tier0/platform.h"

namespace
{
struct Definition
{
    byte pad[0x1aa];
    bool follow;
};
struct Effect
{
    byte pad[0x98];
    Definition* definition;
};
struct Record
{
    byte pad[32];
    Effect* effect;
};
struct Weapon
{
    struct Methods
    {
        void* pad[101];
        void (*Refresh)(Weapon*);
    }* methods;
    byte reserved[0x503 - 8];
    bool active;
    byte pad[0x830 - 0x504];
    Record* records;
    s64 capacity, grow;
    int count, unused;
    int frame;
};
struct Globals
{
    byte pad[8];
    int frame;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" bool Ready_140A3A8F0(Weapon*);
extern "C" void Reset_140A440A0(Weapon*, int);
extern "C" void SetEffectState_140B19220(Effect*, bool);
}

// @decomp va=0x140a3a320 symbol=Weapon_SetActive_140A3A320 status=cleaned name=C_WeaponX::Weapon_SetActive subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetActive_140A3A320(Weapon* weapon, bool active)
{
    if (active && !Ready_140A3A8F0(weapon))
        Reset_140A440A0(weapon, 0);
    weapon->active = active;
    weapon->methods->Refresh(weapon);
    weapon->frame = g_Globals_14171F448->frame;
    int count = weapon->count;
    for (int i = 0; i < count; ++i)
    {
        Effect* effect = weapon->records[i].effect;
        if (effect && (!effect->definition || effect->definition->follow))
            SetEffectState_140B19220(effect, active);
    }
}
