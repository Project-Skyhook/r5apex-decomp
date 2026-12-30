// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
extern "C" u8* g_pNPCClassTable_165E4B850;
extern "C" void AI_UpdateAbsOrigin_140D00790(void* ent);
extern "C" float AngleMod_141201D94(float x, float y);
extern "C" float ApproachAngle_14042FE50(float target, float value, float speed);
extern "C" void AI_SetAngles_140D018F0(void* ent, const float* angles);

static __forceinline f32 AngleNormalize(f32 angle)
{
    angle = AngleMod_141201D94(angle, 360.0f);
    if (angle > 180.0f)
        angle += -360.0f;
    else if (angle < -180.0f)
        angle += 360.0f;
    return angle;
}

struct AIEntFlags
{
    u8 pad00[0x230];
    u32 flags230;   // +0x230
    u8 pad234[0x21c];
    f32 origin[3];  // +0x450
    f32 pitch45C;   // +0x45c
    f32 yaw460;     // +0x460
    f32 roll464;    // +0x464
    u8 pad468[0x1344];
    s32 ids17AC[1]; // +0x17ac
    u8 pad17B0[0x4390];
    s32 classIdx;   // +0x5b40
    u8 pad5B44[0xb24];
    f32 aimPitch;   // +0x6668
    u8 pad666C[0x04];
    f32 aimRoll;    // +0x6670
    u8 pad6674[0x0c];
    f32 aimYaw;     // +0x6680
    u8 pad6684[0xbc];
    u32 hEnt6740;   // +0x6740
    u32 hEnt6744;   // +0x6744
};
}

// @decomp va=0x140ec2480 symbol=CAI_UpdateAimAngles status=cleaned name=sub_140ec2480 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_UpdateAimAngles(AIEntFlags* self, f32 dt)
{
    u8* cls = g_pNPCClassTable_165E4B850 + static_cast<s64>(self->classIdx) * 0x1e10;
    if (static_cast<u8>(self->flags230 >> 11) & 1)
        AI_UpdateAbsOrigin_140D00790(self);

    f32 step = dt * 45.0f;
    f32 out[3];
    f32 p = ApproachAngle_14042FE50(self->aimPitch * *reinterpret_cast<f32*>(cls + 0x1678), self->pitch45C, step);
    out[0] = AngleNormalize(p);
    f32 r = ApproachAngle_14042FE50(self->aimRoll * *reinterpret_cast<f32*>(cls + 0x167c), self->roll464, step);
    out[2] = AngleNormalize(r);
    out[1] = self->aimYaw;
    AI_SetAngles_140D018F0(self, out);
}
