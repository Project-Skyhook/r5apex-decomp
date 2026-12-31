#include "mathlib/matrix_multiply.h"

// @decomp va=0x1404329b0 symbol=MatrixMultiply_4x4 status=cleaned name=MatrixMultiply subsys=rendering
extern "C" DECOMP_NOINLINE void MatrixMultiply_4x4(const Mat4x4* src1, const Mat4x4* src2, Mat4x4* dst)
{
    MatrixMultiplyImpl(src1, src2, dst);
}
