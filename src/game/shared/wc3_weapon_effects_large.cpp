// Source Engine game/shared: ResetWeaponEffects implementation.
#include "tier0/platform.h"

extern "C" void ResetProperty_140C79FD0(byte*, u16);
extern "C" bool Predicted_140FFD790(byte*);
extern "C" void UpdateEffects_141010310(byte*, const char*, const char*, bool);

// @decomp va=0x1410105e0 symbol=ResetWeaponEffects_1410105E0 status=cleaned name=ResetWeaponEffects subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ResetWeaponEffects_1410105E0(byte* weapon)
{
    if (!weapon[0x1fb0])
        return;

    const char* first = "";
    const char* second = "";
    *reinterpret_cast<float*>(weapon + 0x296c) = 0.f;
    *reinterpret_cast<float*>(weapon + 0x2970) = 0.f;
    if (weapon[0x2967])
    {
        ResetProperty_140C79FD0(weapon, 0x22c);
        first = *reinterpret_cast<const char**>(weapon + 0x2098);
        weapon[0x2967] = 0;
    }
    if (weapon[0x2968])
    {
        ResetProperty_140C79FD0(weapon, !weapon[0x2969] ? 0x22f : 0x229);
        second = weapon[0x2969] ? *reinterpret_cast<const char**>(weapon + 0x2080)
                                : *reinterpret_cast<const char**>(weapon + 0x20b0);
        weapon[0x2968] = 0;
    }
    if (*first || *second)
        UpdateEffects_141010310(weapon, first, second, !Predicted_140FFD790(weapon));
}
