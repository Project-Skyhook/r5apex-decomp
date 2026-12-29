// @decomp-flags /fp:precise
// Qhull: merges a cycle of coplanar facets into a horizon facet and updates topology.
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
    Facet* next = nullptr;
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
extern "C" int qh_IStracing, qh_vertexneighbors_14D411164;
extern "C" Vertex* qh_newvertex_14D411520;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" Facet* qh_visible_14D4114E8;
extern "C" Set* qh_deleted_14D4115F8;

extern "C" int qh_trace_14D410CF0, qh_merges_14D411C90, qh_level_14D410CD8, qh_memtrace_14D4116D8;
extern "C" int qh_post_14D4115A8, qh_limit_14D410CA8, qh_last_14D411654, qh_furthest_14D411554;
extern "C" int qh_numvisible_14D4114F0, qh_num_facets, qh_hull_dim, qh_size_14D4114B8;
extern "C" Facet* qh_tracefacet_14D4114F8;
extern "C" Facet* qh_list_14D4114C8;
extern "C" Facet* qh_next_14D4114D8;
extern "C" void VertexNeighbors_140583970();
extern "C" void Report_14057B4B0();
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void PrintFacets_140588570(const char*, Facet*, Facet*, Facet*, Facet*);
extern "C" void qh_makeridges(Facet*);
extern "C" void CycleNeighbors_140576E10(Facet*, Facet*);
extern "C" void CycleRidges_140577270(Facet*, Facet*);
extern "C" void qh_mergecycle_vneighbors(Facet*, Facet*);
extern "C" void Insert_140583AB0(Set**, int, void*);
extern "C" void RemoveVertex_14057DAA0(Vertex*);
extern "C" void AppendVertex_14057B7F0(Vertex*);
extern "C" void RemoveFacet_14057DA10(Facet*);
extern "C" void AppendFacet_14057B770(Facet*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" void qh_memfree(void*, int);
extern "C" void Update_14057B170(Facet*, Facet*);

__forceinline void Prepend(Facet* f)
{
    Facet* before = qh_visible_14D4114E8;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_prependfacet: prepend f%d before f%d\n", f->id, before->id);
    f->previous = before->previous;
    if (f->previous)
        f->previous->next = f;
    before->previous = f;
    f->next = qh_visible_14D4114E8;
    qh_visible_14D4114E8 = f;
    if (qh_list_14D4114C8 == before)
        qh_list_14D4114C8 = f;
    if (qh_next_14D4114D8 == before)
        qh_next_14D4114D8 = f;
    ++qh_num_facets;
}
}

// @decomp va=0x140576830 symbol=qh_mergecycle status=cleaned name=qh_mergecycle subsys=physics
extern "C" DECOMP_NOINLINE void qh_mergecycle(Facet* cycle, Facet* horizon)
{
    int trace = 0, previous = 0;
    if (!qh_vertexneighbors_14D411164)
        VertexNeighbors_140583970();
    ++qh_merges_14D411C90;
    if (qh_limit_14D410CA8 && qh_post_14D4115A8 && qh_merges_14D411C90 > qh_limit_14D410CA8 + qh_last_14D411654)
        Report_14057B4B0();
    if (qh_trace_14D410CF0 == qh_merges_14D411C90)
        qh_memtrace_14D4116D8 = qh_IStracing = qh_level_14D410CD8;
    int current = qh_IStracing;
    int merges = qh_merges_14D411C90;
    if (current >= 2)
    {
        qh_fprintf(qh_ferr, "qh_mergecycle: merge #%d for facets from cycle f%d into coplanar horizon f%d\n",
                   qh_merges_14D411C90, cycle->id, horizon->id);
        current = qh_IStracing;
        merges = qh_merges_14D411C90;
    }
    if (horizon == qh_tracefacet_14D4114F8)
    {
        previous = current;
        qh_IStracing = 4;
        QHullPrint_14058a1c0("qh_mergecycle: ========= trace merge %d of samecycle %d into trace f%d, furthest is p%d\n",
                             merges, cycle->id, horizon->id, qh_furthest_14D411554);
        current = qh_IStracing;
        trace = 1;
    }
    if (current >= 4)
    {
        QHullPrint_14058a1c0("  same cycle:");
        for (Facet* f = cycle->replacement; f; f = f->replacement)
        {
            QHullPrint_14058a1c0(" f%d", f->id);
            if (f == cycle)
                break;
        }
        QHullPrint_14058a1c0("\n");
        if (qh_IStracing >= 4)
            PrintFacets_140588570("MERGING CYCLE", cycle, horizon, nullptr, nullptr);
    }
    void* apex = cycle->vertices->entries[0];
    qh_makeridges(horizon);
    CycleNeighbors_140576E10(cycle, horizon);
    CycleRidges_140577270(cycle, horizon);
    qh_mergecycle_vneighbors(cycle, horizon);
    if (horizon->vertices->entries[0] != apex)
        Insert_140583AB0(&horizon->vertices, 0, apex);
    if (!(horizon->flags & 0x200) && horizon->vertices)
    {
        void** it = horizon->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (!(v->flags & 0x10000000))
            {
                RemoveVertex_14057DAA0(v);
                AppendVertex_14057B7F0(v);
            }
        }
    }
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_mergecycle_facets: make newfacet new and samecycle deleted\n");
    RemoveFacet_14057DA10(horizon);
    AppendFacet_14057B770(horizon);
    horizon->flags &= ~0x1000;
    horizon->flags |= 0x10000200;
    Facet* next = nullptr;
    for (Facet* f = cycle->replacement; f; f = f == cycle ? nullptr : next)
    {
        next = f->replacement;
        RemoveFacet_14057DA10(f);
        Prepend(f);
        ++qh_numvisible_14D4114F0;
        f->flags |= 0x400;
        f->replacement = horizon;
    }
    if (horizon->center && SetSize_1405845C0(horizon->vertices) <= qh_hull_dim + 5)
    {
        qh_memfree(horizon->center, qh_size_14D4114B8);
        horizon->center = nullptr;
    }
    if (qh_IStracing >= 3)
        qh_fprintf(qh_ferr, "qh_mergecycle_facets: merged facets from cycle f%d into f%d\n", cycle->id, horizon->id);
    Update_14057B170(cycle, horizon);
    if (trace)
    {
        QHullPrint_14058a1c0("qh_mergecycle: end of trace facet\n");
        qh_IStracing = previous;
    }
}
