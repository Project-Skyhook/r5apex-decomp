// 4x4 row-major matrix multiply supporting in-place aliasing of dst with either input.
#include "tier0/platform.h"

struct Mat4x4
{
    float m[16];
};

static DECOMP_FORCEINLINE void MatrixCopy(const Mat4x4& src, Mat4x4& dst)
{
    if (&src != &dst)
        dst = src;
}

// @decomp va=0x1404329b0 symbol=MatrixMultiply_4x4 status=cleaned name=MatrixMultiply subsys=rendering
extern "C" DECOMP_NOINLINE void MatrixMultiply_4x4(const Mat4x4* src1, const Mat4x4* src2, Mat4x4* dst)
{
    Mat4x4 tmp1, tmp2;
    const float* a = src1->m;
    const float* b = src2->m;
    if (src1 == dst) a = tmp1.m;
    if (src2 == dst) b = tmp2.m;
    if (src1 == dst) MatrixCopy(*src1, tmp1);
    if (src2 == dst) MatrixCopy(*src2, tmp2);

    dst->m[0] = a[0] * b[0] + a[1] * b[4] + a[2] * b[8] + a[3] * b[12];
    dst->m[1] = a[0] * b[1] + a[1] * b[5] + a[2] * b[9] + a[3] * b[13];
    dst->m[2] = a[0] * b[2] + a[1] * b[6] + a[2] * b[10] + a[3] * b[14];
    dst->m[3] = a[0] * b[3] + a[1] * b[7] + a[2] * b[11] + a[3] * b[15];
    dst->m[4] = a[4] * b[0] + a[5] * b[4] + a[6] * b[8] + a[7] * b[12];
    dst->m[5] = a[4] * b[1] + a[5] * b[5] + a[6] * b[9] + a[7] * b[13];
    dst->m[6] = a[4] * b[2] + a[5] * b[6] + a[6] * b[10] + a[7] * b[14];
    dst->m[7] = a[4] * b[3] + a[5] * b[7] + a[6] * b[11] + a[7] * b[15];
    dst->m[8] = a[8] * b[0] + a[9] * b[4] + a[10] * b[8] + a[11] * b[12];
    dst->m[9] = a[8] * b[1] + a[9] * b[5] + a[10] * b[9] + a[11] * b[13];
    dst->m[10] = a[8] * b[2] + a[9] * b[6] + a[10] * b[10] + a[11] * b[14];
    dst->m[11] = a[8] * b[3] + a[9] * b[7] + a[10] * b[11] + a[11] * b[15];
    dst->m[12] = a[12] * b[0] + a[13] * b[4] + a[14] * b[8] + a[15] * b[12];
    dst->m[13] = a[12] * b[1] + a[13] * b[5] + a[14] * b[9] + a[15] * b[13];
    dst->m[14] = a[12] * b[2] + a[13] * b[6] + a[14] * b[10] + a[15] * b[14];
    dst->m[15] = a[12] * b[3] + a[13] * b[7] + a[14] * b[11] + a[15] * b[15];
}
