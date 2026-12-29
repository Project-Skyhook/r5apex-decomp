// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include <emmintrin.h>
#include <string.h>
#include <setjmp.h>

// --- Merged from zqrd_area.cpp ---
namespace src_m0 {
// Qhull: computes surface area of each facet and total volume of the convex hull.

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
} // namespace src_m0

// --- Merged from zqrd_bestnew.cpp ---
namespace src_m1 {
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
    Set* neighbors;
    byte pad2[0x14];
    int id;
    unsigned flags;
};
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);
extern "C" int qh_IStracing, qh_merge_14D410B80, qh_best_14D410B00, qh_trace_14D410CD8, qh_tracept_14D410CE0;
extern "C" int qh_last_14D411554, qh_merges_14D411C90;
extern "C" void* qh_ferr;
extern "C" double qh_outside_14D410AF0, qh_max_14D411570;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" int PointId_14057D980(double*);
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
}

// @decomp va=0x14055c140 symbol=qh_findbestnew status=cleaned name=qh_findbestnew subsys=physics
extern "C" DECOMP_NOINLINE Facet* qh_findbestnew(double* point, Facet* start, double* __restrict dist, int* outside, int* checks)
{
    Facet *best = nullptr, *upper = nullptr;
    double bestDist = -DBL_MAX, upperDist = -DBL_MAX;
    int trace = qh_IStracing;
    if (!start)
    {
        if (qh_merge_14D410B80)
            qh_fprintf(qh_ferr, "qhull precision error (qh_findbestnew): merging has formed and deleted an independent cycle of facets.  Can not continue.\n");
        else
            qh_fprintf(qh_ferr, "qhull internal error (qh_findbestnew): no new facets for point p%d\n", qh_last_14D411554);
        QHullError_140588280(5, nullptr, nullptr);
    }
    double stop;
    if (qh_best_14D410B00 || !outside)
        stop = DBL_MAX;
    else if (qh_merge_14D410B80)
        stop = 2*qh_max_14D411570 > 4*qh_outside_14D410AF0 ? 2*qh_max_14D411570 : 4*qh_outside_14D410AF0;
    else
        stop = qh_outside_14D410AF0;
    int level = qh_trace_14D410CD8;
    int pt;
    if (level && (pt = qh_tracept_14D410CE0) >= 0 && pt == PointId_14057D980(point))
    {
        qh_IStracing = level;
        qh_fprintf(qh_ferr, "qh_findbestnew: point p%d facet f%d. Stop if dist > %2.2g\n", pt, start->id, stop);
        qh_fprintf(qh_ferr, "  Last point added to hull was p%d.", qh_last_14D411554);
        qh_fprintf(qh_ferr, "  Last merge was #%d.\n", qh_merges_14D411C90);
    }
    if (outside)
        *outside = 1;
    *checks = 0;
    int pass = 0;
    Facet* f = start;
    for (; pass < 2; ++pass)
    {
        for (; f && f->next; f = f->next)
        {
            if (f == start && pass)
                break;
            DistPlane_14055B4F0(point, f, dist);
            ++*checks;
            if (f->flags & 0x10000)
            {
                if (*dist > upperDist)
                {
                    upperDist = *dist;
                    upper = f;
                    if (upperDist >= stop)
                    {
                        best = upper;
                        goto done;
                    }
                }
            }
            else if (*dist > bestDist)
            {
                best = f;
                bestDist = *dist;
                if (bestDist >= stop)
                    goto done;
            }
        }
        f = qh_newfacet_14D4114E0;
    }
    f = best ? best : upper;
    if (f->neighbors)
    {
        void** it = f->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (n->flags & 0x200)
                continue;
            DistPlane_14055B4F0(point, n, dist);
            ++*checks;
            if (n->flags & 0x10000)
            {
                if (*dist > upperDist)
                {
                    upperDist = *dist;
                    upper = n;
                }
            }
            else if (*dist > bestDist)
            {
                bestDist = *dist;
                best = n;
            }
        }
    }
    if (!best || (outside && upperDist >= qh_outside_14D410AF0 && upperDist > bestDist))
    {
        best = upper;
        bestDist = upperDist;
    }
    *dist = bestDist;
    if (outside && bestDist < qh_outside_14D410AF0)
        *outside = 0;
done:
    qh_IStracing = trace;
    return best;
}
} // namespace src_m1

// --- Merged from zqrd_checkzero.cpp ---
namespace src_m2 {
// Qhull: verifies whether facets are clearly convex or require pre-merging.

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
    Set* neighbors;
    byte pad2[0x14];
    int id;
    unsigned flags;
};
struct Vertex
{
    byte pad[0x10];
    double* point;
    Set* neighbors;
    unsigned visit, flags;
};
extern "C" int qh_IStracing, qh_exact_14D410B78, qh_zero_14D4115D0, qh_checks_14D4118C8;
extern "C" unsigned qh_vertex_visit_14D4115CC;
extern "C" Facet* qh_list_14D4114C8;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" double qh_round_14D4111A8;
extern "C" void* qh_ferr;
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);
}

// @decomp va=0x1405733a0 symbol=qh_checkzero status=cleaned name=qh_checkzero subsys=physics
extern "C" DECOMP_NOINLINE int qh_checkzero(int all)
{
    Facet* list;
    if (all)
        list = qh_list_14D4114C8;
    else
    {
        list = qh_newfacet_14D4114E0;
        if (list) for (Facet* f = list; f && f->next; f = f->next)
        {
            Facet* first = static_cast<Facet*>(f->neighbors->entries[0]);
            if (!(first->flags & 0x1000) || (f->flags & 0x108000) || !f->normal)
            {
                qh_zero_14D4115D0 = 0;
                if (qh_IStracing >= 2)
                    qh_fprintf(qh_ferr, "qh_checkzero: facet f%d needs pre-merging\n", f->id);
                return 0;
            }
        }
        if (qh_exact_14D410B78 && qh_zero_14D4115D0)
        {
            if (qh_IStracing >= 2)
                qh_fprintf(qh_ferr, "qh_checkzero: skip convexity check until first pre-merge\n");
            return 1;
        }
    }
    Facet* f;
    Facet* n;
    Vertex* v;
    double distance;
    for (f = list; f && f->next; f = f->next)
    {
        ++qh_vertex_visit_14D4115CC;
        int i = 0;
        Facet* horizon = nullptr;
        n = nullptr;
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while ((n = static_cast<Facet*>(*it)) != nullptr)
            {
                ++it;
                if (!i && !all)
                {
                    horizon = n;
                    ++i;
                    continue;
                }
                v = static_cast<Vertex*>(f->vertices->entries[i++]);
                v->visit = qh_vertex_visit_14D4115CC;
                ++qh_checks_14D4118C8;
                DistPlane_14055B4F0(v->point, n, &distance);
                if (distance >= -qh_round_14D4111A8)
                {
                    qh_zero_14D4115D0 = 0;
                    if (!qh_exact_14D410B78 || all || distance > qh_round_14D4111A8)
                        goto fail;
                }
            }
        }
        if (!all && horizon->vertices)
        {
            void** it = horizon->vertices->entries;
            while ((v = static_cast<Vertex*>(*it)) != nullptr)
            {
                ++it;
                if (v->visit != qh_vertex_visit_14D4115CC)
                {
                    ++qh_checks_14D4118C8;
                    DistPlane_14055B4F0(v->point, f, &distance);
                    if (distance >= -qh_round_14D4111A8)
                    {
                        qh_zero_14D4115D0 = 0;
                        if (!qh_exact_14D410B78 || distance > qh_round_14D4111A8)
                            goto fail;
                    }
                    break;
                }
            }
        }
    }
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_checkzero: testall %d, facets are %s\n", all,
                   qh_exact_14D410B78 && !all ? "not concave, flipped, or duplicate ridged" : "clearly convex");
    return 1;
fail:
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_checkzero: facet f%d and f%d are not clearly convex.  v%d dist %.2g\n",
                   f->id, n->id, v->flags & 0xffffff, distance);
    return 0;
}
} // namespace src_m2

