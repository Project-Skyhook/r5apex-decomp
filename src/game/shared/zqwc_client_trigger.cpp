// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientWeaponTrigger
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}


static FORCEINLINE byte* Other(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[int((u16)handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


extern "C" bool CanSwitch_140A3DE40(Weapon*, Weapon*);
extern "C" void SwitchSlot_1407CFD80(Weapon*, unsigned);
extern "C" void Select_1407CFFD0(Weapon*, Weapon*);
extern "C" bool Ready_140A5AC80(Weapon*);
extern "C" bool ChargeInput_140A44A70(Weapon*, bool, bool);
extern "C" bool Alternate_140A45100(Weapon*);
extern "C" bool Fire_140A45380(Weapon*);
extern "C" void Release_140A44FB0(Weapon*);
extern "C" void Idle_140A439B0(Weapon*);
extern "C" void ClientSelect_140A440A0(Weapon*, bool);

static FORCEINLINE bool TryFire(Weapon* self, bool forced)
{
    if (self->Field<float>(0x1d34) != 0.f && !self->Field<byte>(0x1d4c))
        return ChargeInput_140A44A70(self, forced, true);
    if (self->Field<byte*>(0x16b8)[0x277] &&
        (self->Field<int>(0x27e0) != 3 || !self->Field<byte>(0x13a8)))
        return Alternate_140A45100(self);
    return Fire_140A45380(self);
}

// @decomp va=0x140a42730 symbol=ClientTrigger_140A42730 status=matched name=ClientTrigger subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientTrigger_140A42730(Weapon* self, bool forced)
{
    using Get = Weapon* (*)(Weapon*);
    Weapon* owner = reinterpret_cast<Weapon*>(Resolve(self->Field<unsigned>(0x1300)));
    Weapon* player = owner ? owner->Field<Get*>(0)[0x550 / 8](owner) : nullptr;
    signed char slot = (&player->Field<signed char>(0x1716))[self->Field<unsigned>(0x29c0)];
    Weapon* other = nullptr;
    if (slot != -1)
    {
        Weapon* inventory = (Weapon*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)player->Field<Get*>(0)[0x850 / 8](player)));
        if (byte(slot) < 6)
            other = reinterpret_cast<Weapon*>(Other((&inventory->Field<volatile unsigned>(0x2c))[slot]));
    }
    if (other != self && CanSwitch_140A3DE40(self, other))
    {
        if (other)
            SwitchSlot_1407CFD80(player, self->Field<unsigned>(0x29c0));
        else
            Select_1407CFFD0(player, self);
        return;
    }
    bool held = !forced && (!self->Field<byte>(0x1b08) || (player->Field<byte>(0x25dc) & 1));
    if (self->Field<float>(0x1d34) != 0.f || held || self->Field<byte>(0x1350) == 1)
    {
        if (self->Field<byte>(0x1350) == 1)
            self->Field<byte>(0x1350) = 2;
        if ((self->Field<byte>(0x1a0d) || Ready_140A5AC80(self)) && TryFire(self, forced))
            return;
    }
    if (!held && self->Field<float>(0x1d34) == 0.f && self->Field<byte>(0x1350) != 2)
    {
        if (self->Field<byte*>(0x16b8)[0x277])
            Release_140A44FB0(self);
        else if (self->Field<byte>(0x1b00) && (self->Field<byte>(0x1a0d) || Ready_140A5AC80(self)))
            TryFire(self, forced);
        else
            Idle_140A439B0(self);
        return;
    }
    if (self->Field<int>(0x1354) == -1 && (self->Field<byte>(0x1b09) || !Ready_140A5AC80(self)))
        ClientSelect_140A440A0(self, false);
}
}


