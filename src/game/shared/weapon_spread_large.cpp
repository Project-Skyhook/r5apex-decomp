// Source Engine: Computes current weapon spread using weapon state and resolved owner.
#include "tier0/platform.h"

namespace
{
struct Slot
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};

extern "C" Slot g_Entities_141F33F58[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle != ~0u)
    {
        unsigned index = handle & 0xFFFF;
        if (g_Entities_141F33F58[index].serial == (handle >> 16))
            return g_Entities_141F33F58[index].entity;
    }
    return nullptr;
}

struct Weapon
{
    byte pad[0x1300];
    unsigned owner;
    byte pad2[0x1370 - 0x1304];
    float spread;
    byte pad3[0x1380 - 0x1374];
    float minimum;
    float maximum;
    byte pad4[0x1FC4 - 0x1388];
    float baseSpread;
    byte pad5[0x1FF4 - 0x1FC8];
    float overrideSpread;
};

extern "C" float GetFraction_140865D90(byte*);
}

// @decomp va=0x140a55bd0 symbol=Weapon_Spread_140A55BD0 status=cleaned name=Weapon_Spread subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_Spread_140A55BD0(Weapon* self)
{
    byte* owner = Resolve(self->owner);
    using Query = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Query**>(owner))[0x550 / 8](owner) : nullptr;
    float value;
    if (player)
    {
        float f = GetFraction_140865D90(player);
        value = self->minimum + (self->maximum - self->minimum) * f;
    }
    else
    {
        value = self->overrideSpread;
        if (value < 0)
            value = self->baseSpread;
    }

    return value + self->spread;
}