// --- Merged from zqrd_delaunay.cpp ---
namespace src_m3 {
// Physics (QHull): qh_setdelaunay — projects input points onto a paraboloid for Delaunay triangulation.

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
extern "C" double qh_last_low, qh_last_high, qh_last_newhigh, qh_min_14D4111D0;

static FORCEINLINE void ScaleLast(int dim, int count, double* points, double low, double high, double newHigh)
{
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_scalelast: scale last coordinate from [%2.2g, %2.2g] to [0,%2.2g]\n", low, high, newHigh);
    qh_last_low = low;
    qh_last_high = high;
    qh_last_newhigh = newHigh;
    double width = high - low;
    double min = qh_min_14D4111D0;
    if (newHigh < min && newHigh > -min)
    {
        if (!(fabs(newHigh) < fabs(width)))
            goto invalid;
    }
    else
    {
        double ratio = width / newHigh;
        if (!(ratio > min || ratio < -min))
            goto invalid;
    }
    {
        double scale = newHigh / width;
        double shift = -(low * newHigh / width);
        double* last = points + dim - 1;
        while (count--)
        {
            *last = *last * scale + shift;
            last += dim;
        }
    }

    return;
invalid:
    {
        QHullPrint_14058a1c0("qhull input error: last coordinate's new bounds [0, %2.2g] too wide for\nexisting bounds [%2.2g, %2.2g] with width %2.2g\n",
                             newHigh, low, high, width);
        QHullError_140588280(1, nullptr, nullptr);
    }
}

// @decomp va=0x140560f00 symbol=qh_setdelaunay status=cleaned name=qh_setdelaunay subsys=physics
extern "C" DECOMP_NOINLINE void qh_setdelaunay(int dim, int count, double* points)
{
    if (qh_IStracing)
        qh_fprintf(qh_ferr, "qh_setdelaunay: project %d points to paraboloid for Delaunay triangulation\n", count);
    double* p = points;
    for (int i = 0; i < count; ++i)
    {
        double sum = *p * *p;
        ++p;
        for (int j = dim - 2; j; --j)
        {
            sum += *p * *p;
            ++p;
        }
        *p++ = sum;
    }
    if (qh_last_low < DBL_MAX / 2)
        ScaleLast(dim, count, points, qh_last_low, qh_last_high, qh_last_newhigh);
}
} // namespace src_m3

// --- Merged from zqrd_dmerge.cpp ---
namespace src_m4 {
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
    byte pad2[0x10];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    int visit, id;
    unsigned flags;
};

extern "C" void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* vertex)
{
    if (!vertex)
        return;
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = vertex;
    ++*size;
    slot[1] = nullptr;
}


__forceinline void Remove(Set* set, Facet* facet)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != facet && *it)
        ++it;
    if (!*it)
        return;
    int* size = reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!(*size)--)
        *size = set->capacity;
    void** last = set->entries + *size - 1;
    *it = *last;
    *last = nullptr;
}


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

struct Merge
{
    double angle;
    Facet* first;
    Facet* second;
    int type;
};
extern "C" Set* qh_degen_14D4115E0;
extern "C" int qh_hull_dim, qh_trace_14D410CF0, qh_merges_14D411C90, qh_level_14D410CD8, qh_memtrace_14D4116D8;
extern "C" int qh_contained_14D411AD0, qh_isolated_14D411868, qh_removed_14D411860, qh_numvisible_14D4114F0;
extern "C" int qh_stats_14D410C68, qh_count_14D411848;
extern "C" double qh_sum_14D411858, qh_max_14D411850;
extern "C" void qh_memfree(void*, int);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" void PrintFacets_140588570(const char*, Facet*, Facet*, Facet*, Facet*);
extern "C" void TestDegen_140573720(Facet*);
extern "C" void MergeFacet_140577B50(Facet*, Facet*, double*, double*, int);
extern "C" int SetSize_1405845C0(Set*);
extern "C" void RemoveFacet_14057DA10(Facet*);
extern "C" void Prepend_1405833F0(Facet*, Facet**);
extern "C" Facet* BestNeighbor_140574760(Facet*, double*, double*, double*);

__forceinline Merge* Pop(Set* s)
{
    if (!s || !s->entries[0])
        return nullptr;
    int capacity = s->capacity;
    int* size = reinterpret_cast<int*>(&s->entries[capacity]);
    void* result;
    if (*size)
    {
        result = s->entries[*size - 2];
        s->entries[*size - 2] = nullptr;
        --*size;
    }
    else
    {
        result = s->entries[capacity - 1];
        s->entries[capacity - 1] = nullptr;
        *size = capacity;
    }
    return static_cast<Merge*>(result);
}
}

// @decomp va=0x140576190 symbol=MergeDegenerate_140576190 status=cleaned name=qh_merge_degenredundant subsys=physics
extern "C" DECOMP_NOINLINE int MergeDegenerate_140576190()
{
    int count = 0;
    while (Merge* m = Pop(qh_degen_14D4115E0))
    {
        Facet* f = m->first;
        Facet* other = m->second;
        int type = m->type;
        qh_memfree(m, sizeof(Merge));
        if (f->flags & 0x400)
            continue;
        f->flags &= ~0x60000000;
        if (qh_trace_14D410CF0 - 1 == qh_merges_14D411C90)
            qh_memtrace_14D4116D8 = qh_IStracing = qh_level_14D410CD8;
        if (type == 7)
        {
            ++qh_contained_14D411AD0;
            while (other->flags & 0x400)
            {
                if (!other->replacement)
                {
                    QHullPrint_14058a1c0("qhull internal error (qh_merge_degenredunant): f%d redundant but f%d has no replacement\n", f->id, other->id);
                    PrintFacets_140588570("ERRONEOUS", f, other, nullptr, nullptr);
                    QHullError_140588280(5, nullptr, nullptr);
                }
                other = other->replacement;
            }
            if (f == other)
            {
                TestDegen_140573720(f);
                continue;
            }
            if (qh_IStracing >= 2)
                qh_fprintf(qh_ferr, "qh_merge_degenredundant: facet f%d is contained in f%d, will merge\n", f->id, other->id);
            MergeFacet_140577B50(f, other, nullptr, nullptr, 0);
            ++count;
            continue;
        }
        int n = SetSize_1405845C0(f->neighbors);
        if (!n)
        {
            ++qh_isolated_14D411868;
            if (qh_IStracing >= 2)
                qh_fprintf(qh_ferr, "qh_merge_degenredundant: facet f%d has no neighbors.  Deleted\n", f->id);
            RemoveFacet_14057DA10(f);
            Prepend_1405833F0(f, &qh_visible_14D4114E8);
            ++qh_numvisible_14D4114F0;
            f->flags |= 0x400;
            f->replacement = nullptr;
            if (f->vertices)
            {
                void** it = f->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*it))
                {
                    ++it;
                    Remove(v->neighbors, f);
                    if (!v->neighbors->entries[0])
                    {
                        ++qh_removed_14D411860;
                        if (qh_IStracing >= 2)
                            qh_fprintf(qh_ferr, "qh_merge_degenredundant: deleted v%d because f%d has no neighbors\n", v->flags & 0xffffff, f->id);
                        v->flags |= 0x8000000;
                        Append(qh_deleted_14D4115F8, v);
                    }
                }
            }
            ++count;
        }
        else if (n < qh_hull_dim)
        {
            double out, low, high;
            other = BestNeighbor_140574760(f, &out, &low, &high);
            double dist = out;
            if (qh_IStracing >= 2)
                qh_fprintf(qh_ferr, "qh_merge_degenredundant: facet f%d has %d neighbors, merge into f%d dist %2.2g\n",
                           f->id, n, other->id, dist);
            MergeFacet_140577B50(f, other, &low, &high, 0);
            ++count;
            if (qh_stats_14D410C68)
            {
                ++qh_count_14D411848;
                qh_sum_14D411858 += dist;
                if (dist > qh_max_14D411850)
                    qh_max_14D411850 = dist;
            }
        }
    }
    return count;
}
} // namespace src_m4

