// Physics (QHull): qh_test_vneighbors — validates vertex neighbor lists across the convex hull.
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
    byte pad[0x18];
    Set* neighbors;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void* qh_ferr;
extern "C" int qh_IStracing, qh_VERTEXneighbors, qh_nonconvex_14D411C78;
extern "C" unsigned qh_visit_id;
extern "C" Facet* qh_facets_14D4114E0;
extern "C" void VertexNeighbors_140583970();
extern "C" int TestMerge_14057AAF0(Facet*, Facet*);
}

// @decomp va=0x14057afc0 symbol=qh_test_vneighbors status=cleaned name=qh_test_vneighbors subsys=physics
extern "C" DECOMP_NOINLINE int qh_test_vneighbors()
{
    int count = 0;
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_test_vneighbors: testing vertex neighbors for convexity\n");
    if (!qh_VERTEXneighbors)
        VertexNeighbors_140583970();

    for (Facet* f = qh_facets_14D4114E0; f && f->next; f = f->next)
        f->flags &= ~0x2000;
    for (Facet* f = qh_facets_14D4114E0; f && f->next; f = f->next)
    {
        f->flags |= 0x2000;
        f->visit = qh_visit_id++;
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (*it)
            {
                ++it;
                f->visit = qh_visit_id;
            }
        }
        if (f->vertices)
        {
            void** it = f->vertices->entries;
            while (Vertex* v = static_cast<Vertex*>(*it))
            {
                ++it;
                if (v->neighbors)
                {
                    void** neighbor = v->neighbors->entries;
                    while (Facet* other = static_cast<Facet*>(*neighbor))
                    {
                        ++neighbor;
                        if (!(other->flags & 0x2000) && other->visit != qh_visit_id && TestMerge_14057AAF0(f, other))
                            ++count;
                    }
                }
            }
        }
    }
    qh_nonconvex_14D411C78 += count;
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_test_vneighbors: found %d non-convex, vertex neighbors\n", count);
    return count > 0;
}
