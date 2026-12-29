// Source Engine: Dispatches an action callback on a weapon and its resolved owner.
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

extern "C" void WeaponDispatch_140A4D550(byte*, const char*);
}

// @decomp va=0x140a3e5d0 symbol=Weapon_DispatchAction_140A3E5D0 status=cleaned name=Weapon_DispatchAction subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_DispatchAction_140A3E5D0(byte* self)
{
    byte* owner = Resolve(*reinterpret_cast<unsigned*>(self + 0x1300));
    if (!owner)
        return;
    using Query = byte* (*)(byte*);
    byte* player = (*reinterpret_cast<Query**>(owner))[0x550 / 8](owner);
    int mask = *reinterpret_cast<int*>(self + 0x29C0) == 1 ? 0x30000 : 1;
    if (!(*reinterpret_cast<int*>(player + 0x25E0) & mask))
        return;

    int state = *reinterpret_cast<int*>(self + 0x1344);
    if (state == 0 || state == 9)
    {
        byte* definition = *reinterpret_cast<byte**>(self + 0x16B8);
        auto offset = *reinterpret_cast<unsigned short*>(definition + 0x676);
        if (offset)
            WeaponDispatch_140A4D550(self, reinterpret_cast<char*>(definition + 0x6E4) + offset);
    }
}