// --- Merged from zqrd_errexit.cpp ---
namespace src_m5 {
// Physics (QHull): qh_errexit — reports hull error diagnostics and aborts QHull execution.

extern "C"
{
    extern void* qh_ferr;
    extern int qh_error_14D411630, qh_finished_14D4115B4, qh_time_14D411544;
    extern int qh_last_14D411554, qh_merges_14D411C90, qh_postmerging, qh_force_14D410B2C;
    extern int qh_hull_dim, qh_count_14D411C70, qh_flag_14D410C68, qh_flag_14D410BEC, qh_stat_14D412754;
    extern int qh_PREmerge_14D410BC0, qh_MERGEexact_14D410B78, qh_DELAUNAY, qh_scale_14D410CB8;
    extern int qh_ATinfinity, qh_noerrexit_14D411594;
    extern double qh_bound_14D411560, qh_MAXabs_coord, qh_DISTround;
    extern char qh_input_14D410E5C[], qh_command_14D410D5C[], qh_version_14171F240[], qh_options_14D410F5C[];
    extern byte qh_jmpbuf_14D411240[];
    int qh_fprintf(void*, const char*, ...);
    void QHullPrint_14058a1c0(const char*, ...);
    void PrintError_140588570(const char*, void*, void*, void*, void*);
    void qh_produce_output();
    void PrintSummary_14055A920(void*);
    void GatherStats_1405872B0();
    void PrintStats_140587980(void*, const char*);
    void MemoryStats_140572C80(void*);
    void PrintStat_140587C80(void*, int, int*);
    void qh_printhelp_singular(void*);
    __declspec(noreturn) void Exit_1411BF4C8(int);
    __declspec(noreturn) void LongJump_14119E7D0(void*, int);
}

// @decomp va=0x140588280 symbol=QHullError_140588280 status=cleaned name=qh_errexit subsys=physics
extern "C" DECOMP_NOINLINE __declspec(noreturn) void QHullError_140588280(int code, void* facet, void* ridge)
{
    if (qh_ferr)
    {
        if (qh_error_14D411630)
        {
            QHullPrint_14058a1c0("\nqhull error while processing previous error.  Exit program\n");
            Exit_1411BF4C8(1);
        }
        qh_error_14D411630 = 1;
        if (!qh_finished_14D4115B4)
            qh_time_14D411544 = 1 - qh_time_14D411544;
        PrintError_140588570("ERRONEOUS", facet, nullptr, ridge, nullptr);
        QHullPrint_14058a1c0("\nWhile executing: %s | %s\n", qh_input_14D410E5C, qh_command_14D410D5C);
        QHullPrint_14058a1c0("Options selected for %s:\n%s\n", qh_version_14171F240, qh_options_14D410F5C);
        if (qh_last_14D411554 >= 0)
        {
            QHullPrint_14058a1c0("Last point added to hull was p%d.", qh_last_14D411554);
            if (qh_merges_14D411C90)
                QHullPrint_14058a1c0("  Last merge was #%d.", qh_merges_14D411C90);
            if (qh_finished_14D4115B4)
                QHullPrint_14058a1c0("\nQhull has finished constructing the hull.");
            else if (qh_postmerging)
                QHullPrint_14058a1c0("\nQhull has started post-merging.");
            QHullPrint_14058a1c0("\n");
        }
        if (qh_force_14D410B2C && (qh_finished_14D4115B4 || (!facet && !ridge)))
            qh_produce_output();
        else
        {
            if (code != 2 && qh_count_14D411C70 > qh_hull_dim + 1)
            {
                QHullPrint_14058a1c0("\nAt error exit:\n");
                PrintSummary_14055A920(qh_ferr);
                if (qh_flag_14D410C68)
                {
                    GatherStats_1405872B0();
                    PrintStats_140587980(qh_ferr, "at error exit");
                    MemoryStats_140572C80(qh_ferr);
                }
            }
            if (qh_flag_14D410BEC)
                PrintStat_140587C80(qh_ferr, qh_stat_14D412754, nullptr);
        }
        if (!code)
            code = 5;
        else if (code == 2)
            qh_printhelp_singular(qh_ferr);
        else if (code == 3 && !qh_PREmerge_14D410BC0)
        {
            void* fp = qh_ferr;
            if (qh_MERGEexact_14D410B78 || qh_bound_14D411560 < DBL_MAX / 2)
                qh_fprintf(fp, "\nA Qhull error has occurred.  Qhull should have corrected the above\nprecision error.  Please send the input and all of the output to\nqhull_bug@geom.umn.edu\n");
            else
            {
                qh_fprintf(fp, "\nPrecision problems were detected during construction of the convex hull.\nThis occurs because convex hull algorithms assume that calculations are\nexact, but floating-point arithmetic has roundoff errors.\n\nTo correct for precision problems, do not use 'Q0'.  By default, Qhull\nselects 'C-0' or 'Qx' and merges non-convex facets.  With option 'QJ',\nQhull joggles the input to prevent precision problems.  See \"Imprecision\nin Qhull\" (qh-impre.htm).\n\nIf you use 'Q0', the output may include\ncoplanar ridges, concave ridges, and flipped facets.  In 4-d and higher,\nQhull may produce a ridge with four neighbors or two facets with the same \nvertices.  Qhull reports these events when they occur.  It stops when a\nconcave ridge, flipped facet, or duplicate facet occurs.\n");
                if (qh_DELAUNAY && !qh_scale_14D410CB8 && qh_MAXabs_coord > 10000.0)
                    qh_fprintf(fp, "\nWhen computing the Delaunay triangulation of coordinates > 1.0,\n"
                           "  - use 'Qbb' to scale the last coordinate to [0,m] (max previous coordinate)\n");
                if (qh_DELAUNAY && !qh_ATinfinity)
                    qh_fprintf(fp, "When computing the Delaunay triangulation:\n"
                           "  - use 'Qz' to add a point at-infinity.  This reduces precision problems.\n");
                qh_fprintf(fp, "\nIf you need triangular output:\n"
                           "  - use option 'QJ' to joggle the input points and remove precision errors\n"
                           "  - or use option 'Ft' instead of 'Q0'.  It triangulates non-simplicial\n"
                           "    facets with added points.\n\nIf you must use 'Q0',\ntry one or more of the following options.  They can not guarantee an output.\n"
                           "  - use 'QbB' to scale the input to a cube.\n"
                           "  - use 'Po' to produce output and prevent partitioning for flipped facets\n"
                           "  - use 'V0' to set min. distance to visible facet as 0 instead of roundoff\n"
                           "  - use 'En' to specify a maximum roundoff error less than %2.2g.\n"
                           "  - options 'Qf', 'Qbb', and 'QR0' may also help\n", qh_DISTround);
                qh_fprintf(fp, "\nTo guarantee simplicial output:\n"
                           "  - use option 'QJ' to joggle the input points and remove precision errors\n"
                           "  - use option 'Ft' to triangulate the output by adding points\n"
                           "  - use exact arithmetic (see \"Imprecision in Qhull\", qh-impre.htm)\n");
            }
        }
        if (qh_noerrexit_14D411594)
        {
            QHullPrint_14058a1c0("qhull error while ending program.  Exit program\n");
            Exit_1411BF4C8(1);
        }
    }
    qh_noerrexit_14D411594 = 1;
    LongJump_14119E7D0(qh_jmpbuf_14D411240, code);
}
} // namespace src_m5

// --- Merged from zqrd_findn.cpp ---
namespace src_m6 {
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
    Set* neighbors;
    byte pad2[0x14];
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
    Facet* bottom;
    unsigned flags;
};
extern "C" void* qh_ferr;
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" double* Centrum_14055CA80(Facet*);
extern "C" int qh_IStracing, qh_hull_dim, qh_large_14D411788, qh_checked_14D411790;
extern "C" int SetSize_1405845C0(Set*);
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);
extern "C" double VertexDistances_14055CB40(Facet*, Facet*, double*, double*);
extern "C" __declspec(noreturn) void QHullError_140588280(int, Facet*, Facet*);

__forceinline void Test(Facet* f, Facet* n, int test, Facet*& best, double* distance, double* low, double* high)
{
    double dist, minimum, maximum;
    if (test)
    {
        ++qh_checked_14D411790;
        DistPlane_14055B4F0(f->center, n, &dist);
        dist *= qh_hull_dim;
        if (dist < 0)
        {
            maximum = 0;
            minimum = dist;
            dist = -dist;
        }
        else
        {
            maximum = dist;
            minimum = 0;
        }
    }
    else
        dist = VertexDistances_14055CB40(f, n, &minimum, &maximum);
    if (dist < *distance)
    {
        best = n;
        *high = maximum;
        *distance = dist;
        *low = minimum;
    }
}
}

// @decomp va=0x140574760 symbol=BestNeighbor_140574760 status=cleaned name=qh_findbestneighbor subsys=physics
extern "C" DECOMP_NOINLINE Facet* BestNeighbor_140574760(Facet* f, double* __restrict distance, double* low, double* high)
{
    int nonconvex = 1;
    Facet* best = nullptr;
    int test = 0;
    int n = SetSize_1405845C0(f->vertices);
    *distance = DBL_MAX;
    if (n > qh_hull_dim * 2 + 20)
    {
        ++qh_large_14D411788;
        test = 1;
        if (!f->center)
            f->center = Centrum_14055CA80(f);
    }
    if (n > qh_hull_dim + 15 && f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            if (r->flags & 0x4000000)
            {
                Facet* neighbor = r->top == f ? r->bottom : r->top;
                Test(f, neighbor, test, best, distance, low, high);
            }
        }
    }
    if (!best)
    {
        nonconvex = 0;
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* neighbor = static_cast<Facet*>(*it))
            {
                ++it;
                Test(f, neighbor, test, best, distance, low, high);
            }
        }
    }
    if (!best)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_findbestneighbor): no neighbors for f%d\n", f->id);
        QHullError_140588280(5, f, nullptr);
    }
    if (test)
        VertexDistances_14055CB40(f, best, low, high);
    if (qh_IStracing >= 3)
        qh_fprintf(qh_ferr, "qh_findbestneighbor: f%d is best neighbor for f%d testcentrum? %d nonconvex? %d dist %2.2g min %2.2g max %2.2g\n",
                   best->id, f->id, test, nonconvex, *distance, *low, *high);
    return best;
}
} // namespace src_m6

// --- Merged from zqrd_flip.cpp ---
namespace src_m7 {
// Qhull: merges flipped facets into their best neighboring facets.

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
    unsigned padFlags : 10;
    unsigned visible : 1;
    unsigned padMore : 4;
    unsigned flipped : 1;
    unsigned padHigh : 14;
    unsigned redundant : 1;
};

extern "C" void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* vertex)
{
    if (!vertex)
        return;
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = vertex;
    ++*size;
    slot[1] = nullptr;
}


extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
extern "C" unsigned qh_visit_id;
extern "C" int qh_hull_dim, qhmem_cntquick;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void* qh_memalloc(int);
struct Merge
{
    double angle;
    Facet* first;
    Facet* second;
    int type;
};
__forceinline Merge* MakeMerge(Facet* a, Facet* b, int type)
{
    __int64 index = qhmem_indextable[sizeof(Merge)];
    void** table = qhmem_freelists;
    Merge* m = static_cast<Merge*>(table[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))]);
    if (m)
    {
        ++qhmem_cntquick;
        table[index] = *static_cast<void**>(table[index]);
    }
    else
        m = static_cast<Merge*>(qh_memalloc(sizeof(Merge)));
    m->first = a;
    m->second = b;
    m->type = type;
    return m;
}

extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int PointId_14057D980(void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack;
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;


extern "C" void qh_memfree(void*, int);

static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, SetSize_1405845C0(set), SetSize_1405845C0(qhmem_tempstack) + 1, last, SetSize_1405845C0(last));
        QHullError_140588280(5, nullptr, nullptr);
    }
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize)
    {
        ++qhmem_cntquickfree;
        void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
extern "C" int qh_trace_14D410CF0, qh_merges_14D411C90, qh_level_14D410CD8, qh_memtrace_14D4116D8;
extern "C" int qh_stats_14D410C68, qh_count_14D411970, qh_furthest_14D411554, qh_setsize_14D4114C0;
extern "C" double qh_sum_14D411980, qh_max_14D411978;
extern "C" Set* qh_merges_14D4115D8;
extern "C" Set* SetTemp_140584640(int);
extern "C" void MergeFacet_140577B50(Facet*, Facet*, double*, double*, int);
extern "C" Facet* BestNeighbor_140574760(Facet*, double*, double*, double*);
extern "C" int MergeDegenerate_140576190();
}

// @decomp va=0x140574a90 symbol=qh_flippedmerges status=cleaned name=qh_flippedmerges subsys=physics
extern "C" DECOMP_NOINLINE void qh_flippedmerges(Facet* list, int* merged)
{
    int count = 0;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_flippedmerges: begin\n");
    for (Facet* f = list; f && f->next; f = f->next)
    {
        if (f->flipped && !f->visible && !f->redundant)
            Append(qh_merges_14D4115D8, MakeMerge(f, f, 4));
    }
    Set* old = PopTemp_140584780();
    qh_merges_14D4115D8 = SetTemp_140584640(qh_setsize_14D4114C0);
    PushTemp_140584840(old);
    if (old)
    {
        void** it = old->entries;
        while (Merge* m = static_cast<Merge*>(*it))
        {
            ++it;
            Facet* f = m->first;
            if (m->type != 4 || f->visible)
                continue;
            if (qh_trace_14D410CF0 - 1 == qh_merges_14D411C90)
                qh_memtrace_14D4116D8 = qh_IStracing = qh_level_14D410CD8;
            double out, low, high;
            Facet* other = BestNeighbor_140574760(f, &out, &low, &high);
            double dist = out;
            if (qh_IStracing)
                qh_fprintf(qh_ferr, "qh_flippedmerges: merge flipped f%d into f%d dist %2.2g during p%d\n",
                           f->id, other->id, dist, qh_furthest_14D411554);
            MergeFacet_140577B50(f, other, &low, &high, 0);
            ++count;
            if (qh_stats_14D410C68)
            {
                ++qh_count_14D411970;
                qh_sum_14D411980 += dist;
                if (dist > qh_max_14D411978)
                    qh_max_14D411978 = dist;
            }
            MergeDegenerate_140576190();
        }
        it = old->entries;
        while (Merge* m = static_cast<Merge*>(*it))
        {
            ++it;
            if (!m->first->visible && !m->second->visible)
                Append(qh_merges_14D4115D8, m);
            else
                qh_memfree(m, sizeof(Merge));
        }
        FreeTemp(old);
    }
    if (count)
        *merged = 1;
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_flippedmerges: merged %d flipped facets into a good neighbor\n", count);
}
} // namespace src_m7

// --- Merged from zqrd_keep.cpp ---
namespace src_m8 {
// Qhull: marks facets to retain based on area, merge count, and minimum area thresholds.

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
    double area;
    byte pad28[0x10];
    Facet* next;
    byte pad40[0x30];
    unsigned unused:10, visible:1, unused2:7, good:1, hasArea:1;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack;
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);

static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, SetSize_1405845C0(set), SetSize_1405845C0(qhmem_tempstack) + 1, last, SetSize_1405845C0(last));
        QHullError_140588280(5, nullptr, nullptr);
    }
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize)
    {
        ++qhmem_cntquickfree;
        void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, Facet* facet)
{
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = facet;
    ++*size;
    slot[1] = nullptr;
}

extern "C" int qh_num_facets, qh_num_good, qh_IStracing;
extern "C" int qh_KEEParea, qh_KEEPmerge;
extern "C" double qh_KEEPminArea;
extern "C" void* qh_ferr;
extern "C" void SortSizes_1411BBEE0(void*, size_t, size_t, int (*)(const void*, const void*));
extern "C" int CompareArea_1405675C0(const void*, const void*);
extern "C" int CompareMerge_140567610(const void*, const void*);

__forceinline void ClearFirst(Set* set, int count)
{
    if (count > 0 && set)
    {
        void** it = set->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            f->good = 0;
            if (!--count)
                break;
        }
    }
}
}

// @decomp va=0x140569230 symbol=qh_markkeep status=cleaned name=qh_markkeep subsys=physics
extern "C" DECOMP_NOINLINE void qh_markkeep(Facet* list)
{
    Set* set = SetTemp_140584640(qh_num_facets);
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_markkeep: only keep %d largest and/or %d most merged facets and/or min area %.2g\n", qh_KEEParea, qh_KEEPmerge, qh_KEEPminArea);
    if (list)
        for (Facet* f = list; f && f->next; f = reinterpret_cast<Facet*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<__int64>(f))))->next)
            if (!f->visible && f->good)
                Append(set, f);
    int count = SetSize_1405845C0(set);
    if (qh_KEEParea)
    {
        SortSizes_1411BBEE0(set->entries, count, sizeof(Facet*), CompareArea_1405675C0);
        ClearFirst(set, count - qh_KEEParea);
    }
    if (qh_KEEPmerge)
    {
        SortSizes_1411BBEE0(set->entries, count, sizeof(Facet*), CompareMerge_140567610);
        ClearFirst(set, count - qh_KEEPmerge);
    }
    if (qh_KEEPminArea < DBL_MAX / 2 && set)
    {
        void** it = set->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (!f->hasArea || f->area < qh_KEEPminArea)
                f->good = 0;
        }
    }
    if (set)
        FreeTemp(set);
    int good = 0;
    for (Facet* f = list; f && f->next; f = f->next)
        if (f->good)
            ++good;
    qh_num_good = good;
}
} // namespace src_m8

// --- Merged from zqrd_maxmin.cpp ---
namespace src_m9 {
// Qhull: finds extreme minimum and maximum input points along each dimension.

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* facet)
{
    if (!facet)
        return;
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = facet;
    ++*size;
    slot[1] = nullptr;
}

extern "C"
{
    extern int qh_hull_dim, qh_IStracing, qh_scale_14D410CB8, qh_zero_14D4115D0, qh_zeroall_14D411168, qh_count_14D4115D4;
    extern double qh_min_14D411570, qh_MAXabs_coord, qh_width_14D4111C8, qh_sum_14D4111C0, qh_max_14D411580;
    extern double qh_minlast_14D4111F0, qh_maxlast_14D4111B8;
    extern double *qh_good_14D410B38, *qh_nearzero_14D411200;
    extern void* qh_ferr;
    void PrintPoints_140560220(void*, const char*, Set*);
}
}

// @decomp va=0x14055f740 symbol=qh_maxmin status=cleaned name=qh_maxmin subsys=physics
extern "C" DECOMP_NOINLINE Set* qh_maxmin(double* points, int count, int dim)
{
    if (qh_zeroall_14D411168)
        qh_zero_14D4115D0 = 1;
    qh_min_14D411570 = 0;
    qh_MAXabs_coord = 0;
    qh_width_14D4111C8 = -DBL_MAX;
    qh_sum_14D4111C0 = 0;
    qh_max_14D411580 = 0;
    qh_count_14D4115D4 = 0;
    Set* result = SetTemp_140584640(2 * dim);
    for (int k = 0; k < dim; ++k)
    {
        double *high, *low;
        if (points == qh_good_14D410B38) low = high = points + dim;
        else low = high = points;
        for (double* p = points; p < points + qh_hull_dim * count; p += qh_hull_dim)
        {
            if (p == qh_good_14D410B38)
                continue;
            if (p[k] > high[k])
                high = p;
            else if (p[k] < low[k])
                low = p;
        }
        if (k == dim - 1)
        {
            qh_minlast_14D4111F0 = low[k];
            qh_maxlast_14D4111B8 = high[k];
        }
        double size;
        if (qh_scale_14D410CB8 && k == dim - 1)
            size = qh_width_14D4111C8;
        else
        {
            size = -low[k] > high[k] ? -low[k] : high[k];
            if (qh_good_14D410B38)
            {
                double v = qh_good_14D410B38[k];
                double magnitude = -v;
                if (!(-v > v)) magnitude = v;
                size = magnitude > size ? magnitude : size;
            }
            double width = high[k] - low[k];
            if (width > qh_width_14D4111C8)
                qh_width_14D4111C8 = width;
        }
        if (size > qh_MAXabs_coord)
            qh_MAXabs_coord = size;
        qh_sum_14D4111C0 += size;
        Append(result, high);
        Append(result, low);
        qh_nearzero_14D411200[k] = qh_sum_14D4111C0 * 80.0 * DBL_EPSILON;
    }
    if (qh_IStracing >= 1)
        PrintPoints_140560220(qh_ferr, "qh_maxmin: found the max and min points (by dim):", result);
    return result;
}
} // namespace src_m9

