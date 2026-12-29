// Physics (QHull): prints facet ridge listings and counts.
// @decomp-flags /fp:precise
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

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" unsigned qh_visit_id;
extern "C" int qh_visible_14D411588;
extern "C" int qh_skip_14D410BE0;
struct Ridge
{
    Set* vertices;
    Facet* top;
    Facet* bottom;
    unsigned flags;
};

extern "C" int SkipFacet_1405726D0(Facet*);

}

// @decomp va=0x14056c250 symbol=PrintRidges_14056C250 status=cleaned name=PrintRidges subsys=physics
extern "C" DECOMP_NOINLINE void PrintRidges_14056C250(void* fp, Facet* f, int* out, int all, int count)
{
    if ((!all && SkipFacet_1405726D0(f)) || qh_skip_14D410BE0 ||
        ((f->flags & 0x400) && qh_visible_14D411588) || !f->normal)
        return;
    unsigned flags = f->flags;
    double* normal = f->normal;
    double color[3];
    for (int i = 0; i < 3; ++i)
    {
        color[i] = (normal[i] + 1.0) * 0.5;
        if (color[i] < -1.0)
            color[i] = -1.0;
        if (color[i] > 1.0)
            color[i] = 1.0;
    }
    f->visit = qh_visit_id;
    if (flags & 0x1000)
    {
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* other = static_cast<Facet*>(*it))
            {
                ++it;
                if (other->visit == qh_visit_id)
                    continue;
                qh_fprintf(fp, "3 %d %d %d %8.4g %8.4g %8.4g 1 # f%d f%d\n",
                           3 * count, 3 * count + 1, 3 * count + 2, color[0], color[1], color[2], f->id, other->id);
                ++count;
            }
        }
    }
    else if (f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* ridge = static_cast<Ridge*>(*it))
        {
            ++it;
            Facet* other = ridge->top == f ? ridge->bottom : ridge->top;
            if (other->visit == qh_visit_id)
                continue;
            qh_fprintf(fp, "3 %d %d %d %8.4g %8.4g %8.4g 1 #r%d f%d f%d\n",
                       3 * count, 3 * count + 1, 3 * count + 2, color[0], color[1], color[2], ridge->flags & 0xffffff, f->id, other->id);
            ++count;
        }
    }
    *out = count;
}
