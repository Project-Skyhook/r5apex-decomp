// Physics (QHull): qh_determinate — computes a matrix determinant via Gaussian elimination and flags near-zero results.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>

extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" void GaussianElimination_14055C4F0(double**, int, int, int*, int*);
extern "C" void* qh_buffer_14D411200;

// @decomp va=0x14055e140 symbol=qh_determinate status=cleaned name=qh_determinate subsys=physics
extern "C" DECOMP_NOINLINE double qh_determinate(double** rows, int dim, int* nearZero)
{
    int sign = 0;
    *nearZero = 0;
    double det;
    if (dim < 2)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_determinate): only implemented for dimension >= 2\n");
        QHullError_140588280(5, nullptr, nullptr);
        det = 0;
    }
    else if (dim == 2)
    {
        det = rows[0][0] * rows[1][1] - rows[0][1] * rows[1][0];
        if (fabs(det) < static_cast<const double*>(qh_buffer_14D411200)[1])
            *nearZero = 1;
    }
    else if (dim == 3)
    {
        det = rows[0][0] * (rows[1][1] * rows[2][2] - rows[1][2] * rows[2][1])
            - rows[1][0] * (rows[0][1] * rows[2][2] - rows[0][2] * rows[2][1])
            + rows[2][0] * (rows[0][1] * rows[1][2] - rows[0][2] * rows[1][1]);
        if (fabs(det) < static_cast<const double*>(qh_buffer_14D411200)[2])
            *nearZero = 1;
    }
    else
    {
        GaussianElimination_14055C4F0(rows, dim, dim, &sign, nearZero);
        det = 1;
        for (int k = dim; k--; )
            det *= rows[k][k];
        if (sign) det = -det;
    }
    return det;
}