// --- Merged from zqrd_mcycle.cpp ---
namespace src_m10 {
// Qhull: merges a cycle of coplanar facets into a horizon facet and updates topology.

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
} // namespace src_m10

// --- Merged from zqrd_offfacet.cpp ---
namespace src_m11 {
// Qhull: writes a single facet in Geomview OFF format with optional projection offset and color.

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

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" int PointId_14057D980(void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack;
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);

static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, SetSize_1405845C0(set), SetSize_1405845C0(qhmem_tempstack) + 1, last, SetSize_1405845C0(last));
        QHullError_140588280(5, nullptr, nullptr);
    }
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize)
    {
        ++qhmem_cntquickfree;
        void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* facet)
{
    if (!facet)
        return;
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = facet;
    ++*size;
    slot[1] = nullptr;
}

extern "C" int qh_hull_dim, qh_DROPdim, qh_normal_size;
extern "C" double* ProjectPoint_14055CFE0(double*, Facet*, double);
}

// @decomp va=0x14056d1d0 symbol=PrintOffFacet_14056D1D0 status=cleaned name=PrintOffFacet subsys=physics
extern "C" DECOMP_NOINLINE void PrintOffFacet_14056D1D0(void* fp, Set* points, Facet* f, double offset, double* color)
{
    int count = SetSize_1405845C0(points);
    if (!fp)
        return;
    qh_fprintf(fp, "{ OFF %d 1 1 # f%d\n", count, f->id);
    Set* projected;
    if (!offset)
        projected = points;
    else
    {
        projected = SetTemp_140584640(count);
        if (points)
        {
            void** it = points->entries;
            while (double* point = static_cast<double*>(*it))
            {
                ++it;
                Append(projected, ProjectPoint_14055CFE0(point, f, -offset));
            }
        }
    }
    if (projected)
    {
        void** it = projected->entries;
        while (double* point = static_cast<double*>(*it))
        {
            ++it;
            for (int i = 0; i < qh_hull_dim; ++i)
            {
                if (i == qh_DROPdim)
                    qh_fprintf(fp, "0 ");
                else
                    qh_fprintf(fp, "%8.4g ", point[i]);
            }
            if (projected != points)
                qh_memfree(point, qh_normal_size);
            qh_fprintf(fp, "\n");
        }
    }
    if (projected != points && projected)
        FreeTemp(projected);
    qh_fprintf(fp, "%d ", count);
    for (int i = 0; i < count; ++i)
        qh_fprintf(fp, "%d ", i);
    qh_fprintf(fp, "%8.4g %8.4g %8.4g 1.0 }\n", color[0], color[1], color[2]);
}
} // namespace src_m11

// --- Merged from zqrd_output.cpp ---
namespace src_m12 {
// Physics (QHull): qh_produce_output — runs requested QHull output formatting passes.

namespace
{
struct Facet;
struct Set;
extern "C" Set* qhmem_tempstack;
extern "C" Facet* qh_facet_list;
extern "C" void* qh_ferr;
extern "C" void* qh_fout;
extern "C" int qh_hull_dim, qh_normal_size, qh_PRINTout[28];
extern "C" int qh_flag_14D410D00, qh_flag_14D410D28, qh_flag_14D410B58, qh_flag_14D410B64;
extern "C" int qh_flag_14D410C6C, qh_flag_14D410BEC, qh_flag_14D410B80, qh_flag_14D410CAC;
extern "C" int qh_flag_14D410CF8, qh_flag_14D410C68;
extern "C" int qh_count_14D411C08, qh_count_14D411C38, qh_stat_14D412754, qh_stat_14D412758;
extern "C" double qh_bound_14D410B68, qh_bound_14D411560;
extern "C" byte qh_stat_flags_14D412646[194];
extern "C" int SetSize_1405845C0(Set*);
extern "C" void ClearCenters_1405800A0(int);
extern "C" void VertexNeighbors_140583970();
extern "C" void GetArea_14055EF00(Facet*);
extern "C" void MarkFacets_140580E80(Facet*);
extern "C" void FilterFacets_140569230(Facet*);
extern "C" void PrintSummary_14055A920(void*);
extern "C" void PrintFacets_14056EC70(void*, int, Facet*, Set*, int);
extern "C" void PrintStat_140587C80(void*, int, int);
extern "C" void GatherStats_1405872B0();
extern "C" void PrintStats_140587980(void*, const char*);
extern "C" void MemoryStats_140572C80(void*);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
}

// @decomp va=0x140567370 symbol=qh_produce_output status=cleaned name=qh_produce_output subsys=physics
extern "C" DECOMP_NOINLINE void qh_produce_output()
{
    int depth = SetSize_1405845C0(qhmem_tempstack);
    if (qh_flag_14D410D00)
    {
        ClearCenters_1405800A0(1);
        VertexNeighbors_140583970();
    }
    if (qh_flag_14D410D28)
        GetArea_14055EF00(qh_facet_list);
    MarkFacets_140580E80(qh_facet_list);
    if (qh_flag_14D410B58 || qh_flag_14D410B64 || qh_bound_14D410B68 < DBL_MAX / 2)
        FilterFacets_140569230(qh_facet_list);
    if (qh_flag_14D410C6C)
        PrintSummary_14055A920(qh_ferr);
    else if (!qh_PRINTout[0])
        PrintSummary_14055A920(qh_fout);
    for (int i = 0; i < 28; ++i)
        PrintFacets_14056EC70(qh_fout, qh_PRINTout[i], qh_facet_list, nullptr, 0);
    for (int i = 194; i; )
        qh_stat_flags_14D412646[--i] = 0;
    if (qh_flag_14D410BEC && !qh_flag_14D410B80 && (qh_bound_14D411560 > DBL_MAX / 2 || qh_flag_14D410CAC))
        PrintStat_140587C80(qh_ferr, qh_stat_14D412754, 0);
    if (qh_flag_14D410CF8 && (qh_count_14D411C08 > 0 || qh_count_14D411C38 > 0))
        PrintStat_140587C80(qh_ferr, qh_stat_14D412758, 0);
    if (qh_flag_14D410C68)
    {
        GatherStats_1405872B0();
        PrintStats_140587980(qh_ferr, "");
        MemoryStats_140572C80(qh_ferr);
        int bytes = qh_hull_dim * 8 + 8;
        QHullPrint_14058a1c0("size in bytes: hashentry %d merge %d ridge %d vertex %d facet %d\nnormal %d ridge vertices %d facet vertices or neighbors %d\n",
                             size_t(24), size_t(32), size_t(32), size_t(40), size_t(120), qh_normal_size, bytes, bytes + sizeof(void*));
    }
    if (SetSize_1405845C0(qhmem_tempstack) != depth)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_produce_output): temporary sets not empty (%d)\n", SetSize_1405845C0(qhmem_tempstack));
        QHullError_140588280(5, nullptr, nullptr);
    }
}
} // namespace src_m12

