// Choose a weapon response or defend against a target in the forward half-plane.
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace ServerWeaponReaction
{

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Entry
{
    byte* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entries_14241F1A8[];
static FORCEINLINE byte* CheckedSlot(unsigned handle)
{
    const auto& slot = g_Entries_14241F1A8[int((u16)handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}
static FORCEINLINE byte* Resolve(unsigned handle)
{
    return handle == ~0u ? nullptr : CheckedSlot(handle);
}

struct Vec { float x, y, z; };
extern "C" void Transform_140D00790(byte*);
extern "C" void SinCos_1403184D0(float, float*, float*);
extern "C" byte* g_WeaponGlobals_14D4EC368;

static FORCEINLINE void Update(byte* self)
{
    if (byte(Field<u32>(self, 0x230) >> 11) & 1)
        Transform_140D00790(self);
}

extern "C" bool Blocked_141030950(byte*);
extern "C" bool CanDefendAgainst_14102FD10(byte*, byte*);
extern "C" void AIDefense_14102FED0(byte*, byte*);
extern "C" bool NPC_CheckHealthRoll_Sv_1410303b0(byte*);
extern "C" void Respond_14102FA40(byte*, byte*, float);

static FORCEINLINE byte* LookupSlot(const unsigned& src)
{
    const unsigned handle = src;
    const auto& slot = g_Entries_14241F1A8[handle == ~0u ? 0xffffu : (handle & 0xffffu)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

static FORCEINLINE byte* Lookup(const unsigned& src)
{
    return src == ~0u ? nullptr : LookupSlot(src);
}

static FORCEINLINE bool Facing(byte* self, byte* target)
{
    Update(target);
    Update(self);
    const Vec& from = Field<Vec>(self, 0x450);
    const Vec& to = Field<Vec>(target, 0x450);
    Update(self);
    Vec forward;
    forward.z = 0.f;
    SinCos_1403184D0(Field<float>(self, 0x460) * 0.01745329238474369f, &forward.y, &forward.x);
    return (to.x - from.x) * forward.x + (to.y - from.y) * forward.y + (to.z - from.z) * forward.z > 0.f;
}

static FORCEINLINE bool Aiming(byte* self)
{
    const int mode = Field<int>(self, 0x6ab0);
    return mode == 1 || mode == 2;
}

// @decomp va=0x1410306b0 symbol=AIReact_1410306B0 status=cleaned name=AIReact subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool AIReact_1410306B0(byte* self, byte* target, int priority)
{
    if (Blocked_141030950(self))
        return false;
    int* state = Field<int*>(self, 0x5980);
    bool facing;
    if (state && *state == 0x52)
        goto rejected;
    facing = Facing(self, target);
    if (self[0x6a94])
    {
        const float value = Field<float(**)(byte*)>(target, 0)[0x498 / 8](target);
        if (Field<float>(g_WeaponGlobals_14D4EC368, 0x10) - Field<float>(self, 0x5d00) > 2.f && !facing)
            return false;
        if (Aiming(self) && Resolve(Field<unsigned>(self, 0x6ab4)))
        {
            byte* weapon = CheckedSlot(Field<unsigned>(self, 0x6ab4));
            if (weapon && Field<float>(weapon, 0x22c8) > value)
                goto defend;
        }
        if (NPC_CheckHealthRoll_Sv_1410303b0(self) && Aiming(self) && Lookup(Field<unsigned>(self, 0x6ab4)))
        {
            byte* weapon = LookupSlot(Field<unsigned>(self, 0x6ab4));
            if (weapon)
            {
                if (Field<float>(self, 0x6a98) > 0.f || priority > 2)
                    Respond_14102FA40(self, weapon, Field<float>(weapon, 0x22bc));
                else
                    Respond_14102FA40(self, weapon, Field<float>(weapon, 0x22b8));
                return true;
            }
        }
    }
defend:
    if (facing && CanDefendAgainst_14102FD10(self, target) && NPC_CheckHealthRoll_Sv_1410303b0(self))
    {
        AIDefense_14102FED0(self, target);
        return true;
    }
rejected:
    return false;
}
}
