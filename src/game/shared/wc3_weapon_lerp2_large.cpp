// Source Engine game/shared: InterpolateWeaponSetting implementation.
#include "tier0/platform.h"
#include <intrin.h>

struct Entity;
struct OwnerMethods
{
    void* other[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
};

struct Entity
{
    OwnerMethods* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE Entity* Resolve(u32 handle)
{
    return handle != ~0u && g_Entries_14241F1A8[u16(handle)].serial == (handle >> 16)
        ? g_Entries_14241F1A8[u16(handle)].entity : nullptr;
}

extern "C" float GetAimFraction_140BEE700(Entity*);

static FORCEINLINE float Value(const byte* weapon, int offset)
{
    return *reinterpret_cast<const float*>(weapon + offset);
}

static FORCEINLINE float Interpolate(const byte* weapon, int offset, float fraction)
{
    float start = Value(weapon, offset);
    return start + (Value(weapon, offset + 4) - start) * fraction;
}

extern "C" bool UsesWeaponTransition_14101C430(byte*);
extern "C" float WeaponTransitionFraction_14101C4A0(byte*);

// @decomp va=0x14101be50 symbol=InterpolateWeaponSetting_14101BE50 status=cleaned name=InterpolateWeaponSetting subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float InterpolateWeaponSetting_14101BE50(byte* self)
{
    Entity* owner = Resolve(*reinterpret_cast<u32*>(self + 0x11f0));
    if (owner && owner->methods->IsPlayer(owner))
    {
        if (self[0x1808])
            return Interpolate(self, 0x17f8, GetAimFraction_140BEE700(owner));
        if (UsesWeaponTransition_14101C430(self))
            return Interpolate(self, 0x17f8, WeaponTransitionFraction_14101C4A0(self));
    }
    return Value(self, 0x17f8);
}