// --- Merged from zqrd_postmerge.cpp ---
namespace src_m13 {
// Physics (QHull): qh_postmerge — merges non-convex facets after main hull construction.

namespace
{
struct Set;
struct Facet
{
    byte pad[0x38];
    Facet* next;
    byte pad40[0x30];
    unsigned flags;
};
struct Vertex
{
    Vertex* next;
    byte pad8[0x1c];
    unsigned flags;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" int qh_IStracing, qh_flag_14D410CA4, qh_flag_14D410C68;
extern "C" void* qh_ferr;
extern "C" byte qh_stat_flags_14D412646[194];
extern "C" void CountPartition_140558DC0(int, int);
extern "C" void PrintSummary_14055A920(void*);
extern "C" void GatherStats_1405872B0();
extern "C" void PrintStats_140587980(void*, const char*);
extern "C" void MemoryStats_140572C80(void*);
extern "C" int qh_setsize_14D4114C0, qh_postmerging, qh_visible_14D411588, qh_count_14D411BB8;
extern "C" int qh_VERTEXneighbors, qh_MERGEexact_14D410B78, qh_PREmerge_14D410BC0, qh_hull_dim;
extern "C" double qh_centrum_14D411198, qh_cos_14D4111A0;
extern "C" Set* qh_degen_14D4115E0;
extern "C" Set* qh_merge_14D4115D8;
extern "C" Vertex* qh_vertex_list;
extern "C" Vertex* qh_newvertex_list;
extern "C" Facet* qh_facet_list;
extern "C" Facet* qh_visible_list;
extern "C" Facet* qh_facets_14D4114E0;
extern "C" Set* SetTemp_140584640(int);
extern "C" void FreeTemp_1405846E0(Set**);
extern "C" void ReduceVertices_140579AC0();
extern "C" void CheckMerges_140574A90(Facet*, volatile int*);
extern "C" void FindMerges_1405754F0(Facet*);
extern "C" void MergeAll_1405730C0(int, int);
}

// @decomp va=0x140572e60 symbol=qh_postmerge status=cleaned name=qh_postmerge subsys=physics
extern "C" DECOMP_NOINLINE void qh_postmerge(const char* reason, double centrum, double cosine, int test)
{
    volatile int merged = 0;
    if (qh_flag_14D410CA4 || qh_IStracing)
    {
        CountPartition_140558DC0(0, 0);
        PrintSummary_14055A920(qh_ferr);
        if (qh_flag_14D410C68)
        {
            void* fp = qh_ferr;
            for (int i = 194; i; )
                qh_stat_flags_14D412646[--i] = 0;
            GatherStats_1405872B0();
            PrintStats_140587980(fp, "reason");
            MemoryStats_140572C80(fp);
        }
        QHullPrint_14058a1c0("\n%s with 'C%.2g' and 'A%.2g'\n", reason, centrum, cosine);
    }
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_postmerge: postmerge.  test vneighbors? %d\n", test);
    qh_centrum_14D411198 = centrum;
    qh_cos_14D4111A0 = cosine;
    qh_postmerging = 1;
    qh_degen_14D4115E0 = SetTemp_140584640(qh_setsize_14D4114C0);
    qh_merge_14D4115D8 = SetTemp_140584640(qh_setsize_14D4114C0);
    if (qh_visible_list != qh_facet_list)
    {
        qh_visible_14D411588 = 1;
        qh_facets_14D4114E0 = qh_facet_list;
        qh_visible_list = qh_facet_list;
        for (Facet* f = qh_facet_list; f && f->next; f = f->next)
        {
            f->flags |= 0x200;
            if (!(f->flags & 0x1000))
                f->flags |= 0x10000000;
            ++qh_count_14D411BB8;
        }
        qh_newvertex_list = qh_vertex_list;
        for (Vertex* v = qh_vertex_list; v && v->next; v = v->next)
            v->flags |= 0x10000000;
        if (qh_VERTEXneighbors)
        {
            for (Vertex* v = qh_vertex_list; v && v->next; v = v->next)
                v->flags |= 0x4000000;
            if (qh_MERGEexact_14D410B78 && qh_hull_dim <= 5)
                ReduceVertices_140579AC0();
        }
        if (!qh_PREmerge_14D410BC0 && !qh_MERGEexact_14D410B78)
        {
            const auto address = _mm_cvtsi64_si128(reinterpret_cast<__int64>(&merged));
            CheckMerges_140574A90(qh_facets_14D4114E0, reinterpret_cast<volatile int*>(_mm_cvtsi128_si64(address)));
        }
    }
    FindMerges_1405754F0(qh_facets_14D4114E0);
    MergeAll_1405730C0(0, test);
    FreeTemp_1405846E0(&qh_merge_14D4115D8);
    FreeTemp_1405846E0(&qh_degen_14D4115E0);
}
} // namespace src_m13

// --- Merged from zqrd_printfacet3.cpp ---
namespace src_m14 {
// Qhull: prints a 3D facet along with its ridges and inner/outer plane lines.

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

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" int PointId_14057D980(void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack;
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);

static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, SetSize_1405845C0(set), SetSize_1405845C0(qhmem_tempstack) + 1, last, SetSize_1405845C0(last));
        QHullError_140588280(5, nullptr, nullptr);
    }
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize)
    {
        ++qhmem_cntquickfree;
        void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* facet)
{
    if (!facet)
        return;
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = facet;
    ++*size;
    slot[1] = nullptr;
}

struct Vertex
{
    byte pad[0x10];
    double* point;
};
extern "C" unsigned qh_visit_id;
extern "C" int qh_hull_dim, qh_visible_14D411588, qh_setsize_14D4114C0;
extern "C" int qh_skip_14D410BE0, qh_dots_14D410B24, qh_lines_14D410C60;
extern "C" int qh_outer_14D410BE8, qh_inner_14D410BD8;
extern "C" double qh_max_14D4111B0;
extern "C" void PrintRidge_14056F600(void*, Facet*, Facet*, Set*, double*);
extern "C" void PrintLine_14056FB80(void*, double*, double*, double*);
extern "C" void PrintOffFacet_14056D1D0(void*, Set*, Facet*, double, double*);
extern "C" Set* qh_facet3vertex(Facet*);
extern "C" __declspec(noalias) void OuterInner_140569130(Facet*, double*, double*);
extern "C" Set* DeleteNth_140584280(Set*, int, int, int);

__forceinline void FreeSet(Set* set)
{
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize)
    {
        ++qhmem_cntquickfree;
        void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
}

// @decomp va=0x14056d4e0 symbol=PrintFacet3_14056D4E0 status=cleaned name=PrintFacet3 subsys=physics
extern "C" DECOMP_NOINLINE void PrintFacet3_14056D4E0(void* fp, Facet* f, double* color)
{
    double black[3] = {0, 0, 0};
    double green[3] = {0, 1, 0};
    double inner, outer;
    OuterInner_140569130(f, &outer, &inner);
    Set* vertices = qh_facet3vertex(f);
    Set* points = SetTemp_140584640(qh_setsize_14D4114C0);
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            Append(points, v->point);
        }
    }
    if (qh_outer_14D410BE8 || (!qh_skip_14D410BE0 && !qh_inner_14D410BD8))
        PrintOffFacet_14056D1D0(fp, points, f, outer, color);
    if (qh_inner_14D410BD8 || (!qh_skip_14D410BE0 && !qh_outer_14D410BE8 && outer - inner > 2.0 * qh_max_14D4111B0 * 0.002))
    {
        for (int i = 2; i >= 0; --i)
            color[i] = 1.0 - color[i];
        PrintOffFacet_14056D1D0(fp, points, f, inner, color);
    }
    if (points)
        FreeTemp(points);
    if (vertices)
        FreeTemp(vertices);
    if ((qh_dots_14D410B24 || qh_lines_14D410C60) && !((f->flags & 0x400) && qh_visible_14D411588))
    {
        f->visit = qh_visit_id;
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* n = static_cast<Facet*>(*it))
            {
                ++it;
                if (n->visit == qh_visit_id)
                    continue;
                Set* edge = DeleteNth_140584280(f->vertices, qh_hull_dim, int(it - (f->neighbors->entries + 1)), 0);
                if (qh_dots_14D410B24 && fp)
                    PrintRidge_14056F600(fp, f, n, edge, black);
                if (qh_lines_14D410C60 && fp)
                    PrintLine_14056FB80(fp, static_cast<Vertex*>(edge->entries[0])->point, static_cast<Vertex*>(edge->entries[1])->point, green);
                if (edge)
                    FreeSet(edge);
            }
        }
    }
}
} // namespace src_m14

// --- Merged from zqrd_printstats.cpp ---
namespace src_m15 {
// Physics (QHull): prints summary statistics for a hull run.

extern "C"
{
    int qh_fprintf(void*, const char*, ...);
    double Sqrt_1411CE2F8(double);
    void PrintStat_140587C80(void*, int, int*);
    extern int qh_num_points, qh_num_vertices, qh_hull_dim;
    extern int qh_numstats_14D412750, qh_samples_14D411BA0, qh_samples_14D411BC8;
    extern double qh_moments_14D411BA8[2], qh_moments_14D411AD8[2];
    extern char qh_input_14D410E5C[], qh_command_14D410D5C[], qh_version_14171F240[], qh_options_14D410F5C[];
    extern double qh_MAXabs_coord, qh_DISTround, qh_ANGLEround, qh_MINoutside, qh_MINvisible, qh_MAXcoplanar;
    extern double qh_width_14D411220, qh_NEARinside, qh_premerge_cos, qh_postmerge_cos;
    extern int qh_keep_14D410D2C, qh_PREmerge_14D410BC0, qh_POSTmerge_14D410BBC;
    extern double qh_premerge_centrum, qh_postmerge_centrum, qh_merge_14D411210, qh_min_14D4111D8;
    extern double* qh_buffer_14D411200;
}

static FORCEINLINE void FinishDeviation(double* moments, int samples)
{
    double mean = moments[0] / samples;
    moments[1] = Sqrt_1411CE2F8(moments[1] / samples - mean * mean);
}

// @decomp va=0x140587980 symbol=PrintStats_140587980 status=cleaned name=PrintStats subsys=physics
extern "C" DECOMP_NOINLINE void PrintStats_140587980(void* fp, const char* message)
{
    if (!fp)
        return;
    if (qh_num_points != qh_num_vertices)
        qh_moments_14D411BA8[0] = qh_moments_14D411BA8[1] = 0.0;
    else
        FinishDeviation(qh_moments_14D411BA8, qh_samples_14D411BA0);
    FinishDeviation(qh_moments_14D411AD8, qh_samples_14D411BC8);
    qh_fprintf(fp, "\n%s\n qhull invoked by: %s | %s\n%s with options:\n%s\n", message, qh_input_14D410E5C, qh_command_14D410D5C, qh_version_14171F240, qh_options_14D410F5C);
    qh_fprintf(fp, "\nprecision constants:\n %6.2g max. abs. coordinate in the (transformed) input ('Qbd:n')\n %6.2g max. roundoff error for distance computation ('En')\n %6.2g max. roundoff error for angle computations\n %6.2g min. distance for outside points ('Wn')\n %6.2g min. distance for visible facets ('Vn')\n %6.2g max. distance for coplanar facets ('Un')\n %6.2g max. facet width for recomputing centrum and area\n",
               qh_MAXabs_coord, qh_DISTround, qh_ANGLEround, qh_MINoutside, qh_MINvisible, qh_MAXcoplanar, qh_width_14D411220);
    if (qh_keep_14D410D2C)
        qh_fprintf(fp, " %6.2g max. distance for near-inside points\n", qh_NEARinside);
    if (qh_premerge_cos < DBL_MAX / 2)
        qh_fprintf(fp, " %6.2g max. cosine for pre-merge angle\n", qh_premerge_cos);
    if (qh_PREmerge_14D410BC0)
        qh_fprintf(fp, " %6.2g radius of pre-merge centrum\n", qh_premerge_centrum);
    if (qh_postmerge_cos < DBL_MAX / 2)
        qh_fprintf(fp, " %6.2g max. cosine for post-merge angle\n", qh_postmerge_cos);
    if (qh_POSTmerge_14D410BBC)
        qh_fprintf(fp, " %6.2g radius of post-merge centrum\n", qh_postmerge_centrum);
    qh_fprintf(fp, " %6.2g max. distance for merging two simplicial facets\n %6.2g max. roundoff error for arithmetic operations\n %6.2g min. denominator for divisions\n  zero diagonal for Gauss: ", qh_merge_14D411210, DBL_EPSILON, qh_min_14D4111D8);
    for (int i = 0; i < qh_hull_dim; ++i)
        qh_fprintf(fp, "%6.2e ", qh_buffer_14D411200[i]);
    qh_fprintf(fp, "\n\n");
    int next = 0;
    while (next < qh_numstats_14D412750)
        PrintStat_140587C80(fp, next, &next);
}
} // namespace src_m15

