// Physics (QHull): qh_markvoronoi — marks Voronoi vertices and ridge centers across hull facets.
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
extern "C" int qh_IStracing, qh_ATinfinity, qh_num_points, qh_mark_14D4115B0;
extern "C" unsigned qh_visit_id, qh_vertex_id;
extern "C" void* qh_ferr;
extern "C" Facet* qh_facet_list;
extern "C" void ClearCenters_1405800A0(int);
extern "C" void VertexNeighbors_140583970();
extern "C" Set* PointVertices_140583380();
extern "C" int SkipFacet_1405726D0(Facet*);
}

// @decomp va=0x140569540 symbol=qh_markvoronoi status=cleaned name=qh_markvoronoi subsys=physics
extern "C" DECOMP_NOINLINE Set* qh_markvoronoi(Facet* list, Set* facets, int all, int* __restrict isLower, int* __restrict centers)
{
    ++qh_mark_14D4115B0;
    int lower = 0;
    ClearCenters_1405800A0(1);
    VertexNeighbors_140583970();
    Set* vertices = PointVertices_140583380();
    if (qh_ATinfinity)
        vertices->entries[qh_num_points - 1] = nullptr;
    ++qh_visit_id;
    if (qh_visit_id < qh_vertex_id)
        qh_visit_id = qh_vertex_id;
    if (list)
    {
        for (Facet* f = list; f && f->next; f = f->next)
        {
            if ((all || !SkipFacet_1405726D0(f)) && !(f->flags & 0x10000))
            {
                lower = 1;
                break;
            }
        }
    }
    if (facets)
    {
        void** it = facets->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if ((all || !SkipFacet_1405726D0(f)) && !(f->flags & 0x10000))
            {
                lower = 1;
                break;
            }
        }
    }
    for (Facet* f = qh_facet_list; f && f->next; f = f->next)
    {
        if (f->normal && int((f->flags >> 16) & 1) == lower)
            f->visit = 0;
        else
            f->visit = qh_visit_id;
        f->flags &= ~0x2000;
        f->flags |= 0x4000;
    }
    int count = 1;
    for (Facet* f = list; f && f->next; f = f->next)
        if (all || !SkipFacet_1405726D0(f))
            f->visit = count++;
    if (facets)
    {
        void** it = facets->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (all || !SkipFacet_1405726D0(f))
                f->visit = count++;
        }
    }
    *isLower = lower;
    *centers = count;
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_markvoronoi: islower %d numcenters %d\n", lower, count);
    return vertices;
}
