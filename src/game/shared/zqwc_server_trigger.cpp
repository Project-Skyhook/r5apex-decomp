// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerWeaponTrigger
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
};

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_ServerEntries_14241F1A8[];
static FORCEINLINE byte* Resolve(const unsigned& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ServerEntries_14241F1A8[int(handle & 65535)];
    return entry.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle >> 16)) ? entry.entity : nullptr;
}


extern "C" Weapon* g_WeaponGlobals_14D4EC368;
extern "C" Weapon* GetSlot_140B53440(Weapon*, unsigned);

static DECOMP_NOINLINE bool GraceWindow_140FEAB90(Weapon* self)
{
    float start = self->Field<float>(0x153c);
    bool active = start > self->Field<float>(0x1540) && start != 0.f;
    if (self->Field<byte>(0x1ccc))
    {
        float duration = self->Field<float>(0x1ca4);
        if ((g_WeaponGlobals_14D4EC368->Field<float>(0x28) - start < duration || !(duration > 0.f)) && active)
            return true;
    }
    return false;
}
static DECOMP_NOINLINE bool CanSwitch_141002FD0(Weapon* self, Weapon* other)
{
    if (!other)
        return false;
    unsigned state = self->Field<unsigned>(0x2750);
    if (state-1 > 4 || state == 3 || state-4 <= 1)
        return true;
    if (self->Field<byte>(0x1a78) && self->Field<unsigned>(0x1234) == 17)
        return true;
    if (self->Field<unsigned>(0x1234)-5 > 1 && !GraceWindow_140FEAB90(self) && !self->Field<byte>(0x1551))
        return false;
    return self->Field<byte>(0x1cca) && other->Field<unsigned>(0x2750)-4 <= 1;
}
extern "C" void SwitchSlot_140B53AF0(Weapon*, unsigned);
extern "C" void Select_140B53D70(Weapon*, Weapon*);
extern "C" bool Ready_14101E070(Weapon*);
extern "C" bool ChargeInput_141008E50(Weapon*, bool, bool);
extern "C" bool Alternate_1410095E0(Weapon*);
extern "C" bool Fire_141009AB0(Weapon*);
extern "C" void Release_141009460(Weapon*);
extern "C" void Idle_1410078B0(Weapon*);
extern "C" void ServerSelect_141008170(Weapon*, bool);

static FORCEINLINE bool TryFire(Weapon* self, bool forced)
{
    if (self->Field<float>(0x1ca4) != 0.f && !self->Field<byte>(0x1cbc))
        return ChargeInput_141008E50(self, forced, true);
    if (self->Field<byte*>(0x15a8)[0x277] &&
        (self->Field<int>(0x2750) != 3 || !self->Field<byte>(0x1298)))
        return Alternate_1410095E0(self);
    return Fire_141009AB0(self);
}

// @decomp va=0x1410065b0 symbol=ServerTrigger_1410065B0 status=cleaned name=ServerTrigger subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerTrigger_1410065B0(Weapon* self, bool forced)
{
    using IsPlayer = bool (*)(Weapon*);
    Weapon* player = reinterpret_cast<Weapon*>(Resolve(self->Field<unsigned>(0x11f0)));
    if (!player || !player->Field<IsPlayer*>(0)[0x2e8 / 8](player))
        player = nullptr;
    Weapon* other = GetSlot_140B53440(player, self->Field<unsigned>(0x2930));
    if (other != self && CanSwitch_141002FD0(self, other))
    {
        if (other)
            SwitchSlot_140B53AF0(player, self->Field<unsigned>(0x2930));
        else
            Select_140B53D70(player, self);
        return;
    }
    bool held = !forced && (!self->Field<byte>(0x1a78) || (player->Field<byte>(0x60e0) & 1));
    if (self->Field<float>(0x1ca4) != 0.f || held || self->Field<byte>(0x1240) == 1)
    {
        if (self->Field<byte>(0x1240) == 1)
        {
            short slot = self->Field<short>(0x58);
            if (slot != -1)
                _InterlockedOr16(g_WeaponGlobals_14D4EC368->Field<short*>(0x78) + 32 + slot, 512);
            self->Field<byte>(0x1240) = 2;
        }
        if ((self->Field<byte>(0x197d) || Ready_14101E070(self)) && TryFire(self, forced))
            return;
    }
    if (!held && self->Field<float>(0x1ca4) == 0.f && self->Field<byte>(0x1240) != 2)
    {
        if (self->Field<byte*>(0x15a8)[0x277])
            Release_141009460(self);
        else if (self->Field<byte>(0x1a70) && (self->Field<byte>(0x197d) || Ready_14101E070(self)))
            TryFire(self, forced);
        else
            Idle_1410078B0(self);
        return;
    }
    if (self->Field<int>(0x1244) == -1 && (self->Field<byte>(0x1a79) || !Ready_14101E070(self)))
        ServerSelect_141008170(self, false);
}
}