// --- Merged from zqrd_project3.cpp ---
namespace src_m16 {
// Qhull: prints a 3D facet projected onto its plane with inner/outer offset geometry.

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

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" int PointId_14057D980(void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack;
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);

static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, SetSize_1405845C0(set), SetSize_1405845C0(qhmem_tempstack) + 1, last, SetSize_1405845C0(last));
        QHullError_140588280(5, nullptr, nullptr);
    }
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize)
    {
        ++qhmem_cntquickfree;
        void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* facet)
{
    if (!facet)
        return;
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = facet;
    ++*size;
    slot[1] = nullptr;
}

struct Vertex
{
    byte pad[0x10];
    double* point;
};
extern "C" unsigned qh_visit_id;
extern "C" int qh_hull_dim, qh_visible_14D411588, qh_setsize_14D4114C0;
extern "C" int qh_skip_14D410BE0, qh_dots_14D410B24, qh_lines_14D410C60;
extern "C" int qh_outer_14D410BE8, qh_inner_14D410BD8;
extern "C" double qh_max_14D4111B0;
extern "C" void PrintRidge_14056F600(void*, Facet*, Facet*, Set*, double*);
extern "C" void PrintLine_14056FB80(void*, double*, double*, double*);
extern "C" void PrintOffFacet_14056D1D0(void*, Set*, Facet*, double, double*);
extern "C" Set* qh_facet3vertex(Facet*);
extern "C" __declspec(noalias) void OuterInner_140569130(Facet*, double*, double*);
extern "C" int qh_projected_14D4118A8, qh_normal_size;
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);
extern "C" double* ProjectPoint_14055CFE0(double*, Facet*, double);
struct Ridge
{
    Set* vertices;
    Facet* top;
    Facet* bottom;
};
}

// @decomp va=0x14056cd40 symbol=PrintProjectedFacet3_14056CD40 status=cleaned name=PrintProjectedFacet3 subsys=physics
extern "C" DECOMP_NOINLINE void PrintProjectedFacet3_14056CD40(void* fp, Facet* f, double* color)
{
    double black[3] = {0, 0, 0};
    double green[3] = {0, 1, 0};
    double inner, distance, outer;
    OuterInner_140569130(f, &outer, &inner);
    Set* vertices = qh_facet3vertex(f);
    Set* points = SetTemp_140584640(SetSize_1405845C0(vertices));
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            ++qh_projected_14D4118A8;
            DistPlane_14055B4F0(v->point, f, &distance);
            Append(points, ProjectPoint_14055CFE0(v->point, f, distance));
        }
    }
    if (qh_outer_14D410BE8 || (!qh_skip_14D410BE0 && !qh_inner_14D410BD8))
        PrintOffFacet_14056D1D0(fp, points, f, outer, color);
    if (qh_inner_14D410BD8 || (!qh_skip_14D410BE0 && !qh_outer_14D410BE8 && outer - inner > 2.0 * qh_max_14D4111B0 * 0.002))
    {
        for (int i = 2; i >= 0; --i)
            color[i] = 1.0 - color[i];
        PrintOffFacet_14056D1D0(fp, points, f, inner, color);
    }
    if (points)
    {
        void** it = points->entries;
        while (void* pt = *it)
        {
            ++it;
            qh_memfree(pt, qh_normal_size);
        }
        FreeTemp(points);
    }
    if (vertices)
        FreeTemp(vertices);
    if ((qh_dots_14D410B24 || qh_lines_14D410C60) && !((f->flags & 0x400) && qh_visible_14D411588))
    {
        Set* ridges = f->ridges;
        reinterpret_cast<Facet*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<__int64>(f))))->visit = qh_visit_id;
        if (ridges)
        {
            void** it = ridges->entries;
            while (Ridge* r = static_cast<Ridge*>(*it))
            {
                ++it;
                Facet* n = r->top == f ? r->bottom : r->top;
                if (n->visit == qh_visit_id)
                    continue;
                if (qh_dots_14D410B24 && fp)
                    PrintRidge_14056F600(fp, f, n, r->vertices, black);
                if (qh_lines_14D410C60 && fp)
                    PrintLine_14056FB80(fp, static_cast<Vertex*>(r->vertices->entries[0])->point, static_cast<Vertex*>(r->vertices->entries[1])->point, green);
            }
        }
    }
}
} // namespace src_m16

// --- Merged from zqrd_projectinput.cpp ---
namespace src_m17 {
// Qhull: projects degenerate input dimensions or lifts points to a paraboloid for Delaunay.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* slots[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" int qh_IStracing, qh_hull_dim, qh_normal_size, qh_flag_14D410B80;
static FORCEINLINE void* Allocate(unsigned size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
}
}

extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" void* qh_memalloc(int);
extern "C" void qh_memfree(void*, int);
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void* qh_ferr;
extern "C" int qh_input_14D410D34, qh_count_14D410D38, qh_DELAUNAY, qh_inf_14D410AF8, qh_free_14D410D48;
extern "C" double *qh_lower_14D411188, *qh_upper_14D411180, *qh_points_14D410D40;
extern "C" void qh_projectpoints(signed char*, int, double*, int, int, double*, int);
extern "C" void qh_setdelaunay(int, int, double*);

// @decomp va=0x140560440 symbol=qh_projectinput status=cleaned name=qh_projectinput subsys=physics
extern "C" DECOMP_NOINLINE void qh_projectinput()
{
    int dim = qh_input_14D410D34;
    int count = qh_count_14D410D38;
    double maxheight = 0;
    int bytes = qh_input_14D410D34 + 1;
    signed char* project = static_cast<signed char*>(qh_memalloc(_mm_cvtsi128_si32(_mm_cvtsi32_si128(bytes))));
    memset(project, 0, bytes);
    int i;
    for (i = 0; i < qh_input_14D410D34; ++i)
        if (qh_lower_14D411188[i] == 0 && qh_upper_14D411180[i] == 0)
        {
            project[i] = -1;
            --dim;
        }
    if (qh_DELAUNAY)
    {
        ++dim;
        project[i] = 1;
        if (qh_inf_14D410AF8)
            ++count;
    }
    if (dim != qh_hull_dim)
    {
        qh_fprintf(qh_ferr, "qhull internal error (qh_projectinput): dimension after projection %d != hull_dim %d\n", dim, qh_hull_dim);
        QHullError_140588280(5, nullptr, nullptr);
    }
    double* p = static_cast<double*>(Allocate(count*dim*8));
    if (!p)
    {
        qh_fprintf(qh_ferr, "qhull error: insufficient memory to project %d points\n", qh_count_14D410D38);
        QHullError_140588280(4, nullptr, nullptr);
    }
    qh_projectpoints(project, qh_input_14D410D34+1, qh_points_14D410D40, qh_count_14D410D38, qh_input_14D410D34, p, dim);
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_projectinput: updating lower and upper_bound\n");
    qh_projectpoints(project, qh_input_14D410D34+1, qh_lower_14D411188, 1, qh_input_14D410D34+1, qh_lower_14D411188, dim+1);
    qh_projectpoints(project, qh_input_14D410D34+1, qh_upper_14D411180, 1, qh_input_14D410D34+1, qh_upper_14D411180, dim+1);
    qh_memfree(project, qh_input_14D410D34+1);
    if (qh_free_14D410D48)
    {
        double* old = qh_points_14D410D40;
        if (old)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, old);
        }
    }
    qh_points_14D410D40 = p;
    qh_free_14D410D48 = 1;
    if (qh_DELAUNAY)
    {
        if (qh_inf_14D410AF8)
        {
            double* infinity = p + qh_hull_dim * qh_count_14D410D38;
            for (i = qh_hull_dim-1; i--;)
                infinity[i] = 0;
            for (int n = qh_count_14D410D38; n--;)
            {
                double height = 0;
                for (i = qh_hull_dim-1; i--;)
                {
                    height += *p * *p;
                    infinity[i] += *p++;
                }
                *p++ = height;
                maxheight = height > maxheight ? height : maxheight;
            }
            for (i = qh_hull_dim-1; i--;)
                *p++ /= qh_count_14D410D38;
            *p = maxheight * 1.1;
            ++qh_count_14D410D38;
            if (qh_IStracing)
                qh_fprintf(qh_ferr, "qh_projectinput: projected points to paraboloid for Delaunay\n");
        }
        else
            qh_setdelaunay(qh_hull_dim, qh_count_14D410D38, p);
    }
}
} // namespace src_m17

