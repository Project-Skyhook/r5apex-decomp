// @decomp-ltcg
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"

#include "game/shared/projectile_tick_ramp.h"

extern "C" GlobalVars_WEP* g_pGlobals_Cl_14171F448;

// @decomp va=0x1409ff2b0 symbol=Projectile_UpdateTickRamp_Cl_1409ff2b0 status=cleaned name=Projectile_UpdateTickRamp linkage=internal subsys=weapons_and_combat
static DECOMP_NOINLINE void Projectile_UpdateTickRamp_Cl_1409ff2b0(u8* self)
{
    UpdateTickRamp_Impl_WEP<0x4d0, 0x2808>(self, g_pGlobals_Cl_14171F448);
}

namespace
{
struct ClientProjectile;
struct Methods { void* reserved[8]; const Vector& (*Origin)(ClientProjectile*); };
struct ClientProjectile
{
    Methods* methods;
    byte prefix[0x138];
    Vector direction;
    byte pad[0x11bc];
    float maxDistance;
    byte pad2[0x1188];
    Vector anchor;
    byte pad3[0x65];
    bool prepared;
};
extern "C" void RemoveProjectile_1406207F0(ClientProjectile*);
extern "C" void UpdatePosition_140620060(ClientProjectile*);
extern "C" void VectorToAngles_14042C5D0(const Vector&, Vector&);
extern "C" void SetAngles_14061ECA0(ClientProjectile*, const Vector&);
extern "C" void SetNextThink_1407D7290(ClientProjectile*, float, const char*);
}

// @decomp va=0x1409ff360 symbol=ClientProjectileThink_1409FF360 status=cleaned name=ClientProjectileThink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientProjectileThink_1409FF360(ClientProjectile* self)
{
    if (!self->prepared)
        Projectile_UpdateTickRamp_Cl_1409ff2b0(reinterpret_cast<byte*>(self));
    if (self->maxDistance > 0.0f)
    {
        const auto& origin = self->methods->Origin(self);
        const float x = origin.x - self->anchor.x;
        const float y = origin.y - self->anchor.y;
        const float z = origin.z - self->anchor.z;
        const float radius = self->maxDistance;
        if (y * y + x * x + z * z > radius * radius)
        {
            RemoveProjectile_1406207F0(self);
            return;
        }
    }
    UpdatePosition_140620060(self);
    {
        Vector angles;
        VectorToAngles_14042C5D0(self->direction, angles);
        SetAngles_14061ECA0(PointerOps::ThroughCarry(self), angles);
    }
    SetNextThink_1407D7290(self, g_pGlobals_Cl_14171F448->time + 0.016666668f, nullptr);
}
