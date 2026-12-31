// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <emmintrin.h>
#include <intrin.h>

extern "C" u8 g_EntitySlots_14241F1A8[];
extern "C" u8* g_WeaponGlobals_14D4EC368;

extern "C" void sub_140B4DAA0(u8* self);
extern "C" void sub_140BE3CA0(u8* pOwner, u8* self);
extern "C" bool sub_140FF8F00(u8* self, int seq);
extern "C" bool sub_140FFC9C0(u8* self);
extern "C" bool sub_141002A80(u8* pOwner, u8* self);
extern "C" bool sub_141003560(u8* self, u8* pOwner);
extern "C" bool sub_141004770(u8* self, u8* pOwner);
extern "C" bool sub_141004A50(u8* self, u8* pOwner);
extern "C" int sub_14101B080(u8* self, int seq);

namespace
{
struct WeaponSettings
{
    byte reserved[0x277];
    bool checkSwitch;
};

struct Weapon
{
    byte pad[0x1230];
    float nextSwitch;
    byte pad1234[0x15a8 - 0x1234];
    WeaponSettings* settings;
    byte pad15b0[0x1964 - 0x15b0];
    bool switching;
    byte pad1965[0x2750 - 0x1965];
    u32 state;
    byte pad2754[0x2930 - 0x2754];
    int slot;
};

extern "C" Weapon* GetOffhandBySlot_140B53440(void*, int);
extern "C" bool Weapon_CanSwitchTo_w3k(Weapon*, Weapon*);
extern "C" bool CanSwitchNow_141006870(Weapon*, int);
extern "C" void SwitchOffhand_140B53AF0(void*, int);

static FORCEINLINE bool CanSwitchNow(Weapon* wep)
{
    if (!wep->settings->checkSwitch)
        return false;
    return CanSwitchNow_141006870(wep, 0);
}
}

// @decomp va=0x141003050 symbol=CanSwitchWeapon_141003050 status=cleaned name=Server_CanSwitchWeapon subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CanSwitchWeapon_141003050(void* ctx, Weapon* wep)
{
    int slot = wep->slot;
    Weapon* other = GetOffhandBySlot_140B53440(ctx, slot);
    if (!other || other == wep)
        goto reject;
    if (!Weapon_CanSwitchTo_w3k(wep, other))
        goto reject;
    if (CanSwitchNow(wep))
    {
        SwitchOffhand_140B53AF0(ctx, slot);
        return true;
    }
    if (other->state - 4u <= 1u ||
        other->switching != 0 ||
        *reinterpret_cast<float*>(g_WeaponGlobals_14D4EC368 + 0x28) >= wep->nextSwitch)
    {
        SwitchOffhand_140B53AF0(ctx, slot);
        return true;
    }
reject:
    return false;
}

static FORCEINLINE u8* ResolveServerOwner(const u32& h)
{
    using IsPlayerFn = bool (*)(u8*);
    if (h != 0xFFFFFFFFu)
    {
        u64 idx = (u16)h;
        u64 off = (idx + idx * 2) * 16;
        if (*(u32*)(g_EntitySlots_14241F1A8 + off + 8) == (h >> 16))
        {
            u8* p = *(u8**)(g_EntitySlots_14241F1A8 + off);
            if (p && (*(IsPlayerFn**)p)[0x2E8 / 8](p))
                return p;
        }
    }
    return nullptr;
}

static FORCEINLINE float Time()
{
    return *(float*)(g_WeaponGlobals_14D4EC368 + 0x28);
}

static FORCEINLINE float EffectiveTime(u8* self)
{
    float time = Time();
    if ((*(int*)(self + 0x1814) > 0 || (!*(int*)(self + 0x2750) && !self[0x1961])) && *(int*)(self + 0x29BC) > 0)
        time = *(float*)(self + 0x1200);
    return time;
}

template<bool ReloadGlobals>
static FORCEINLINE void Decay(u8* self, size_t off, u8*& globals)
{
    using DirtyFn = void (*)(u8*, void*);
    float& value = *(float*)(self + off);
    if (value > 0.0f)
    {
        float amount = *(float*)(self + 0x1F98) * *(float*)(globals + 0x30);
        float next = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value - amount), _mm_set_ss(0.0f)));
        if (value != next)
        {
            (*(DirtyFn**)(self + 0x1258))[0](self + 0x1258, &value);
            if (ReloadGlobals)
                globals = g_WeaponGlobals_14D4EC368;
            _ReadBarrier();
            value = next;
        }
    }
}

static FORCEINLINE void Finalize(u8* self, u8* pOwner, u8* global, u8 flag)
{
    if (flag != 1)
    {
        s16 idx = *(s16*)(self + 0x58);
        if (idx != -1)
            _InterlockedOr16((short*)(*(u8**)(global + 0x78) + (s64)idx * 2 + 0x40), 0x200);
        self[0x1239] = 1;
    }
    sub_140BE3CA0(pOwner, self);
}

// Updates server weapon heat decay, state transitions, and idle animation playback.
// @decomp va=0x141003110 size=680 symbol=UpdateServerWeapon_141003110 status=cleaned name=CWeaponX_WeaponUpdate subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateServerWeapon_141003110(u8* self)
{
    u8* owner = ResolveServerOwner(*(u32*)(self + 0x11F0));
    if (EffectiveTime(self) >= *(float*)(self + 0x1F9C) + *(float*)(self + 0x1278))
    {
        u8* globals = g_WeaponGlobals_14D4EC368;
        Decay<true>(self, 0x1270, globals);
        Decay<false>(self, 0x1274, globals);
    }
    sub_140B4DAA0(self);
    if (sub_141004A50(self, owner))
        return;
    const int currentFlag = self[0x1239];
    u8* global = g_WeaponGlobals_14D4EC368;
    if (currentFlag || (*(int*)(self + 0x1234) == 11 && *(float*)(global + 0x28) >= *(float*)(self + 0x11f8)))
    {
        Finalize(self, owner, global, currentFlag);
        return;
    }
    if (*(int*)(self + 0x1234) == 11)
        return;
    if (sub_141004770(self, owner) || CanSwitchWeapon_141003050(owner, reinterpret_cast<Weapon*>(self)) || sub_141003560(self, owner))
        return;
    if (*(int*)(self + 0x1234) == 21 && !(Time() >= *(float*)(self + 0x11F8)))
        return;
    if (sub_141002A80(owner, self))
        return;
    if (*(int*)(self + 0x121C) == 6 &&
        (*(int*)(self + 0x1218) != 6 || *(int*)(self + 0xFE0) != *(int*)(self + 0x1214)) &&
        sub_140FFC9C0(self))
    {
        int activity = *(int*)(self + 0x1218);
        int selected = sub_14101B080(self, activity);
        if (selected == activity || !sub_140FF8F00(self, selected))
            sub_140FF8F00(self, activity);
    }
}
