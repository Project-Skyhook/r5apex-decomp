// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include "mathlib/vector.h"

// The 3x4 routines rotate directions, so the translation column is unused.

// @decomp va=0x140a6eda0 symbol=CrossProduct_140A6EDA0 status=cleaned name=sub_140a6eda0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float* CrossProduct_140A6EDA0(const float* a, float* __restrict out, const float* b)
{
    const float by = b[1];
    const float bz = b[2];
    out[0] = a[1] * bz - a[2] * by;
    out[1] = a[2] * b[0] - a[0] * bz;
    out[2] = a[0] * by - a[1] * b[0];
    return out;
}

// @decomp va=0x140a6ef20 symbol=MultiplyMatrix3x3_140A6EF20 status=cleaned name=sub_140a6ef20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float* MultiplyMatrix3x3_140A6EF20(const float* m, float* __restrict out, const float* v)
{
    out[0] = v[0] * m[0] + v[1] * m[1] + v[2] * m[2];
    out[1] = v[0] * m[3] + v[1] * m[4] + v[2] * m[5];
    out[2] = v[0] * m[6] + v[1] * m[7] + v[2] * m[8];
    return out;
}

// @decomp va=0x140a6efb0 symbol=TransposeMultiplyMatrix3x3_140A6EFB0 status=cleaned name=sub_140a6efb0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float* TransposeMultiplyMatrix3x3_140A6EFB0(const float* m, float* __restrict out, const float* v)
{
    out[0] = v[0] * m[0] + v[1] * m[3] + v[2] * m[6];
    out[1] = v[0] * m[1] + v[1] * m[4] + v[2] * m[7];
    out[2] = v[0] * m[2] + v[1] * m[5] + v[2] * m[8];
    return out;
}

// @decomp va=0x140a6fbd0 symbol=RotateVector3x4_140A6FBD0 status=cleaned name=sub_140a6fbd0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RotateVector3x4_140A6FBD0(float* __restrict out, const float* m, const float* v)
{
    const float x = v[0], y = v[1], z = v[2];
    out[0] = x * m[0] + y * m[1] + z * m[2];
    out[1] = x * m[4] + y * m[5] + z * m[6];
    out[2] = x * m[8] + y * m[9] + z * m[10];
}

// @decomp va=0x140a6fc60 symbol=TransposeRotateVector3x4_140A6FC60 status=cleaned name=sub_140a6fc60 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TransposeRotateVector3x4_140A6FC60(float* __restrict out, const float* m, const float* v)
{
    const float x = v[0], y = v[1], z = v[2];
    out[0] = x * m[0] + y * m[4] + z * m[8];
    out[1] = x * m[1] + y * m[5] + z * m[9];
    out[2] = x * m[2] + y * m[6] + z * m[10];
}
