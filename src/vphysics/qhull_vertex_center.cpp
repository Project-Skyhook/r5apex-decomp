// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise /Qvec-
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vertex
{
    byte pad[0x10];
    const double* point;
};

struct VertexSet
{
    int maximum;
    Vertex* entries[1];
};

extern "C" int qh_setsize(VertexSet*);
extern "C" void QHull_PrintFunc(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" void* qh_memalloc(int);
extern "C" int g_NormalSize_14D4114B8;
extern "C" int g_HullDimension_14D410D30;
}

// @decomp va=0x14055c9b0 symbol=qh_getcenter status=cleaned name=qh_getcenter subsys=physics
extern "C" DECOMP_NOINLINE double* qh_getcenter(VertexSet* vertices)
{
    const int count = qh_setsize(vertices);
    if (count < 2)
    {
        QHull_PrintFunc("qhull internal error (qh_getcenter): not defined for %d points\n", count);
        QHullError_140588280(5, nullptr, nullptr);
    }

    double* center = static_cast<double*>(qh_memalloc(g_NormalSize_14D4114B8));
    for (int k = 0; k < g_HullDimension_14D410D30; ++k)
    {
        center[k] = 0.0;
        if (vertices)
        {
            Vertex** item = vertices->entries;
            for (Vertex* vertex = *item; vertex; vertex = *++item)
            {
                _ReadWriteBarrier();
                const double* point = vertex->point;
                center[k] = point[k] + center[k];
            }
        }
        center[k] /= count;
    }
    return center;
}
