// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include <intrin.h>

namespace
{
extern "C" byte* g_WeaponGlobals_14D4EC368;

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE void Changed(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + 0x20 + index, 0x200);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entries_14241F1A8[int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

using Check = bool (*)(byte*);
using Inventory = byte* (*)(byte*);
using Event = void (*)(byte*, byte*, int, float);
using Sequence = void (*)(byte*, byte*, int, float, float, bool);
extern "C" void PrepareSlot_140B539D0(byte*, int);
extern "C" byte* FindWeapon_140B53310(byte*, int);
extern "C" void AssignSlot_140B524D0(byte*, int, byte*);
extern "C" bool Fallback_141007AD0(byte*, bool);
extern "C" bool StartActivity_1410087B0(byte*, bool, bool);
extern "C" void SetSlot_140BFBF50(byte*, int);
extern "C" void Player_ResetNetVarsA_140BF2CD0(byte*);
}

// @decomp va=0x140b53d70 symbol=UpdateWeaponSlot_140B53D70 status=cleaned name=UpdateWeaponSlot subsys=particles
extern "C" DECOMP_NOINLINE void UpdateWeaponSlot_140B53D70(byte* owner, byte* weapon)
{
    if (owner[0x1718])
    {
        byte* settings = Field<byte*>(weapon, 0x15a8);
        if (Field<Check*>(owner, 0)[0x230 / 8](owner))
        {
            if (settings[0x275])
            {
                Field<Event*>(owner, 0)[0xa70 / 8](owner, weapon, 0x317, 0.f);
                Field<Event*>(owner, 0)[0xa70 / 8](owner, weapon, 0x31a, 0.f);
            }
            if (settings[0x276])
                Field<Event*>(owner, 0)[0xa70 / 8](owner, weapon, 0x319, 0.f);
        }
        if (settings[0x275])
            Field<Sequence*>(owner, 0)[0xa68 / 8](owner, weapon, 0x318, -1.f, -1.f, true);
        else if (settings[0x274])
            Field<Event*>(owner, 0)[0xa70 / 8](owner, weapon, 0x31a, Field<float>(weapon, 0x1dac));
    }
    int slot = Field<int>(weapon, 0x2930);
    PrepareSlot_140B539D0(owner, slot);
    byte* player = Field<Check*>(owner, 0)[0x2e8 / 8](owner) ? owner : nullptr;
    byte* selected = FindWeapon_140B53310(owner, slot);
    if (selected)
    {
        if (player)
        {
            AssignSlot_140B524D0(player, slot, selected);
            volatile byte invalidSlot = 0xff;
            if (player[0x16d8 + slot] != 0xff)
            {
                Changed(player);
                player[0x16d8 + slot] = 0xff;
            }
        }
        if (player && unsigned(Field<int>(weapon, 0x2750)) - 4 <= 1 && !Field<bool>(weapon, 0x1965))
            StartActivity_1410087B0(selected, false, true);
        else
            Fallback_141007AD0(selected, Field<bool>(weapon, 0x1965));
    }
    else
    {
        byte* inventory = Field<Inventory*>(owner, 0)[0xa58 / 8](owner);
        byte* alternate = Resolve(Field<unsigned>(inventory, 0x44 + size_t(slot) * 4));
        if (alternate && !Field<bool>(weapon, 0x1965))
        {
            if (player && unsigned(Field<int>(weapon, 0x2750)) - 4 <= 1)
                StartActivity_1410087B0(alternate, false, true);
            else if (weapon[0x1966])
                Fallback_141007AD0(alternate, false);
            else
                StartActivity_1410087B0(alternate, false, false);
        }
    }
    if (player)
    {
        unsigned mask = Field<unsigned>(player, 0x61f8);
        int next = _mm_cvtsi128_si32(_mm_cvtsi32_si128(slot)) + 1;
        unsigned bit = (next - 1) & 255;
        if (!(mask & (1u << bit)) &&
            (Field<float>(player, 0x61d8 + size_t(slot) * 4) <= 0.f))
            SetSlot_140BFBF50(player, next);
        if (player[0x6ecc])
            Player_ResetNetVarsA_140BF2CD0(player);
    }
}
