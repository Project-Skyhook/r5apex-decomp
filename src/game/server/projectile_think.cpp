// @decomp-ltcg
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"

#include "game/shared/projectile_tick_ramp.h"

extern "C" GlobalVars_WEP* g_pGlobals_Sv_14D4EC368;

// @decomp va=0x140fc3f40 symbol=Projectile_UpdateTickRamp_Sv_140fc3f40 status=cleaned linkage=internal name=Projectile_UpdateTickRamp subsys=weapons_and_combat
static DECOMP_NOINLINE void Projectile_UpdateTickRamp_Sv_140fc3f40(u8* self)
{
    UpdateTickRamp_Impl_WEP<0x398, 0x24a8>(self, g_pGlobals_Sv_14D4EC368);
}

namespace
{
struct Projectile
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x3dc - 0x234];
    Vector direction;
    byte pad3[0x2401 - 0x3e8];
    bool prepared;
};
extern "C" bool Entity_MovedBeyondThreshold_140FAA6D0(Projectile*);
extern "C" void CleanupProjectile_140E37010(void*);
extern "C" void UpdateAngles_140D00F10(Projectile*);
extern "C" void VectorToAngles_14042C5D0(const Vector&, Vector&);
extern "C" void SetAngles_140D018F0(Projectile*, const Vector&);
extern "C" void EntSetNextThink_140B5CEC0(Projectile*, float, const char*);
}

// @decomp va=0x140fc3ff0 symbol=ThinkProjectile_140FC3FF0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ThinkProjectile_140FC3FF0(Projectile* self)
{
    if (!self->prepared)
        Projectile_UpdateTickRamp_Sv_140fc3f40(reinterpret_cast<byte*>(self));
    if (Entity_MovedBeyondThreshold_140FAA6D0(self))
    {
        CleanupProjectile_140E37010(reinterpret_cast<byte*>(self) + 0x40);
        return;
    }
    if (static_cast<byte>(self->flags >> 12) & 1)
        UpdateAngles_140D00F10(self);
    {
        Vector angles;
        VectorToAngles_14042C5D0(self->direction, angles);
        SetAngles_140D018F0(PointerOps::ThroughCarry(self), angles);
    }
    EntSetNextThink_140B5CEC0(self, g_pGlobals_Sv_14D4EC368->time + 0.016666668f, nullptr);
}
