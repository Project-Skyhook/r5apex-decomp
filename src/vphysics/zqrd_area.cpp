// @decomp-flags /fp:precise
// Qhull: computes surface area of each facet and total volume of the convex hull.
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
    byte pad[0x10];
    double offset;
    double* normal;
    double area;
    double* center;
    Facet* previous;
    Facet* next;
    Set* vertices;
    Set* ridges;
    byte pad2[0x1c];
    int id;
    unsigned flags;
};
struct Vertex
{
    byte pad[0x10];
    double* point;
};
struct Ridge
{
    Set* vertices;
    Facet* top;
};
struct Totals { double area, volume; };
extern "C" Totals qh_totals_14D4115B8;
extern "C" int qh_IStracing, qh_hull_dim, qh_print_14D410CA4, qh_skip_14D410AF8;
extern "C" int qh_center_14D411550, qh_size_14D4114B8, qh_delaunay_14D410B20;
extern "C" int qh_upper_14D410CF4, qh_stats_14D410C68;
extern "C" double qh_sum_14D411750, qh_max_14D411758, qh_min_14D411760;
extern "C" double* qh_interior_14D4114B0;
extern "C" void* qh_ferr;
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" double* Centrum_14055CA80(Facet*);
extern "C" void qh_memfree(void*, int);
extern "C" double SimplexArea_14055EA90(int, double*, Set*, Vertex*, int, double*, double*);
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);

__forceinline double FacetArea(Facet* f)
{
    double area = 0;
    if (f->flags & 0x1000)
    {
        Vertex* v = static_cast<Vertex*>(f->vertices->entries[0]);
        area = SimplexArea_14055EA90(qh_hull_dim, v->point, f->vertices, v, (f->flags >> 11) & 1, f->normal, &f->offset);
    }
    else
    {
        double* center = qh_center_14D411550 == 2 ? f->center : Centrum_14055CA80(f);
        if (f->ridges)
        {
            void** it = f->ridges->entries;
            while (Ridge* ridge = static_cast<Ridge*>(*it))
            {
                ++it;
                area += SimplexArea_14055EA90(qh_hull_dim, center, ridge->vertices, nullptr, ridge->top == f, f->normal, &f->offset);
            }
        }
        if (qh_center_14D411550 != 2)
            qh_memfree(center, qh_size_14D4114B8);
    }
    if ((f->flags & 0x10000) && qh_delaunay_14D410B20)
        area = -area;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_facetarea: f%d area %2.2g\n", f->id, area);
    return area;
}
}

// @decomp va=0x14055ef00 symbol=qh_getarea status=cleaned name=qh_getarea subsys=physics
extern "C" DECOMP_NOINLINE void qh_getarea(Facet* list)
{
    if (qh_print_14D410CA4)
        QHullPrint_14058a1c0("computing area of each facet and volume of the convex hull\n");
    else if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_getarea: computing volume and area for each facet\n");
    qh_totals_14D4115B8.area = qh_totals_14D4115B8.volume = 0;
    for (Facet* f = list; f && f->next; f = f->next)
    {
        if (!f->normal || ((f->flags & 0x10000) && qh_skip_14D410AF8))
            continue;
        double area = FacetArea(f);
        f->area = area;
        f->flags |= 0x80000;
        if (qh_delaunay_14D410B20)
        {
            if (((f->flags >> 16) & 1) == qh_upper_14D410CF4)
                qh_totals_14D4115B8.area += area;
        }
        else
        {
            qh_totals_14D4115B8.area += area;
            double dist;
            DistPlane_14055B4F0(qh_interior_14D4114B0, f, &dist);
            qh_totals_14D4115B8.volume -= area * dist / qh_hull_dim;
        }
        if (qh_stats_14D410C68)
        {
            qh_sum_14D411750 += area;
            if (area > qh_max_14D411758)
                qh_max_14D411758 = area;
            if (area < qh_min_14D411760)
                qh_min_14D411760 = area;
        }
    }
}
