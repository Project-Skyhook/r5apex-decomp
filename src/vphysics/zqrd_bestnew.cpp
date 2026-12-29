#include <float.h>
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

// @decomp va=0x14055c140 symbol=qh_findbestnew status=matched name=qh_findbestnew subsys=physics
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

