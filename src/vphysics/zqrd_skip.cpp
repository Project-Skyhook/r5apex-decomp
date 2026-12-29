// Physics (QHull): tests whether a facet should be skipped based on thresholds.
// @decomp-flags /fp:precise
#include <float.h>
#include "tier0/platform.h"

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Facet
{
    byte pad[0x18];
    double* normal;
    byte pad20[0x18];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    unsigned visit, id;
    unsigned flags;
};

extern "C" int qh_hull_dim, qh_PRINTgood, qh_PRINTneighbors;
extern "C" double* qh_lower_threshold;
extern "C" double* qh_upper_threshold;
}

// @decomp va=0x1405726d0 symbol=SkipFacet_1405726D0 status=cleaned name=SkipFacet subsys=physics
extern "C" DECOMP_NOINLINE int SkipFacet_1405726D0(Facet* f)
{
    if (qh_PRINTneighbors)
    {
        if (f->flags & 0x40000)
            return !qh_PRINTgood;
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* other = static_cast<Facet*>(*it))
            {
                ++it;
                if (other->flags & 0x40000)
                    return 0;
            }
        }
        return 1;
    }
    if (qh_PRINTgood)
        return !(f->flags & 0x40000);
    if (!f->normal)
        return 1;
    int good = 1;
    for (int i = 0; i < qh_hull_dim; ++i)
    {
        if (qh_lower_threshold[i] > -DBL_MAX / 2 && qh_lower_threshold[i] > f->normal[i])
            good = 0;
        if (qh_upper_threshold[i] < DBL_MAX / 2 && f->normal[i] > qh_upper_threshold[i])
            good = 0;
    }
    return !good;
}