// --- Merged from zqrd_projpoints.cpp ---
namespace src_m18 {
// Physics (QHull): qh_projectpoints — projects input points onto a lower-dimensional coordinate subspace.

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;

// @decomp va=0x1405607f0 symbol=qh_projectpoints status=cleaned name=qh_projectpoints subsys=physics
extern "C" DECOMP_NOINLINE void qh_projectpoints(signed char* project, int n, double* points, int count, int dim, double* output, int newDim)
{
    int expected = dim;
    int from = 0, to = 0;
    for (int i = 0; i < n; ++i)
        expected += project[i];
    if (expected != newDim)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_projectpoints): newdim %d should be %d after projection\n", newDim, expected);
        QHullError_140588280(5, nullptr, nullptr);
    }

    for (int i = 0; i < n; ++i)
    {
        int index = from;
        if (project[i] == -1)
            ++from;
        else
        {
            double* dst = output + to++;
            if (project[i] == 1)
            {
                if (from >= dim)
                    continue;
            }
            else
                ++from;
            int j = count;
            if (!j)
                goto done;

            double* src = points + index;
            while (j--)
            {
                *dst = *src;
                dst += newDim;
                src += dim;
            }
        }
done:
        if (from >= dim)
            break;
    }
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_projectpoints: projected %d points from dim %d to dim %d\n", count, dim, newDim);
}
} // namespace src_m18

// --- Merged from zqrd_restart.cpp ---
namespace src_m19 {
extern "C"
{
    extern jmp_buf qh_jmpbuf_14D411370;
    extern int qh_allow_14D411548, qh_restarts_14D411BF8, qh_flag_14D411630, qh_stop_14D410CCC;
    extern int qh_rerun_14D410CAC, qh_run_14D41154C, qh_optlen_14D411160, qh_line_14D41115C;
    extern double qh_joggle_14D411560, qh_maxjoggle_14D411C00, qh_tracedist_14D410CE8;
    extern char qh_options_14D410F5C[512];
    extern int qh_tracept_14D410CE0, qh_level_14D410CDC, qh_IStracing, qh_tracemerge_14D410CF0, qh_trace_14D410CD8;
    extern int qhmem_trace, qh_merging_14D410B80;
    extern void *qh_list_14D4114C8, *qh_ferr;
    void FreeBuild_140561EA0(int);
    void JoggleInput_14055F1E0();
    void InitBuild_140581460();
    void qh_buildhull();
    void Check_14057E7D0(void*, int);
    int qh_fprintf(void*, const char*, ...);
    int Format_1401DBD00(char*, const char*, ...);
    __declspec(noreturn) void QHullError_140588280(int, void*, void*);
}

static FORCEINLINE int Length(const char* text)
{
    return *text ? int(strlen(text)) : 0;
}

static FORCEINLINE void RecordRun()
{
    char buffer[200];
    Format_1401DBD00(buffer, "  %s", "_run");
    Format_1401DBD00(buffer + Length(buffer), " %d", qh_run_14D41154C);
    int length = Length(buffer);
    qh_line_14D41115C += length;
    int left = 511 - length;
    if (left < 0)
        left = 0;
    if (qh_line_14D41115C >= 80 && left > 0)
    {
        qh_line_14D41115C = length;
        strncat(qh_options_14D410F5C, "\n", left);
        --left;
    }
    strncat(qh_options_14D410F5C, buffer, left);
}

// @decomp va=0x1405587c0 symbol=qh_build_withrestart status=cleaned name=qh_build_withrestart subsys=physics
extern "C" DECOMP_NOINLINE void qh_build_withrestart()
{
    qh_allow_14D411548 = 1;
    for (;;)
    {
        int restart = setjmp(qh_jmpbuf_14D411370);
        if (restart)
        {
            ++qh_restarts_14D411BF8;
            if (qh_joggle_14D411560 > qh_maxjoggle_14D411C00)
                qh_maxjoggle_14D411C00 = qh_joggle_14D411560;
            qh_flag_14D411630 = 0;
            qh_stop_14D410CCC = 1;
        }
        if (!qh_rerun_14D410CAC && qh_joggle_14D411560 < DBL_MAX/2)
        {
            if (qh_run_14D41154C > 100)
            {
                qh_fprintf(qh_ferr, "\nqhull precision error: %d attempts to construct a convex hull\n        with joggled input.  Increase joggle above 'QJ%2.2g'\n\tor modify qh_JOGGLE... parameters in user.h\n", qh_run_14D41154C, qh_joggle_14D411560);
                QHullError_140588280(5, nullptr, nullptr);
            }
            if (qh_run_14D41154C && !restart)
                break;
        }
        else if (qh_run_14D41154C && qh_run_14D41154C >= qh_rerun_14D410CAC)
            break;
        qh_stop_14D410CCC = 0;
        FreeBuild_140561EA0(1);
        ++qh_run_14D41154C;
        if (!qh_optlen_14D411160)
            qh_optlen_14D411160 = Length(qh_options_14D410F5C);
        else
        {
            qh_options_14D410F5C[qh_optlen_14D411160] = 0;
            qh_line_14D41115C = 80;
        }
        RecordRun();
        if (qh_run_14D41154C == qh_rerun_14D410CAC)
        {
            qh_IStracing = qh_level_14D410CDC;
            if (qh_tracept_14D410CE0 != -1 || qh_tracedist_14D410CE8 < DBL_MAX/2 || qh_tracemerge_14D410CF0)
            {
                qh_trace_14D410CD8 = qh_IStracing ? qh_IStracing : 3;
                qh_IStracing = 0;
            }
            qhmem_trace = qh_IStracing;
        }
        if (qh_joggle_14D411560 < DBL_MAX/2)
            JoggleInput_14055F1E0();
        InitBuild_140581460();
        qh_buildhull();
        if (qh_joggle_14D411560 < DBL_MAX/2 && !qh_merging_14D410B80)
            Check_14057E7D0(qh_list_14D4114C8, 0);
    }
    qh_allow_14D411548 = 0;
}
} // namespace src_m19

// --- Merged from zqrd_ridges.cpp ---
namespace src_m20 {
// Physics (QHull): prints facet ridge listings and counts.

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
} // namespace src_m20

// --- Merged from zqrd_skip.cpp ---
namespace src_m21 {
// Physics (QHull): tests whether a facet should be skipped based on thresholds.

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

extern "C" int qh_hull_dim, qh_PRINTgood, qh_PRINTneighbors;
extern "C" double* qh_lower_threshold;
extern "C" double* qh_upper_threshold;
}

// @decomp va=0x1405726d0 symbol=SkipFacet_1405726D0 status=cleaned name=SkipFacet subsys=physics
extern "C" DECOMP_NOINLINE int SkipFacet_1405726D0(Facet* f)
{
    if (qh_PRINTneighbors)
    {
        if (f->flags & 0x40000)
            return !qh_PRINTgood;
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* other = static_cast<Facet*>(*it))
            {
                ++it;
                if (other->flags & 0x40000)
                    return 0;
            }
        }
        return 1;
    }
    if (qh_PRINTgood)
        return !(f->flags & 0x40000);
    if (!f->normal)
        return 1;
    int good = 1;
    for (int i = 0; i < qh_hull_dim; ++i)
    {
        if (qh_lower_threshold[i] > -DBL_MAX / 2 && qh_lower_threshold[i] > f->normal[i])
            good = 0;
        if (qh_upper_threshold[i] < DBL_MAX / 2 && f->normal[i] > qh_upper_threshold[i])
            good = 0;
    }
    return !good;
}
} // namespace src_m21

// --- Merged from zqrd_trace.cpp ---
namespace src_m22 {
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

// @decomp va=0x140558dc0 symbol=qh_buildtracing status=cleaned name=qh_buildtracing subsys=physics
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
} // namespace src_m22

// --- Merged from zqrd_trmerge.cpp ---
namespace src_m23 {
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
} // namespace src_m23
