// Physics (QHull): qh_setdelaunay — projects input points onto a paraboloid for Delaunay triangulation.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>
#include <float.h>

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
extern "C" double qh_last_low, qh_last_high, qh_last_newhigh, qh_min_14D4111D0;

static FORCEINLINE void ScaleLast(int dim, int count, double* points, double low, double high, double newHigh)
{
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_scalelast: scale last coordinate from [%2.2g, %2.2g] to [0,%2.2g]\n", low, high, newHigh);
    qh_last_low = low;
    qh_last_high = high;
    qh_last_newhigh = newHigh;
    double width = high - low;
    double min = qh_min_14D4111D0;
    if (newHigh < min && newHigh > -min)
    {
        if (!(fabs(newHigh) < fabs(width)))
            goto invalid;
    }
    else
    {
        double ratio = width / newHigh;
        if (!(ratio > min || ratio < -min))
            goto invalid;
    }
    {
        double scale = newHigh / width;
        double shift = -(low * newHigh / width);
        double* last = points + dim - 1;
        while (count--)
        {
            *last = *last * scale + shift;
            last += dim;
        }
    }

    return;
invalid:
    {
        QHullPrint_14058a1c0("qhull input error: last coordinate's new bounds [0, %2.2g] too wide for\nexisting bounds [%2.2g, %2.2g] with width %2.2g\n",
                             newHigh, low, high, width);
        QHullError_140588280(1, nullptr, nullptr);
    }
}

// @decomp va=0x140560f00 symbol=qh_setdelaunay status=cleaned name=qh_setdelaunay subsys=physics
extern "C" DECOMP_NOINLINE void qh_setdelaunay(int dim, int count, double* points)
{
    if (qh_IStracing)
        qh_fprintf(qh_ferr, "qh_setdelaunay: project %d points to paraboloid for Delaunay triangulation\n", count);
    double* p = points;
    for (int i = 0; i < count; ++i)
    {
        double sum = *p * *p;
        ++p;
        for (int j = dim - 2; j; --j)
        {
            sum += *p * *p;
            ++p;
        }
        *p++ = sum;
    }
    if (qh_last_low < DBL_MAX / 2)
        ScaleLast(dim, count, points, qh_last_low, qh_last_high, qh_last_newhigh);
}
