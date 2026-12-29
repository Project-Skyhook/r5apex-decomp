// Source Engine: Transitions weapon state and notifies its resolved owning entity.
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

extern "C" byte* GetWeaponModel_140678300(byte*, byte*);
extern "C" void UpdateWeaponModel_1407E2D90(byte*, byte*, byte*, byte*);
}

// @decomp va=0x140a43910 symbol=Weapon_SetState_140A43910 status=cleaned name=Weapon_SetState subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetState_140A43910(byte* self, int state)
{
    auto& current = *reinterpret_cast<int*>(self + 0x1344);
    if (current == state)
        return;

    if (current == 21 && reinterpret_cast<signed char*>(self + 0x13B3)[(self[0x13BB] - 1) & 7] < 0)
    {
        byte* owner = Resolve(*reinterpret_cast<unsigned*>(self + 0x1300));
        byte* model = GetWeaponModel_140678300(owner, self);
        UpdateWeaponModel_1407E2D90(model, self, *reinterpret_cast<byte**>(self + 0x16B8), self + 0x1870);
    }
    current = state;
    self[0x134A] = state == 10;
}
