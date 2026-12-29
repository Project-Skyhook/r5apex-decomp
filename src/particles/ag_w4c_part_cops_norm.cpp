// Source Engine particle operator initialization helpers.

#include "tier0/platform.h"
#include <intrin.h>

struct Vec3
{
    float x;
    float y;
    float z;
};

extern "C" {
extern float g_MinAxisLen_163fea524;
}

static FORCEINLINE void NormalizeAxis_Exact(Vec3* v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;
    float l = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(s)));
    float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(l), _mm_set_ss(g_MinAxisLen_163fea524)));
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

// @decomp va=0x140addda0 symbol=C_OP_MovementRotateParticleAroundAxis_vfunc_1 status=cleaned name=C_OP_MovementRotateParticleAroundAxis::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_MovementRotateParticleAroundAxis_vfunc_1(u8* self)
{
    NormalizeAxis_Exact(reinterpret_cast<Vec3*>(self + 0x70));
}

// @decomp va=0x140add990 symbol=C_OP_SetControlPointRotation_vfunc_1 status=cleaned name=C_OP_SetControlPointRotation::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_SetControlPointRotation_vfunc_1(u8* self)
{
    NormalizeAxis_Exact(reinterpret_cast<Vec3*>(self + 0x70));
    s32 cp = *reinterpret_cast<s32*>(self + 0x80);
    *reinterpret_cast<s32*>(self + 0x80) = (cp < 0) ? 0 : cp;
}
