// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise /Qvec-
#include "tier0/platform.h"

namespace
{
struct Facet
{
    byte pad[0x18];
    double* normal;
};

extern "C" int g_NormalSize_14D4114B8;
extern "C" int g_HullDimension_14D410D30;
extern "C" int* g_QHullSizeIndex_14D4116A8;
extern "C" void** g_QHullFreeLists_14D411698;
extern "C" int g_QHullQuickAllocations_14D4116DC;
extern "C" void* qh_memalloc(int);
}

// @decomp va=0x14055cfe0 symbol=qh_projectpoint status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE double* qh_projectpoint(const double* point, Facet* facet, double distance)
{
    const int bytes = g_NormalSize_14D4114B8;
    const int index = g_QHullSizeIndex_14D4116A8[bytes];
    void** freeList = &g_QHullFreeLists_14D411698[index];
    double* result = static_cast<double*>(*freeList);
    if (result)
    {
        ++g_QHullQuickAllocations_14D4116DC;
        *freeList = *static_cast<void**>(*freeList);
    }
    else
    {
        result = static_cast<double*>(qh_memalloc(bytes));
    }

    double* out = result;
    const double* normal = facet->normal;
    int n = g_HullDimension_14D410D30;
    while (n--)
        *out++ = *point++ - distance * *normal++;
    return result;
}
