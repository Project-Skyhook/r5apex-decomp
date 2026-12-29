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
    byte pad[0x20];
    Facet* replacement;
    void* center;
    Facet* previous;
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    int visit, id;
    unsigned flags;
};

struct Vertex
{
    Vertex* next;
    Vertex* previous;
    double* point;
    Set* neighbors;
    unsigned visit, flags;
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void* qh_ferr;
extern "C" int qh_IStracing, qh_furthest_14D411554;
extern "C" Facet* qh_tracefacet_14D4114F8;
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void PrintFacets_140588570(const char*, Facet*, Facet*, Facet*, Vertex*);
extern "C" Vertex* qh_tracevertex_14D411508;
extern "C" void* qh_out_14D4114A0;
extern "C" int qh_force_14D410B2C, qh_done_14D4115B4, qh_formats_14D410BF0[28], qh_check_14D410B0C;
extern "C" unsigned qh_vertexid_14D411540;
extern "C" int SetSize_1405845C0(Set*);
extern "C" void PrintFacet_14056E130(void*, Facet*);
extern "C" void PrintRidges_14056E9B0(void*, Facet*);
extern "C" void PrintNeighbors_14056FFC0(void*, int, Facet*, Facet*);
extern "C" void CheckFacet_14057EDF0(Facet*, int, int*);
extern "C" int PointId_14057D980(void*);
extern "C" __declspec(noreturn) void QHullError_140588280(int, Facet*, Facet*);

__forceinline void CheckVertex(Vertex* v)
{
    int error = 0;
    Facet* bad = nullptr;
    void* point = v->point;
    if (PointId_14057D980(point) == -1)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_checkvertex): unknown point id %p\n", point);
        error = 1;
    }
    if ((v->flags & 0xffffff) >= qh_vertexid_14D411540)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_checkvertex): unknown vertex id %d\n", v->flags & 0xffffff);
        error = 1;
    }
    if (!error && !(v->flags & 0x8000000) && SetSize_1405845C0(v->neighbors) && v->neighbors)
    {
        void** it = v->neighbors->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (f->vertices)
            {
                void** vertex = f->vertices->entries;
                while (void* p = *vertex)
                {
                    ++vertex;
                    if (p == v)
                        goto found;
                }
            }
            QHullPrint_14058a1c0("qhull internal error (qh_checkvertex): neighbor f%d does not contain v%d\n", f->id, v->flags & 0xffffff);
            bad = f;
            error = 1;
        found:;
        }
    }
    if (error)
    {
        PrintFacets_140588570("ERRONEOUS", nullptr, nullptr, nullptr, v);
        QHullError_140588280(5, bad, nullptr);
    }
}
}

// @decomp va=0x14057b170 symbol=Update_14057B170 status=cleaned name=qh_tracemerge subsys=physics
extern "C" DECOMP_NOINLINE void Update_14057B170(Facet* a, Facet* b)
{
    int error = 0;
    if (qh_IStracing >= 4 && qh_ferr)
    {
        if (b)
        {
            QHullPrint_14058a1c0("%s FACET:\n", "MERGED");
            void* fp = qh_ferr;
            PrintFacet_14056E130(fp, b);
            if (b->ridges)
                PrintRidges_14056E9B0(fp, b);
        }
        if (qh_out_14D4114A0 && qh_force_14D410B2C && b && !qh_done_14D4115B4 && !qh_IStracing)
        {
            QHullPrint_14058a1c0("ERRONEOUS and NEIGHBORING FACETS to output\n");
            for (int i = 0; i < 28; ++i)
                PrintNeighbors_14056FFC0(qh_out_14D4114A0, qh_formats_14D410BF0[i], b, nullptr);
        }
    }
    if (b == qh_tracefacet_14D4114F8 || (qh_tracevertex_14D411508 && (qh_tracevertex_14D411508->flags & 0x10000000)))
    {
        QHullPrint_14058a1c0("qh_tracemerge: trace facet and vertex after merge of f%d and f%d, furthest p%d\n",
                             a->id, b->id, qh_furthest_14D411554);
        if (b != qh_tracefacet_14D4114F8)
        {
            Vertex* v = qh_tracevertex_14D411508;
            Facet* n = v && v->neighbors ? static_cast<Facet*>(v->neighbors->entries[0]) : nullptr;
            PrintFacets_140588570("TRACE", *static_cast<Facet* volatile*>(&qh_tracefacet_14D4114F8), n, nullptr, v);
        }
    }
    if (qh_tracevertex_14D411508)
    {
        if (qh_tracevertex_14D411508->flags & 0x8000000)
            QHullPrint_14058a1c0("qh_tracemerge: trace vertex deleted at furthest p%d\n", qh_furthest_14D411554);
        else
            CheckVertex(qh_tracevertex_14D411508);
    }
    if (qh_tracefacet_14D4114F8)
    {
        CheckFacet_14057EDF0(qh_tracefacet_14D4114F8, 1, &error);
        if (error)
            QHullError_140588280(5, qh_tracefacet_14D4114F8, nullptr);
    }
    if (qh_check_14D410B0C || qh_IStracing >= 4)
    {
        CheckFacet_14057EDF0(b, 1, &error);
        if (error)
            QHullError_140588280(5, nullptr, nullptr);
    }
}
