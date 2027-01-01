// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <float.h>

namespace HullBuild
{
struct Facet;
struct Vertex
{
    byte pad[16];
    double* point;
};
struct Set
{
    int capacity, pad;
    Vertex* slots[];
};
extern "C"
{
    extern int status_14D411650, vertexCount_14D411538, retry_14D411568, furthest_14D411554;
    struct Counters
    {
        unsigned first, second;
    };
    extern Counters sequence_14D41153C, visits_14D4115C8;
    extern int goodPointId_14D410B30, goodVertexId_14D410B44, count_14D410D38, dim_14D410D30;
    extern double *goodPoint_14D410B38, *goodVertex_14D410B48, *points_14D410D40;
    extern int scaleLast_14D410CB8, delaunay_14D410B20, split_14D410CC8, threshold_14D410B40, dropDim_14D410B28,
        formats_14D410BF0[28], upper_14D410CF4;
    extern double minLast_14D4111F0, maxLast_14D4111B8, maxWidth_14D4111C8, roundoff_14D411190;
    extern double *upperThreshold_14D411170, *lowerThreshold_14D411178;
    extern int print_14D410BE4, trace_14D410B54, traceLevel_14D410CD8;
    extern char command_14D410D5C[], program_14D410E5C[], options_14D410F5C[], version_14171F240[];
    extern Facet *head_14D4114C8, *cursor_14D4114D8;
    extern int premerge_14D410BC0, onlyGood_14D410BB0, merging_14D410B80, exact_14D410B78, checks_14D4118A0;
    extern double preAngle_14D410B10, preRadius_14D410B88, angle_14D4111A0, radius_14D411198;
    extern void* errors_14D4114A8;
    double* Point_140583280(int);
    Set* MaxMin_14055F740(double*, int, int);
    void Scale_140560A30(double*, int, int, double, double, double);
    void DetermineRoundoff_14055E2F0();
    Set* InitialVertices_140582050(int, Set*, double*, int);
    void InitialHull_140581980(Set*);
    void PartitionAll_140559B40(Set*, double*, int);
    void Error_14058A1C0(const char*, ...);
    __declspec(noreturn) void Exit_140588280(int, Facet*, void*);
    void Reset_140583760(int);
    void Select_140581390();
    Facet* FindBestNew_14055C140(double*, Facet*, double*, int*, int*);
    int AddPoint_140557F10(double*, Facet*, int);
    void Release_1405846E0(Set**);
    int FindGood_140580780(Facet*, int);
    int Print_1401DBCB0(void*, const char*, ...);
    int PointId_14057D980(double*);
}
static FORCEINLINE bool Contains(Set* s, double* point)
{
    if (s)
    {
        Vertex** it = s->slots;
        while (auto* v = *it)
        {
            ++it;
            if (v->point == point)
                return true;
        }
    }
    return false;
}
// @decomp va=0x140581460 symbol=HullBuild_140581460 status=cleaned name=qh_initbuild subsys=physics
extern "C" DECOMP_NOINLINE void HullBuild_140581460()
{
    status_14D411650 = 0;
    sequence_14D41153C.first = 0;
    sequence_14D41153C.second = 0;
    ;
    vertexCount_14D411538 = 0;
    visits_14D4115C8.first = 0;
    visits_14D4115C8.second = 0;
    ;
    retry_14D411568 = 0;
    furthest_14D411554 = -1;
    if (goodPointId_14D410B30 > 0)
        goodPoint_14D410B38 = Point_140583280(goodPointId_14D410B30 - 1);
    else if (goodPointId_14D410B30 < 0)
        goodPoint_14D410B38 = Point_140583280(-1 - goodPointId_14D410B30);
    if (goodVertexId_14D410B44 > 0)
        goodVertex_14D410B48 = Point_140583280(goodVertexId_14D410B44 - 1);
    else if (goodVertexId_14D410B44 < 0)
        goodVertex_14D410B48 = Point_140583280(-1 - goodVertexId_14D410B44);
    if ((goodPointId_14D410B30 &&
         (reinterpret_cast<u64>(goodPoint_14D410B38) < reinterpret_cast<u64>(points_14D410D40) ||
          reinterpret_cast<u64>(goodPoint_14D410B38) >
              reinterpret_cast<u64>(Point_140583280(count_14D410D38 - 1)))) ||
        (goodVertexId_14D410B44 &&
         (reinterpret_cast<u64>(goodVertex_14D410B48) < reinterpret_cast<u64>(points_14D410D40) ||
          reinterpret_cast<u64>(goodVertex_14D410B48) >
              reinterpret_cast<u64>(Point_140583280(count_14D410D38 - 1)))))
    {
        Error_14058A1C0("qhull input error: either QGn or QVn point is > p%d\n", count_14D410D38 - 1);
        Exit_140588280(1, nullptr, nullptr);
    }
    Set* const extremes = MaxMin_14055F740(points_14D410D40, count_14D410D38, dim_14D410D30);
    Set* extreme = extremes;
    if (scaleLast_14D410CB8)
        Scale_140560A30(points_14D410D40, count_14D410D38, dim_14D410D30, minLast_14D4111F0, maxLast_14D4111B8,
                        maxWidth_14D4111C8);
    DetermineRoundoff_14055E2F0();
    // Select the appropriate side of the lifted hull unless explicit output limits take precedence.
    if (delaunay_14D410B20)
    {
        int last = dim_14D410D30 - 1;
        if (upperThreshold_14D411170[last] > DBL_MAX / 2 && lowerThreshold_14D411178[last] < -DBL_MAX / 2)
        {
            const int split = split_14D410CC8;
            int i = 28;
            const int threshold = threshold_14D410B40;
            while (i--)
                if (formats_14D410BF0[i] == 7 && dropDim_14D410B28 < 0 && !threshold && !split)
                    break;
            if (i < 0)
            {
                if (upper_14D410CF4)
                {
                    lowerThreshold_14D411178[last] = 2 * roundoff_14D411190;
                    threshold_14D410B40 = 1;
                }
                else
                {
                    upperThreshold_14D411170[last] = -2 * roundoff_14D411190;
                    if (!threshold_14D410B40)
                        split_14D410CC8 = 1;
                }
            }
        }
    }
    // Keep both temporary sets alive until the initial vertices have been checked.
    Set* const initial = InitialVertices_140582050(dim_14D410D30, extremes, points_14D410D40, count_14D410D38);
    Set* vertices = initial;
    InitialHull_140581980(initial);
    PartitionAll_140559B40(initial, points_14D410D40, count_14D410D38);
    if (print_14D410BE4 || traceLevel_14D410CD8 || trace_14D410B54)
    {
        if (traceLevel_14D410CD8 || trace_14D410B54)
            Error_14058A1C0("\nTrace level %d for %s | %s\n",
                            trace_14D410B54 ? trace_14D410B54 : traceLevel_14D410CD8, program_14D410E5C,
                            command_14D410D5C);
        Error_14058A1C0("Options selected for qhull %s:\n%s\n", version_14171F240, options_14D410F5C);
    }
    Reset_140583760(0);
    cursor_14D4114D8 = head_14D4114C8;
    Select_140581390();
    if (premerge_14D410BC0)
    {
        angle_14D4111A0 = preAngle_14D410B10;
        radius_14D411198 = preRadius_14D410B88;
    }
    if (onlyGood_14D410BB0)
    {
        if (goodVertexId_14D410B44 > 0 && merging_14D410B80)
        {
            Error_14058A1C0("qhull input error: 'Qg QVn' (only good vertex) does not work with merging.\nUse "
                            "'QJ' to joggle the input or 'Q0' to turn off merging.\n");
            Exit_140588280(1, nullptr, nullptr);
        }
        if (!threshold_14D410B40 && !goodPointId_14D410B30 &&
            (exact_14D410B78 || premerge_14D410BC0 || !goodVertex_14D410B48))
        {
            Error_14058A1C0(
                "qhull input error: 'Qg' (ONLYgood) needs a good threshold ('Pd0D0'), a\n\t\t\t\t\t\t good "
                "point (QGn or QG-n), or a good vertex with 'QJ' or 'Q0' (QVn).\n");
            Exit_140588280(1, nullptr, nullptr);
        }
        if (goodVertexId_14D410B44 > 0 && !merging_14D410B80 && !Contains(initial, goodVertex_14D410B48))
        {
            double dist;
            int outside, tests;
            Facet* facet = FindBestNew_14055C140(goodVertex_14D410B48, head_14D4114C8, &dist, &outside, &tests);
            checks_14D4118A0 += tests;
            if (!outside)
            {
                Error_14058A1C0("qhull input error: point for QV%d is inside initial simplex.  It can not be "
                                "made a vertex.\n",
                                PointId_14057D980(goodVertex_14D410B48));
                Exit_140588280(1, nullptr, nullptr);
            }
            if (!AddPoint_140557F10(goodVertex_14D410B48, facet, 0))
            {
                Release_1405846E0(&vertices);
                Release_1405846E0(&extreme);
                return;
            }
        }
        FindGood_140580780(head_14D4114C8, 0);
    }
    Release_1405846E0(&vertices);
    Release_1405846E0(&extreme);
    if (trace_14D410B54 >= 1)
        Print_1401DBCB0(errors_14D4114A8, "qh_initbuild: initial hull created and points partitioned\n");
}
} // namespace HullBuild
