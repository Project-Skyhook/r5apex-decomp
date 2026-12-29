// Physics (QHull): qh_projectpoints — projects input points onto a lower-dimensional coordinate subspace.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;

// @decomp va=0x1405607f0 symbol=qh_projectpoints status=cleaned name=qh_projectpoints subsys=physics
extern "C" DECOMP_NOINLINE void qh_projectpoints(signed char* project, int n, double* points, int count, int dim, double* output, int newDim)
{
    int expected = dim;
    int from = 0, to = 0;
    for (int i = 0; i < n; ++i)
        expected += project[i];
    if (expected != newDim)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_projectpoints): newdim %d should be %d after projection\n", newDim, expected);
        QHullError_140588280(5, nullptr, nullptr);
    }

    for (int i = 0; i < n; ++i)
    {
        int index = from;
        if (project[i] == -1)
            ++from;
        else
        {
            double* dst = output + to++;
            if (project[i] == 1)
            {
                if (from >= dim)
                    continue;
            }
            else
                ++from;
            int j = count;
            if (!j)
                goto done;

            double* src = points + index;
            while (j--)
            {
                *dst = *src;
                dst += newDim;
                src += dim;
            }
        }
done:
        if (from >= dim)
            break;
    }
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_projectpoints: projected %d points from dim %d to dim %d\n", count, dim, newDim);
}
