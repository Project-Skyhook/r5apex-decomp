// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Source Engine game/shared: client weapon charge-fire state query and setter helpers.
#include "tier0/platform.h"

namespace
{
struct WeaponCli_cf
{
    u8 pad00[0x7fc];
    u8 isPredicted;      // +0x7fc
    u8 pad7fd[0xb47];
    s32 state;           // +0x1344
    u8 pad1348[0x308];
    u32 chargeTimeStamp; // +0x1650
    f32 chargeFrac;      // +0x1654
    u8 pad1658[0x09];
    u8 flag1661;         // +0x1661
    u8 pad1662[0x6d2];
    f32 chargeTime;      // +0x1d34
};

struct GlobalTime_cf
{
    u8 pad00[0x28];
    u32 curTime;
};

extern "C" GlobalTime_cf* g_pGlobals_14171f448;
extern "C" void Weapon_Warn_1408ddb70(const char* fmt, ...);

static volatile u64 g_cf_sink;

static DECOMP_NOINLINE bool Cli_IsCharging_140a25f50(WeaponCli_cf* self)
{
    g_cf_sink = reinterpret_cast<u64>(self);
    return g_cf_sink != 0;
}

static __forceinline bool Cli_IsNotCharging(WeaponCli_cf* self)
{
    return (static_cast<u32>(self->state - 5) > 1u)
        && !Cli_IsCharging_140a25f50(self)
        && (self->flag1661 == 0);
}
} // namespace

extern "C" __declspec(dllexport) bool KeepCliCharging_140a25f50(WeaponCli_cf* self)
{
    return Cli_IsCharging_140a25f50(self);
}

// @decomp va=0x140a50800 symbol=CliCharge_IsActive_140a50800 status=cleaned name=sub_140a50800 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CliCharge_IsActive_140a50800(WeaponCli_cf* self)
{
    if (self->chargeTime == 0.0f)
    {
        Weapon_Warn_1408ddb70("Weapon does not have a charge fire mode");
        return false;
    }
    return !Cli_IsNotCharging(self);
}

// @decomp va=0x140a50bb0 symbol=CliCharge_SetFrac_140a50bb0 status=cleaned name=sub_140a50bb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CliCharge_SetFrac_140a50bb0(WeaponCli_cf* self, f32 frac)
{
    if (self->chargeTime == 0.0f)
    {
        Weapon_Warn_1408ddb70("Weapon does not have a charge fire mode");
        return;
    }
    if (!self->isPredicted)
    {
        Weapon_Warn_1408ddb70("Cannot be called on nonpredicted weapons from client script");
        return;
    }
    self->chargeFrac = frac;
    self->chargeTimeStamp = g_pGlobals_14171f448->curTime;
}
