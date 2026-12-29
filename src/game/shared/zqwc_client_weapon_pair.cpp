// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
static FORCEINLINE byte* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


using Check = bool(*)(byte*);
using Get = byte*(*)(byte*);
extern "C" byte* Active_140867C00(byte*, int);

static FORCEINLINE bool IsPlayer(byte* entity)
{
    return Field<Check*>(entity, 0)[0x4b8/8](entity);
}

static FORCEINLINE bool Special(byte* weapon)
{
    int mode = Field<int>(weapon, 0x27e0);
    return mode >= 1 && mode <= 5;
}

static FORCEINLINE bool Equipped(byte* player, byte** item)
{
    signed char index = Field<signed char>(player, 0x1700);
    if (index != -3 && index != -1)
    {
        byte* slots = Field<Get*>(player, 0)[0x850/8](player);
        if ((byte)index < 9)
        {
            byte* weapon = Resolve(reinterpret_cast<unsigned*>(slots + 8)[index]);
            _ReadWriteBarrier();
            if (weapon && !Special(weapon))
                { *item = weapon; return true; }
        }
    }
    byte* weapon = Resolve(Field<unsigned>(player, 0x16f4));
    if (weapon)
    {
        bool standard = !Special(weapon) && Field<int>(Field<byte*>(weapon, 0x16b8), 0x264) == 2;
        int mode = _mm_cvtsi128_si32(_mm_cvtsi32_si128(Field<int>(weapon, 0x27e0)));
        bool alternate = mode >= 1 && mode <= 5 && weapon[0x1b0e];
        if (standard || alternate)
            { *item = weapon; return true; }
    }
    return false;
}

// @decomp va=0x140a61020 symbol=WeaponPair_140A61020 status=cleaned name=WeaponPair subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void WeaponPair_140A61020(byte* self, byte* volatile* weapon, byte* volatile* owner)
{
    if (Field<Check*>(self, 0)[0x5f0/8](self))
    {
        byte* entity = Resolve(Field<unsigned>(self, 0x1300));
        *weapon = self;
        *owner = entity;
        return;
    }
    if (IsPlayer(self))
    {
        byte* player = IsPlayer(self) ? self : nullptr;
        byte* item;
        if (Equipped(player, &item))
        {
            *weapon = item;
            *owner = player;
            return;
        }
        item = Active_140867C00(player, 0);
        if (item)
        {
            *weapon = item;
            *owner = player;
            return;
        }
    }
    if (IsPlayer(self) || Field<Check*>(self, 0)[0x598/8](self))
    {
        byte* data = Field<Get*>(self, 0)[0x848/8](self);
        byte* item = Resolve(Field<unsigned>(data, 0x44));
        if (item)
        {
            *weapon = item;
            *owner = self;
            return;
        }
    }
    *weapon = nullptr;
    *owner = nullptr;
}
