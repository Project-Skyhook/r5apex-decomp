// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise /Qvec-
#include "qhull_state.h"
#include "tier0/platform.h"

namespace
{
struct Facet
{
    byte pad[0x18];
    double* normal;
};

extern "C" void* qh_memalloc(int);
}

// @decomp va=0x14055cfe0 symbol=qh_projectpoint status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE double* qh_projectpoint(const double* point, Facet* facet, double distance)
{
    const int bytes = qh_normal_size_14D4114B8;
    const int index = qhmem_indextable_14D4116A8[bytes];
    void** freeList = &qhmem_freelists_14D411698[index];
    double* result = static_cast<double*>(*freeList);
    if (result)
    {
        ++qhmem_cntquick_14D4116DC;
        *freeList = *static_cast<void**>(*freeList);
    }
    else
    {
        result = static_cast<double*>(qh_memalloc(bytes));
    }

    double* out = result;
    const double* normal = facet->normal;
    int n = qh_hull_dim_14D410D30;
    while (n--)
        *out++ = *point++ - distance * *normal++;
    return result;
}
