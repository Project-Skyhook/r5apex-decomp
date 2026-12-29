// Physics (QHull): qh_printextremes_2d — prints extreme vertices of a 2D convex hull.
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
    int visit, id;
    unsigned flags;
};

extern "C" int qh_visible_14D411588;
extern "C" unsigned qh_visit_id;
extern "C" int SkipFacet_1405726D0(Facet*);
extern "C" int SetSize_1405845C0(Set*);

__forceinline void CountFacet(Facet* f, int all, int& count, int& simple, int& ridges, int& neighbors, int& coplanar)
{
    if (((f->flags & 0x400) && qh_visible_14D411588) || (!all && SkipFacet_1405726D0(f)))
    {
        f->visit = 0;
        return;
    }
    f->visit = ++count;
    neighbors += SetSize_1405845C0(f->neighbors);
    if (f->flags & 0x1000)
        ++simple;
    else
        ridges += SetSize_1405845C0(f->ridges);
    if (f->coplanar)
        coplanar += SetSize_1405845C0(f->coplanar);
}
}

namespace
{
struct Vertex
{
    byte pad[16];
    double* point;
    byte pad18[8];
    unsigned visit;
};
extern "C" unsigned qh_vertex_visit_14D4115CC;
extern "C" Set* FacetVertices_140568ED0(Facet*, Set*, int);
extern "C" void FreeSet_1405846E0(Set**);
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int PointId_14057D980(double*);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void PrintError_140588570(const char*, void*, void*, void*, void*);
extern "C" void QHullError_140588280(int, void*, void*);

__forceinline void PrintExtreme(void* fp, Vertex* v)
{
    if (v->visit != qh_vertex_visit_14D4115CC)
    {
        v->visit = qh_vertex_visit_14D4115CC;
        qh_fprintf(fp, "%d\n", PointId_14057D980(v->point));
    }
}
}

// @decomp va=0x14056c760 symbol=qh_printextremes_2d status=cleaned name=qh_printextremes_2d subsys=physics
extern "C" DECOMP_NOINLINE void qh_printextremes_2d(void* fp, Facet* list, Set* facets, int all)
{
    if (!fp)
        return;
    int count = 0, simple = 0, ridges = 0, neighbors = 0, coplanar = 0;
    if (list)
        for (Facet* f = list; f && f->next; f = f->next)
            CountFacet(f, all, count, simple, ridges, neighbors, coplanar);
    if (facets)
    {
        void** it = facets->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            CountFacet(f, all, count, simple, ridges, neighbors, coplanar);
        }
    }
    qh_visit_id += count + 1;
    Set* vertices = FacetVertices_140568ED0(list, facets, all);
    qh_fprintf(fp, "%d\n", SetSize_1405845C0(vertices));
    FreeSet_1405846E0(&vertices);
    if (!count)
        return;
    if (!list)
        list = static_cast<Facet*>(facets->entries[0]);
    ++qh_vertex_visit_14D4115CC;
    ++qh_visit_id;
    Facet* f = list;
    do
    {
        Vertex* a;
        Vertex* b;
        Facet* next;
        if (f->flags & 0x800)
        {
            a = static_cast<Vertex*>(f->vertices->entries[0]);
            b = static_cast<Vertex*>(f->vertices->entries[1]);
            next = static_cast<Facet*>(f->neighbors->entries[0]);
        }
        else
        {
            a = static_cast<Vertex*>(f->vertices->entries[1]);
            b = static_cast<Vertex*>(f->vertices->entries[0]);
            next = static_cast<Facet*>(f->neighbors->entries[1]);
        }
        if (f->visit == qh_visit_id)
        {
            QHullPrint_14058a1c0("qh_printextremes_2d: loop in facet list.  facet %d nextfacet %d\n", f->id, next->id);
            PrintError_140588570("ERRONEOUS", f, next, nullptr, nullptr);
            QHullError_140588280(5, nullptr, nullptr);
        }
        if (f->visit)
        {
            PrintExtreme(fp, a);
            PrintExtreme(fp, b);
        }
        f->visit = qh_visit_id;
        f = next;
    } while (f && f != list);
}
