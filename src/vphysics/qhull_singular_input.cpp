#include <intrin.h>
#include <float.h>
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
    byte pad[0x10];
    double* point;
};

extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);

extern "C" double qh_DISTround_14D4111A8;
extern "C" int qh_hull_dim_14D410D30, qh_num_points_14D410D38, qh_HALFspace_14D410B50, qh_DELAUNAY_14D410B20, qh_ATinfinity_14D410AF8, qh_projected_14D4118A8;
extern "C" double* qh_interior_point_14D4114B0;
extern "C" double* qh_first_point_14D410D40;
extern "C" Facet* qh_facet_list_14D4114C8;
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);
extern "C" int qh_pointid_w3k(double*);
extern "C" void qh_collectzero_or_print_w3k(void*, const char*, Facet*, Set*, int);
extern "C" int fputs_1411AC6DC(const char*, void*);
}

// @decomp va=0x14056f300 symbol=qh_printhelp_singular status=cleaned name=qh_printhelp_singular subsys=physics
extern "C" DECOMP_NOINLINE void qh_printhelp_singular(void* fp)
{
    if (!fp)
        return;
    PrintStream_1401DBCB0(fp, "\nThe input to qhull appears to be less than %d dimensional, or a\ncomputation has overflowed.\n\nQhull could not construct a clearly convex simplex from points:\n", qh_hull_dim_14D410D30);
    qh_collectzero_or_print_w3k(fp, "", qh_facet_list_14D4114C8, nullptr, 1);
    PrintStream_1401DBCB0(fp, "\nThe center point is coplanar with a facet, or a vertex is coplanar\nwith a neighboring facet.  The maximum round off error for\ncomputing distances is %2.2g.  The center point, facets and distances\nto the center point are as follows:\n\n", qh_DISTround_14D4111A8);
    u64 centerBits;
    _addcarry_u64(0, reinterpret_cast<u64>(qh_interior_point_14D4114B0), 0, &centerBits);
    double* center = reinterpret_cast<double*>(centerBits);
    int dim = qh_hull_dim_14D410D30;
    if (center)
    {
        fputs_1411AC6DC("center point", fp);
        for (; dim; --dim)
        {
            const double value = *center++;
            PrintStream_1401DBCB0(fp, " %8.4g", value);
        }
        PrintStream_1401DBCB0(fp, "\n");
    }
    PrintStream_1401DBCB0(fp, "\n");
    for (Facet* f = qh_facet_list_14D4114C8; f && f->next; f = f->next)
    {
        PrintStream_1401DBCB0(fp, "facet");
        if (f->vertices)
        {
            void** it = f->vertices->entries;
            while (Vertex* v = static_cast<Vertex*>(*it))
            {
                ++it;
                PrintStream_1401DBCB0(fp, " p%d", qh_pointid_w3k(v->point));
            }
        }
        ++qh_projected_14D4118A8;
        double distance;
        DistPlane_14055B4F0(qh_interior_point_14D4114B0, f, &distance);
        PrintStream_1401DBCB0(fp, " distance= %4.2g\n", distance);
    }
    if (qh_HALFspace_14D410B50)
        PrintStream_1401DBCB0(fp, "\nThese points are the dual of the given halfspaces.  They indicate that\nthe intersection is degenerate.\n");
    PrintStream_1401DBCB0(fp, "\nThese points either have a maximum or minimum x-coordinate, or\nthey maximize the determinant for k coordinates.  Trial points\nare first selected from points that maximize a coordinate.\n");
    if (qh_hull_dim_14D410D30 >= 8)
        PrintStream_1401DBCB0(fp, "\nBecause of the high dimension, the min x-coordinate and max-coordinate\npoints are used if the determinant is non-zero.  Option 'Qs' will\ndo a better, though much slower, job.  Instead of 'Qs', you can change\nthe points by randomly rotating the input with 'QR0'.\n");
    PrintStream_1401DBCB0(fp, "\nThe min and max coordinates for each dimension are:\n");
    for (int i = 0; i < qh_hull_dim_14D410D30; ++i)
    {
        double low = DBL_MAX, high = -DBL_MIN;
        int n = qh_num_points_14D410D38;
        double* p = qh_first_point_14D410D40 + i;
        for (; n; --n, p += qh_hull_dim_14D410D30)
        {
            if (*p > high)
                high = *p;
            if (*p < low)
                low = *p;
        }
        PrintStream_1401DBCB0(fp, "  %d:  %8.4g  %8.4g  difference= %4.4g\n", i, low, high, high - low);
    }
    PrintStream_1401DBCB0(fp, "\nIf the input should be full dimensional, you have several options that\nmay determine an initial simplex:\n  - use 'QJ'  to joggle the input and make it full dimensional\n  - use 'QbB' to scale the points to the unit cube\n  - use 'QR0' to randomly rotate the input for different maximum points\n  - use 'Qs'  to search all points for the initial simplex\n  - use 'En'  to specify a maximum roundoff error less than %2.2g.\n  - trace execution with 'T3' to see the determinant for each point.\n", qh_DISTround_14D4111A8);
    PrintStream_1401DBCB0(fp, "\nIf the input is lower dimensional:\n  - use 'QJ' to joggle the input and make it full dimensional\n  - use 'Qbk:0Bk:0' to delete coordinate k from the input.  You should\n    pick the coordinate with the least range.  The hull will have the\n    correct topology.\n  - determine the flat containing the points, rotate the points\n    into a coordinate plane, and delete the other coordinates.\n  - add one or more points to make the input full dimensional.\n");
    if (qh_DELAUNAY_14D410B20 && !qh_ATinfinity_14D410AF8)
        PrintStream_1401DBCB0(fp, "\n\nThis is a Delaunay triangulation and the input is co-circular or co-spherical:\n  - use 'Qz' to add a point \"at infinity\" (i.e., above the paraboloid)\n  - or use 'QJ' to joggle the input and avoid co-circular data\n");
}
