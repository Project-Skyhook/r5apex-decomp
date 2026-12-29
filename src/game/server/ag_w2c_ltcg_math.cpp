// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Wave 2c server_and_world LTCG math helpers.

#include "tier0/platform.h"

namespace AgW2CLtcgMath
{

struct Vector
{
    float x, y, z;
};

static DECOMP_NOINLINE void SinCos_1403184D0(float rad, float* pSin, float* pCos)
{
    *pSin = rad;
    *pCos = 1.0f;
}

extern "C" __declspec(dllexport) void __keep_ltcg_math(float* s, float* c)
{
    SinCos_1403184D0(0.0f, s, c);
}

// @decomp va=0x140c40f90 symbol=YawToDir_140C40F90 status=cleaned name=sub_140c40f90 subsys=server_and_world
extern "C" DECOMP_NOINLINE Vector* YawToDir_140C40F90(Vector* out, float yawDeg)
{
    out->z = 0.0f;
    SinCos_1403184D0(yawDeg * 0.01745329238474369f, &out->y, &out->x);
    return out;
}

} // namespace AgW2CLtcgMath
