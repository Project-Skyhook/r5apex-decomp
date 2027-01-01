// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>
#include <math.h>
namespace HullSimplex
{
union Entry
{
    double* point;
    int size;
};
struct Set
{
    int capacity, pad;
    Entry entries[];
};
extern "C"
{
    extern int hullDim_14D410D30, trace_14D410B54, restart_14D411548, premerge_14D410BC0, exact_14D410B78,
        initial_14D411C70, searches_14D411C68;
    extern double *goodPoint_14D410B38, joggle_14D411560;
    extern byte state_14D411370[];
    extern void* err_14D4114A8;
    int Size_1405845C0(Set*);
    void Append_140583BA0(Set**, double*);
    void Grow_1405840D0(Set**);
    double Determinant_14055E8C0(double*, Set*, int, int*);
    int PointId_14057D980(double*);
    int Print_1401DBCB0(void*, const char*, ...);
    void Error_14058A1C0(const char*, ...);
    void Exit_140588280(int, void*, void*);
    __declspec(noreturn) void Jump_14119E7D0(void*, int);
}
static FORCEINLINE bool Contains(Set* set, double* p)
{
    if (set)
    {
        Entry* it = set->entries;
        while (double* point = it->point)
        {
            ++it;
            if (point == p)
                return true;
        }
    }
    return false;
}
// The last slot stores the next one-based index until the set fills and the null sentinel reaches it.
static FORCEINLINE void Add(Set** simplex, double* point)
{
    Set* set = *simplex;
    int *last, size;
    if (!set || (last = &set->entries[set->capacity].size, (size = *last) == 0))
    {
        Grow_1405840D0(simplex);
        set = *simplex;
        last = &set->entries[set->capacity].size;
        size = *last;
    }
    set->entries[size - 1].point = point;
    ++*last;
    set->entries[size].point = nullptr;
}
// @decomp va=0x14055fa60 symbol=HullSimplex_14055FA60 status=cleaned name=qh_maxsimplex subsys=physics
extern "C" DECOMP_NOINLINE void HullSimplex_14055FA60(int dim, Set* extremes, double* points, int count,
                                                      Set** simplex)
{
    double minX = DBL_MAX, maxX = -DBL_MAX;
    double *minPoint = nullptr, *maxPoint = nullptr;
    int nearZero = 0;
    int size = Size_1405845C0(*simplex);
    // Seed the simplex with distinct points at opposite ends of the first axis.
    if (size < 2)
    {
        if (Size_1405845C0(extremes) >= 2)
        {
            if (extremes)
            {
                Entry* it = extremes->entries;
                while (double* p = it->point)
                {
                    ++it;
                    if (*p > maxX)
                    {
                        maxX = *p;
                        maxPoint = p;
                    }
                    if (*p < minX)
                    {
                        minX = *p;
                        minPoint = p;
                    }
                }
            }
        }
        else
        {
            // An extreme-only search passes a null base with zero count.
            u64 end = reinterpret_cast<u64>(points) + sizeof(double) * (count * hullDim_14D410D30);
            for (double* p = points; reinterpret_cast<u64>(p) < end; p += hullDim_14D410D30)
            {
                if (p == goodPoint_14D410B38)
                    continue;
                if (*p > maxX)
                {
                    maxX = *p;
                    maxPoint = p;
                }
                if (*p < minX)
                {
                    minX = *p;
                    minPoint = p;
                }
            }
        }
        if (!Contains(*simplex, minPoint))
            Append_140583BA0(simplex, minPoint);
        if (Size_1405845C0(*simplex) < 2 && !Contains(*simplex, maxPoint))
            Append_140583BA0(simplex, maxPoint);
        size = Size_1405845C0(*simplex);
        if (size < 2)
        {
            if (restart_14D411548 && !premerge_14D410BC0 && !exact_14D410B78 && joggle_14D411560 < DBL_MAX / 2)
            {
                if (trace_14D410B54)
                    Print_1401DBCB0(err_14D4114A8, "qh_precision: qhull restart because of %s\n",
                                    "input has same x coordinate");
                Jump_14119E7D0(state_14D411370, 3);
            }
            if (initial_14D411C70 > hullDim_14D410D30 + 1)
            {
                if (err_14D4114A8)
                    Error_14058A1C0("qhull precision error (qh_maxsimplex for voronoi_center):\n%d points with "
                                    "the same x coordinate.\n",
                                    count + Size_1405845C0(extremes));
                Exit_140588280(3, nullptr, nullptr);
            }
            else
            {
                if (err_14D4114A8)
                    Error_14058A1C0("qhull input error: input is less than %d-dimensional since it has the "
                                    "same x coordinate\n",
                                    hullDim_14D410D30);
                Exit_140588280(1, nullptr, nullptr);
            }
        }
    }
    for (; size < dim + 1; ++size)
    {
        double* best = nullptr;
        double maximum = -DBL_MAX;
        int singular;
        if (extremes)
        {
            Entry* it = extremes->entries;
            while (double* p = it->point)
            {
                ++it;
                if (Contains(*simplex, p))
                    continue;
                double value = fabs(Determinant_14055E8C0(p, *simplex, size, &singular));
                if (value > maximum)
                {
                    nearZero = singular;
                    maximum = value;
                    best = p;
                }
            }
        }
        // Fall back to the full point cloud if the extremes cannot extend the simplex reliably.
        if (!best || nearZero)
        {
            ++searches_14D411C68;
            if (!best)
            {
                if (trace_14D410B54)
                    Print_1401DBCB0(err_14D4114A8,
                                    "qh_maxsimplex: searching all points for %d-th initial vertex.\n",
                                    size + 1);
            }
            else if (trace_14D410B54)
                Print_1401DBCB0(
                    err_14D4114A8,
                    "qh_maxsimplex: searching all points for %d-th initial vertex, better than p%d det %2.2g\n",
                    size + 1, PointId_14057D980(best), maximum);
            u64 end = reinterpret_cast<u64>(points) + sizeof(double) * (count * hullDim_14D410D30);
            for (double* p = points; reinterpret_cast<u64>(p) < end; p += hullDim_14D410D30)
            {
                if (p == goodPoint_14D410B38 || Contains(*simplex, p))
                    continue;
                double value = fabs(Determinant_14055E8C0(p, *simplex, size, &singular));
                if (value > maximum)
                {
                    nearZero = singular;
                    maximum = value;
                    best = p;
                }
            }
        }
        if (!best)
        {
            Error_14058A1C0("qhull internal error (qh_maxsimplex): not enough points available\n");
            Exit_140588280(5, nullptr, nullptr);
        }
        else
            Add(simplex, best);
        if (trace_14D410B54 >= 1)
            Print_1401DBCB0(err_14D4114A8,
                            "qh_maxsimplex: selected point p%d for %d`th initial vertex, det=%2.2g\n",
                            PointId_14057D980(best), size + 1, maximum);
    }
}
} // namespace HullSimplex
