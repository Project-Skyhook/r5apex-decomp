// Physics (QHull): prints simplicial ridge triangles for a facet.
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
extern "C" Set* qh_setnew_delnthsorted(Set*, int, int, int);
extern "C" void PrintRidge_14056F600(void*, Facet*, Facet*, Set*, double*);
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);
}

// @decomp va=0x14056dee0 symbol=PrintSimplicialRidges_14056DEE0 status=cleaned name=PrintSimplicialRidges subsys=physics
extern "C" DECOMP_NOINLINE void PrintSimplicialRidges_14056DEE0(void* fp, Facet* f, double* color)
{
    f->visit = qh_visit_id;
    if (qh_skip_14D410BE0 || ((f->flags & 0x400) && qh_visible_14D411588) || !f->neighbors)
        return;
    void** neighbor = f->neighbors->entries;
    while (Facet* other = static_cast<Facet*>(*neighbor))
    {
        ++neighbor;
        if (other->visit == qh_visit_id || (qh_good_14D410C70 && !(other->flags & 0x40000)))
            continue;
        int index = int(neighbor - 1 - f->neighbors->entries);
        Set* vertices = qh_setnew_delnthsorted(f->vertices, qh_hull_dim, index, 0);
        if (qh_dots_14D410B24)
            PrintRidge_14056F600(fp, f, other, vertices, color);
        else
        {
            if (qh_DROPdim >= 0)
                qh_fprintf(fp, "OFF 3 1 1 # ridge between f%d f%d\n", f->id, other->id);
            else
            {
                ++qh_printed_ridges;
                qh_fprintf(fp, "# ridge between f%d f%d\n", f->id, other->id);
            }
            if (vertices)
            {
                void** it = vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*it))
                {
                    ++it;
                    for (int i = 0; i < qh_hull_dim; ++i)
                        if (i != qh_DROPdim)
                            qh_fprintf(fp, "%8.4g ", v->point[i]);
                    qh_fprintf(fp, "\n");
                }
            }
            if (qh_DROPdim >= 0)
                qh_fprintf(fp, "3 0 1 2 %8.4g %8.4g %8.4g\n", color[0], color[1], color[2]);
        }
        if (vertices)
        {
            int bytes = vertices->capacity * 8 + 16;
            if (bytes <= qhmem_LASTsize)
            {
                ++qhmem_cntquickfree;
                void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
                *reinterpret_cast<void**>(vertices) = *slot;
                *slot = vertices;
            }
            else
                qh_memfree(vertices, bytes);
        }
    }
}
