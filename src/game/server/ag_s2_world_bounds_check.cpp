// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// IsWithinBounds: validates entity absolute origin and velocity lie within safe world coordinate bounds.
#include "tier0/platform.h"

namespace IsWithinWorldBounds
{
struct Vector
{
    float x, y, z;
};

struct BaseEntity
{
    byte pad00[0x58];
    s16 m_iEdict;       // +0x58
    byte pad5A[0x1d6];
    u32 m_iEFlags;      // +0x230
    byte pad234[0x21c];
    Vector m_vecAbsOrigin; // +0x450
};

extern "C" void CalcAbsolutePosition_140D00790(BaseEntity* ent);
extern "C" const Vector* GetAbsVelocity_140B38820(BaseEntity* ent);

static __forceinline const Vector& GetAbsOrigin(BaseEntity* ent)
{
    if (u8(ent->m_iEFlags >> 11) & 1)
        CalcAbsolutePosition_140D00790(ent);
    return ent->m_vecAbsOrigin;
}
} // namespace IsWithinWorldBounds

// @decomp va=0x140cf95f0 symbol=IsWithinBounds_140CF95F0 status=cleaned name=sub_140cf95f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsWithinBounds_140CF95F0(IsWithinWorldBounds::BaseEntity* ent)
{
    using namespace IsWithinWorldBounds;
    if (ent->m_iEdict == -1)
        return true;

    if (GetAbsOrigin(ent).x >= 65536.0f) return false;
    if (GetAbsOrigin(ent).y >= 65536.0f) return false;
    if (GetAbsOrigin(ent).z >= 65536.0f) return false;
    if (GetAbsOrigin(ent).x <= -65536.0f) return false;
    if (GetAbsOrigin(ent).y <= -65536.0f) return false;
    if (GetAbsOrigin(ent).z <= -65536.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->x >= 2000.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->y >= 2000.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->z >= 2000.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->x <= -2000.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->y <= -2000.0f) return false;
    if (GetAbsVelocity_140B38820(ent)->z <= -2000.0f) return false;
    return true;
}
