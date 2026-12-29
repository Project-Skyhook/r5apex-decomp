// Physics (QHull): prints ridges belonging to a hull facet.
#include <emmintrin.h>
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
    byte pad[0x38];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    unsigned visit, id;
    unsigned flags;
};

struct Vertex
{
    byte pad[0x10];
    double* point;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" unsigned qh_visit_id;
extern "C" int qh_hull_dim, qh_DROPdim, qh_printed_ridges, qh_visible_14D411588;
extern "C" int qh_skip_14D410BE0, qh_good_14D410C70, qh_dots_14D410B24;
struct Ridge
{
    Set* vertices;
    Facet* top;
    Facet* bottom;
    unsigned flags;
};

extern "C" int qh_normal_size, qh_projected_14D4118A8;
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);
extern "C" double* ProjectPoint_14055CFE0(double*, Facet*, double);
extern "C" void PrintRidge_14056F600(void*, Facet*, Facet*, Set*, double*);
extern "C" void qh_memfree(void*, int);
}

// @decomp va=0x14056dc90 symbol=PrintFacetRidges_14056DC90 status=cleaned name=PrintFacetRidges subsys=physics
extern "C" DECOMP_NOINLINE void PrintFacetRidges_14056DC90(void* fp, Facet* f, double* color)
{
    f->visit = qh_visit_id;
    if (qh_skip_14D410BE0 || ((f->flags & 0x400) && qh_visible_14D411588) || !f->ridges)
        return;
    void** itRidge = f->ridges->entries;
    while (Ridge* ridge = static_cast<Ridge*>(*itRidge))
    {
        ++itRidge;
        Facet* other = ridge->top == f ? ridge->bottom : ridge->top;
        if (other->visit == qh_visit_id || (qh_good_14D410C70 && !(other->flags & 0x40000)))
            continue;
        if (qh_dots_14D410B24)
            PrintRidge_14056F600(fp, f, other, ridge->vertices, color);
        else
        {
            if (qh_DROPdim >= 0)
                qh_fprintf(fp, "OFF 3 1 1 # f%d\n", f->id);
            else
            {
                ++qh_printed_ridges;
                qh_fprintf(fp, "# r%d between f%d f%d\n", ridge->flags & 0xffffff, f->id, other->id);
            }
            if (ridge->vertices)
            {
                void** it = ridge->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*it))
                {
                    ++it;
                    ++qh_projected_14D4118A8;
                    double distance;
                    DistPlane_14055B4F0(v->point, f, &distance);
                    double* point = ProjectPoint_14055CFE0(v->point, f, distance);
                    for (int i = 0; i < qh_hull_dim; ++i)
                        if (i != qh_DROPdim)
                            qh_fprintf(fp, "%8.4g ", point[i]);
                    qh_fprintf(fp, "\n");
                    qh_memfree(point, qh_normal_size);
                }
            }
            if (qh_DROPdim >= 0)
                qh_fprintf(fp, "3 0 1 2 %8.4g %8.4g %8.4g\n", color[0], color[1], color[2]);
        }
    }
}
