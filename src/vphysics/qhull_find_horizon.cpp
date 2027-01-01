// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <float.h>
#include "tier0/pointer_bits.h"

// Walk outward from the first visible facet and mark its horizon.
namespace Horizon
{
struct Facet;
struct Set
{
    int capacity, pad;
    Facet *slots[];
};
struct Facet
{
    double furthest, maxOutside;
    byte pad[16];
    Facet *replacement;
    byte pad2[16];
    Facet *next;
    byte pad3[8];
    Set *ridges;
    Set *neighbors;
    byte pad4[16];
    unsigned visit;
    int id;
    unsigned flags;
};
extern "C"
{
    extern int trace_14D410B54, totalVisible_14D411CB8, visibleCount_14D4114F0, force_14D410B2C, done_14D4115B4,
        formats_14D410BF0[28], tests_14D411B60, coplanarCount_14D411800, restart_14D411548, premerge_14D410BC0,
        exact_14D410B78, merging_14D410B80, horizons_14D411C88, facetCount_14D411528;
    extern unsigned visit_14D4115C8;
    extern double minVisible_14D410BA0, maxCoplanar_14D410B70, joggle_14D411560, maxOut_14D411570,
        maxVertex_14D411578, minVertex_14D411580;
    extern Facet *visible_14D4114E8, *head_14D4114C8;
    extern void *err_14D4114A8, *out_14D4114A0;
    extern byte state_14D411370[];
    extern double *interior_14D4114B0, *first_14D410D40;
    extern int count_14D410D38, dim_14D410D30;
    struct Points
    {
        int capacity, pad;
        double *slots[];
    };
    extern Points *other_14D4115F0;
    int Print_1401DBCB0(void *, const char *, ...);
    void Remove_14057DA10(Facet *);
    void Append_14057B770(Facet *);
    void Error_14058A1C0(const char *, ...);
    void PrintFacet_14056E130(void *, Facet *);
    void PrintRidges_14056E9B0(void *, Facet *);
    void PrintNeighbors_14056FFC0(void *, int, Facet *, Facet *);
    void Dist_14055B4F0(double *, Facet *, double *);
    void PrintLists_140583670();
    __declspec(noreturn) void Jump_14119E7D0(void *, int);
    void Precision_14055A8B0(const char *);
    void PrintAll_140588770(Facet *);
    __declspec(noreturn) void Exit_140588280(int, Facet *, void *);
}
static DECOMP_NOINLINE int PointId_14057D980(double *p)
{
    if (!p)
        return -3;
    if (p == interior_14D4114B0)
        return -2;
    u64 delta = reinterpret_cast<u64>(p) - reinterpret_cast<u64>(first_14D410D40);
    if (delta < u64(count_14D410D38) * dim_14D410D30 * sizeof(double))
        return int(delta / sizeof(double)) / dim_14D410D30;
    if (other_14D4115F0)
    {
        double **it = other_14D4115F0->slots;
        for (int i = 0; it[i]; ++i)
            if (it[i] == p)
                return count_14D410D38 + i;
    }
    return -1;
}
static FORCEINLINE double distanceTo(double *p, Facet *f, int &counter)
{
    double value;
    double *out = &value;
    ++counter;
    Dist_14055B4F0(p, f, out);
    return value;
}
static FORCEINLINE void Trace(Facet *b, const char *label)
{
    if (trace_14D410B54 >= 4 && err_14D4114A8)
    {
        if (b)
        {
            Error_14058A1C0("%s FACET:\n", label);
            void *fp = err_14D4114A8;
            PrintFacet_14056E130(fp, b);
            if (b->ridges)
                PrintRidges_14056E9B0(fp, b);
        }
        if (out_14D4114A0 && force_14D410B2C && b && !done_14D4115B4 && !trace_14D410B54)
        {
            Error_14058A1C0("ERRONEOUS and NEIGHBORING FACETS to output\n");
            for (int i = 0; i < 28; ++i)
                PrintNeighbors_14056FFC0(out_14D4114A0, formats_14D410BF0[i], b, nullptr);
        }
    }
}
// @decomp va=0x140559130 symbol=FindHorizon_140559130 status=cleaned name=qh_findhorizon subsys=physics
extern "C" DECOMP_NOINLINE void FindHorizon_140559130(double *point, Facet *start, int *goodVisible,
                                                      int *goodHorizon)
{
    int horizon = 0, coplanar = 0;
    if (trace_14D410B54 >= 1)
        Print_1401DBCB0(err_14D4114A8, "qh_findhorizon: find horizon for point p%d facet f%d\n",
                        PointId_14057D980(point), start->id);
    ++totalVisible_14D411CB8;
    *goodVisible = *goodHorizon = 0;
    Remove_14057DA10(start);
    Append_14057B770(start);
    visibleCount_14D4114F0 = 1;
    _ReadWriteBarrier();
    if (start->flags & 0x40000)
        ++*goodVisible;
    visible_14D4114E8 = start;
    _ReadWriteBarrier();
    start->flags |= 0x400;
    PointerOps::ThroughSimd(start)->replacement = nullptr;
    Trace(start, "visible");
    ++visit_14D4115C8;
    for (Facet *f = visible_14D4114E8; f && (f->flags & 0x400); f = f->next)
    {
        f->visit = visit_14D4115C8;
        if (f->neighbors)
        {
            Facet **it = f->neighbors->slots;
            while (Facet *b = *it)
            {
                ++it;
                if (b->visit == visit_14D4115C8)
                    continue;
                b->visit = visit_14D4115C8;
                const double d = distanceTo(point, b, tests_14D411B60);
                if (d > minVisible_14D410BA0)
                {
                    ++totalVisible_14D411CB8;
                    Remove_14057DA10(b);
                    Append_14057B770(b);
                    b->flags |= 0x400;
                    b->replacement = nullptr;
                    _ReadWriteBarrier();
                    ++visibleCount_14D4114F0;
                    if (b->flags & 0x40000)
                        ++*goodVisible;
                    Trace(b, "visible");
                }
                else
                {
                    if (d > -maxCoplanar_14D410B70)
                    {
                        b->flags |= 0x800000;
                        _ReadWriteBarrier();
                        ++coplanarCount_14D411800;
                        if (restart_14D411548 && !premerge_14D410BC0 && !exact_14D410B78 &&
                            joggle_14D411560 < DBL_MAX / 2)
                        {
                            if (trace_14D410B54)
                                Print_1401DBCB0(err_14D4114A8, "qh_precision: qhull restart because of %s\n",
                                                "coplanar horizon");
                            Jump_14119E7D0(state_14D411370, 3);
                        }
                        ++coplanar;
                        if (merging_14D410B80)
                        {
                            if (d > 0)
                            {
                                if (d > maxOut_14D411570)
                                    maxOut_14D411570 = d;
                                if (d > maxVertex_14D411578)
                                    maxVertex_14D411578 = d;
                                if (d > b->maxOutside)
                                    b->maxOutside = d;
                            }
                            else if (d < minVertex_14D411580)
                                minVertex_14D411580 = d;
                        }
                        if (trace_14D410B54 >= 2)
                            Print_1401DBCB0(err_14D4114A8,
                                            "qh_findhorizon: point p%d is coplanar to horizon f%d, dist=%2.7g < "
                                            "qh MINvisible (%2.7g)\n",
                                            PointId_14057D980(point), b->id, d, minVisible_14D410BA0);
                    }
                    else
                        b->flags &= ~0x800000u;
                    ++horizons_14D411C88;
                    ++horizon;
                    _ReadWriteBarrier();
                    if (b->flags & 0x40000)
                        ++*goodHorizon;
                    Trace(b, "horizon");
                }
            }
        }
    }
    if (!horizon)
    {
        Precision_14055A8B0("empty horizon");
        Print_1401DBCB0(err_14D4114A8,
                        "qhull precision error (qh_findhorizon): empty horizon\nPoint p%d was above all facets.\n",
                        PointId_14057D980(point));
        PrintAll_140588770(head_14D4114C8);
        Exit_140588280(3, nullptr, nullptr);
    }
    if (trace_14D410B54 >= 1)
        Print_1401DBCB0(err_14D4114A8,
                        "qh_findhorizon: %d horizon facets (good %d), %d visible (good %d), %d coplanar\n",
                        horizon, *goodHorizon, visibleCount_14D4114F0, *goodVisible, coplanar);
    if (trace_14D410B54 >= 4 && facetCount_14D411528 < 50)
        PrintLists_140583670();
}
} // namespace Horizon
