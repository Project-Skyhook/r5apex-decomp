// @decomp-flags /fp:precise
// Source Engine: Updates weapon discharge timer/state and returns discharge readiness.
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
        auto& slot = g_Entities_141F33F58[handle & 0xFFFF];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

extern "C" byte* g_GlobalVars_14171F448;
extern "C" void WeaponUpdate_140A46BB0(byte*);
}

// @decomp va=0x140a49b80 symbol=Weapon_UpdateDischarge_140A49B80 status=cleaned name=Weapon_UpdateDischarge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_UpdateDischarge_140A49B80(byte* self)
{
    byte* owner = Resolve(*reinterpret_cast<unsigned*>(self + 0x1300));
    using Query = byte* (*)(byte*);
    byte* player = owner ? (*reinterpret_cast<Query**>(owner))[0x550 / 8](owner) : nullptr;
    if (*reinterpret_cast<int*>(self + 0x1344) == 7)
    {
        float time = *reinterpret_cast<float*>(g_GlobalVars_14171F448 + 0x28);
        if (*reinterpret_cast<float*>(self + 0x1678) > time)
        {
            if (player[0x730] || !(time >= *reinterpret_cast<float*>(player + 0x1790))
                || !(*reinterpret_cast<float*>(player + 0x1794) >= time))
                return false;
        }
    }
    WeaponUpdate_140A46BB0(self);
    return true;
}
