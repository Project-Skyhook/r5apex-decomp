// @decomp-flags /fp:precise
#include "mathlib/quaternion_matrix.h"

// @decomp va=0x14042e410 symbol=QuaternionMatrix_14042E410 status=cleaned name=QuaternionMatrix_14042E410 subsys=rendering
extern "C" DECOMP_NOINLINE void QuaternionMatrix_14042E410(const Vector4D* q, matrix3x4_t* matrix)
{
    QuaternionMatrix(q, matrix);
}
