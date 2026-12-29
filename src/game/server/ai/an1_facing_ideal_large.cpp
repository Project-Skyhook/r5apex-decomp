// Server AI facing ideal.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>
#include <xmmintrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Motor;
struct NPC
{
    byte pad[0x560];
    Vector angles;
    byte pad2[0x5a34 - 0x56c];
    unsigned conditions[3];
    byte pad3[0x5c48 - 0x5a40];
    Motor* motor;
};
struct Motor
{
    void* methods;
    NPC* owner;
    byte pad[0x9c - 16];
    float idealYaw;
};
extern "C" float Floor_141201848(float);
extern "C" float AngleDiff_14042FF30(float, float);
}

// @decomp va=0x140ea3d30 symbol=FacingIdeal_140EA3D30 status=cleaned name=FacingIdeal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FacingIdeal_140EA3D30(NPC* npc, float tolerance)
{
    tolerance = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(tolerance), _mm_set_ss(0.006f)));
    Motor* motor = npc->motor;
    Vector angles = motor->owner->angles;
    float turns = angles.y / 360.0f;
    float yaw = (turns - Floor_141201848(turns)) * 360.0f;
    float diff = AngleDiff_14042FF30(motor->idealYaw, yaw);
    return tolerance >= float(fabs(double(diff)));
}
