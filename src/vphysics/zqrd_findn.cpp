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

