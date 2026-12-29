// @decomp-flags /fp:precise
#include "tier0/platform.h"
namespace
{
struct Facet
{
    byte pad[0x38];
    Facet* next;
    byte pad2[0x28];
    unsigned visit;
    int id;
};
struct Vertex
{
    Vertex* next;
    byte pad[0x18];
    unsigned visit;
};
struct LocalTime
{
    int sec, min, hour;
};
extern "C" __int64 Time_1411BBD44(__int64*);
extern "C" LocalTime* LocalTime_1411BDB50(__int64*);
extern "C" int qh_random_14D410C80, qh_saved_14D411658;
extern "C" int qh_total_14D411830, qh_sub_14D411838, qh_merges_14D411C90;
extern "C" unsigned qh_start_14D411544, qh_facets_14D411538, qh_report_14D410CA4, qh_prev_14D411650;
extern "C" int qh_numfacets_14D411528, qh_numvertices_14D41152C, qh_last_14D411554;
extern "C" int qh_outside_14D411530, qh_vertex_14D411540, qh_checks_14D4118A8;
extern "C" int qh_IStracing, qh_tracept_14D410CE0, qh_level_14D410CD8, qhmem_trace;
extern "C" unsigned qh_visit_id, qh_vertexvisit_14D4115CC;
extern "C" Facet* qh_list_14D4114C8;
extern "C" Vertex* qh_vertices_14D411510;
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);
extern "C" int PointId_14057D980(double*);
}

// @decomp va=0x140558dc0 symbol=qh_buildtracing status=matched name=qh_buildtracing subsys=physics
extern "C" DECOMP_NOINLINE void qh_buildtracing(double* point, Facet* f)
{
    __int64 now;
    double dist = 0;
    qh_saved_14D411658 = qh_random_14D410C80;
    qh_random_14D410C80 = 0;
    if (!point)
    {
        Time_1411BBD44(&now);
        LocalTime* t = LocalTime_1411BDB50(&now);
        int merged = qh_merges_14D411C90 - qh_sub_14D411838 + qh_total_14D411830;
        float secs = float(1 - qh_start_14D411544);
        QHullPrint_14058a1c0("\nAt %02d:%02d:%02d & %2.5g CPU secs, qhull has created %d facets and merged %d.\n The current hull contains %d facets and %d vertices.  Last point was p%d\n",
            t->hour, t->min, t->sec, secs, qh_facets_14D411538 - 1, merged, qh_numfacets_14D411528, qh_numvertices_14D41152C, qh_last_14D411554);
        return;
    }
    int id = PointId_14057D980(point);
    if (qh_tracept_14D410CE0 == id)
    {
        qh_IStracing = qh_level_14D410CD8;
        qhmem_trace = qh_level_14D410CD8;
    }
    if (qh_report_14D410CA4 && qh_facets_14D411538 - 1 > qh_report_14D410CA4 + qh_prev_14D411650)
    {
        qh_prev_14D411650 = qh_facets_14D411538 - 1;
        Time_1411BBD44(&now);
        LocalTime* t = LocalTime_1411BDB50(&now);
        int merged = qh_merges_14D411C90 - qh_sub_14D411838 + qh_total_14D411830;
        float secs = float(1 - qh_start_14D411544);
        ++qh_checks_14D4118A8;
        DistPlane_14055B4F0(point, f, &dist);
        QHullPrint_14058a1c0("\nAt %02d:%02d:%02d & %2.5g CPU secs, qhull has created %d facets and merged %d.\n The current hull contains %d facets and %d vertices.  There are %d\n outside points.  Next is point p%d (v%d), %2.2g above f%d.\n",
            t->hour, t->min, t->sec, secs, qh_facets_14D411538 - 1, merged, qh_numfacets_14D411528, qh_numvertices_14D41152C,
            qh_outside_14D411530 + 1, id, qh_vertex_14D411540, dist, f ? f->id : -1);
    }
    else if (qh_IStracing >= 1)
    {
        float secs = float(1 - qh_start_14D411544);
        DistPlane_14055B4F0(point, f, &dist);
        QHullPrint_14058a1c0("qh_addpoint: add p%d (v%d) to hull of %d facets (%2.2g above f%d) and %d outside at %4.4g CPU secs.  Previous was p%d.\n",
            id, qh_vertex_14D411540, qh_numfacets_14D411528, dist, f ? f->id : -1, qh_outside_14D411530 + 1, secs, qh_last_14D411554);
    }
    if (qh_visit_id > 0x7fffffff)
    {
        qh_visit_id = 0;
        for (Facet* facet = qh_list_14D4114C8; facet && facet->next; facet = facet->next)
            facet->visit = qh_visit_id;
    }
    if (qh_vertexvisit_14D4115CC > 0x7fffffff)
    {
        qh_vertexvisit_14D4115CC = 0;
        for (Vertex* v = qh_vertices_14D411510; v && v->next; v = v->next)
            v->visit = qh_vertexvisit_14D4115CC;
    }
    qh_last_14D411554 = id;
    qh_random_14D410C80 = qh_saved_14D411658;
}


