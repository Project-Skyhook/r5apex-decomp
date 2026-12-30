// Qhull statistics initialization and point-list helpers.

#include "tier0/platform.h"

struct QhStat {
    u8 pad0[0x610];
    u8 id[0xD0];             // +0x610
    const char* doc[0xC2];   // +0x6E0
    short count[0xC2];       // +0xCF0
    u8 type[0xC2];           // +0xE74
    u8 pad1[0x10A];          // +0xF36 .. +0x1040
    int next;                // +0x1040
    int precisionStart;      // +0x1044
    int voff;                // +0x1048
};
static_assert(__builtin_offsetof(QhStat, id) == 0x610, "id");
static_assert(__builtin_offsetof(QhStat, doc) == 0x6E0, "doc");
static_assert(__builtin_offsetof(QhStat, count) == 0xCF0, "count");
static_assert(__builtin_offsetof(QhStat, type) == 0xE74, "type");
static_assert(__builtin_offsetof(QhStat, next) == 0x1040, "next");
static_assert(__builtin_offsetof(QhStat, voff) == 0x1048, "voff");

extern "C" QhStat g_qhstat_14d411710;

#define ZDEF_(t, i, d, c) \
    g_qhstat_14d411710.id[g_qhstat_14d411710.next++] = (i); \
    g_qhstat_14d411710.doc[(i)] = (d); \
    g_qhstat_14d411710.count[(i)] = (c); \
    g_qhstat_14d411710.type[(i)] = (t);

#define ZZINC_(i) \
    g_qhstat_14d411710.id[g_qhstat_14d411710.next++] = (i);

// @decomp va=0x140584970 symbol=qh_initstat_precision status=cleaned name=qh_initstat_precision subsys=physics
extern "C" DECOMP_NOINLINE void qh_initstat_precision()
{
    ZDEF_(0, 0x39, "precision statistics", -1)
    ZDEF_(1, 0x7d, nullptr, -1)
    ZDEF_(6, 0x7e, "ave. distance of a new vertex to a facet (not 0s)", 125)
    ZDEF_(7, 0x7f, "max. distance of a new vertex to a facet", -1)
    ZDEF_(7, 0xb6, "max. distance of an output vertex to a facet", -1)
    ZDEF_(8, 0xb7, "min. distance of an output vertex to a facet", -1)
    ZDEF_(8, 0x73, "min. denominator in hyperplane computation", -1)
    g_qhstat_14d411710.precisionStart = g_qhstat_14d411710.next;
    ZDEF_(0, 0x3a, "precision problems", -1)
    ZDEF_(1, 0x21, "coplanar half ridges in output", -1)
    ZDEF_(1, 0x17, "concave half ridges in output", -1)
    ZDEF_(1, 0x4f, "flipped facets", -1)
    ZDEF_(1, 0x1e, "coplanar horizon facets for new vertices", -1)
    ZDEF_(1, 0x20, "coplanar points during partitioning", -1)
    ZDEF_(1, 0x75, "degenerate hyperplanes recomputed with gaussian elimination", -1)
    ZDEF_(1, 0x77, "nearly singular or axis-parallel hyperplanes", -1)
    ZDEF_(1, 0xe, "zero divisors during back substitute", -1)
    ZDEF_(1, 0x50, "zero divisors during gaussian elimination", -1)
    ZDEF_(1, 0x76, "ridges with multiple neighbors", -1)
}

// @decomp va=0x140584d40 symbol=qh_initstat_summary status=cleaned name=qh_initstat_summary subsys=physics
extern "C" DECOMP_NOINLINE void qh_initstat_summary()
{
    ZDEF_(0, 0x38, "summary information", -1)
    ZDEF_(1, 0xbb, "number of vertices in output", -1)
    ZDEF_(1, 0x84, "number of facets in output", -1)
    ZDEF_(2, 0x88, "average number of ridges per facet", 132)
    ZDEF_(2, 0x88, "average number of ridges per facet", 132)
    ZDEF_(3, 0x5f, "maximum number of ridges", -1)
    ZDEF_(2, 0x87, "average number of neighbors per facet", 132)
    ZDEF_(3, 0x5c, "maximum number of neighbors", -1)
    ZDEF_(2, 0x89, "average number of vertices per facet", 132)
    ZDEF_(3, 0x61, "maximum number of vertices", -1)
    ZDEF_(2, 0x8b, "average number of neighbors per vertex", 187)
    ZDEF_(3, 0x62, "maximum number of neighbors", -1)
    ZDEF_(6, 0x22, "cpu seconds for qhull after input", -1)
    ZDEF_(1, 0xb4, "vertices created altogether", -1)
    ZDEF_(1, 0xac, "facets created altogether", -1)
    ZDEF_(1, 0xb3, "ridges created altogether", -1)
    ZDEF_(1, 0x95, "facets before post merge", -1)
    ZDEF_(2, 0x86, "average merges per facet (at most 511)", 132)
    ZDEF_(3, 0x85, "  maximum merges for a facet (at most 511)", -1)
    ZDEF_(1, 0x3, nullptr, -1)
    ZDEF_(6, 0x4, "average angle (cosine) for all ridges", 3)
    ZDEF_(7, 0x5, "  maximum angle (cosine) of a ridge", -1)
    ZDEF_(8, 0x6, "  minimum angle (cosine) of a ridge", -1)
    ZDEF_(6, 0x8, "total area of facets", -1)
    ZDEF_(7, 0x9, "  maximum facet area", -1)
    ZDEF_(8, 0xa, "  minimum facet area", -1)
}

// @decomp va=0x1405852b0 symbol=qh_initstat_build status=cleaned name=qh_initstat_build subsys=physics
extern "C" DECOMP_NOINLINE void qh_initstat_build()
{
    ZDEF_(0, 0x40, "build hull statistics", -1)
    ZDEF_(1, 0x97, "points processed", -1)
    ZDEF_(1, 0x9d, "retries due to precision problems", -1)
    ZDEF_(7, 0x9e, "  max. random joggle", -1)
    ZDEF_(3, 0x60, "max. vertices at any one time", -1)
    ZDEF_(1, 0xb5, "ave. visible facets per iteration", 151)
    ZDEF_(1, 0x56, "  ave. visible facets without an horizon neighbor", 151)
    ZDEF_(2, 0xbc, "  ave. facets deleted per iteration", 151)
    ZDEF_(3, 0xbd, "    maximum", -1)
    ZDEF_(2, 0xbe, "ave. visible vertices per iteration", 151)
    ZDEF_(3, 0xbf, "    maximum", -1)
    ZDEF_(2, 0x2d, "  ave. vertices deleted per iteration", 151)
    ZDEF_(3, 0x2e, "    maximum vertices deleted", -1)
    ZDEF_(1, 0xaf, "ave. horizon facets per iteration", 151)
    ZDEF_(2, 0x7b, "ave. new or merged facets per iteration", 151)
    ZDEF_(3, 0x7c, "    maximum (includes initial simplex)", -1)
    ZDEF_(6, 0x79, "average new facet balance", 151)
    ZDEF_(6, 0x7a, "  standard deviation", -1)
    ZDEF_(6, 0x93, "average partition balance", 146)
    ZDEF_(6, 0x94, "  standard deviation", -1)
    ZDEF_(1, 0x92, "  number of trials", -1)
    ZDEF_(1, 0xab, "searches of all points for initial simplex", -1)
    ZDEF_(1, 0x2f, "determinants computed (area & initial hull)", -1)
    ZDEF_(1, 0x80, "determinants not computed because vertex too low", -1)
    ZDEF_(1, 0x83, "points ignored (not above max_outside)", -1)
    ZDEF_(1, 0x81, "points ignored (not above a good facet)", -1)
    ZDEF_(1, 0x82, "points ignored (didn't create a good new facet)", -1)
    ZDEF_(1, 0x51, "good facets found", -1)
    ZDEF_(1, 0x8a, "distance tests for facet visibility", -1)
    ZDEF_(1, 0x36, "distance tests to report minimum vertex", -1)
    ZDEF_(1, 0xae, "points checked for facets' outer planes", -1)
    ZDEF_(1, 0x12, "  ave. distance tests per check", 174)
}

// @decomp va=0x140585980 symbol=qh_initstat_partition status=cleaned name=qh_initstat_partition subsys=physics
extern "C" DECOMP_NOINLINE void qh_initstat_partition()
{
    ZDEF_(0, 0x3b, "partitioning statistics", -1)
    ZDEF_(1, 0x8e, "inside points", -1)
    ZDEF_(1, 0x91, "  inside points kept with a facet", -1)
    ZDEF_(1, 0x1f, "  inside points that were coplanar with a facet", -1)
    ZDEF_(6, 0x5d, "difference in max_outside at final check", -1)
    ZDEF_(1, 0x90, "distance tests for initial partition", -1)
    ZDEF_(1, 0xb2, "partitions of a point", -1)
    ZDEF_(1, 0x8f, "distance tests for partitioning", -1)
    ZDEF_(1, 0x30, "distance tests for checking flipped facets", -1)
    ZDEF_(1, 0x31, "distance tests for checking convexity", -1)
    ZDEF_(1, 0x32, "distance tests for checking good point", -1)
    ZDEF_(1, 0x33, "distance tests for output", -1)
    ZDEF_(1, 0x35, "distance tests for statistics", -1)
    ZDEF_(1, 0x34, "total number of distance tests", -1)
    ZDEF_(1, 0xb1, "partitions of coplanar points or deleted vertices", -1)
    ZDEF_(1, 0x8d, "   distance tests for these partitions", -1)
    ZDEF_(1, 0x13, "distance tests for computing furthest", -1)
}

// @decomp va=0x140585d10 symbol=qh_initstat_merge_prep status=cleaned name=qh_initstat_merge_prep subsys=physics
extern "C" DECOMP_NOINLINE void qh_initstat_merge_prep()
{
    ZDEF_(0, 0x3c, "statistics for matching ridges", -1)
    ZDEF_(1, 0x52, "total lookups for matching ridges of new facets", -1)
    ZDEF_(1, 0x55, "average number of tests to match a ridge", 82)
    ZDEF_(1, 0x53, "total lookups of subridges (duplicates and boundary)", -1)
    ZDEF_(1, 0x54, "average number of tests per subridge", 83)
    ZDEF_(1, 0x4a, "duplicated ridges in same merge cycle", -1)
    ZDEF_(1, 0x45, "duplicated ridges with flipped facets", -1)
    ZDEF_(0, 0x3d, "statistics for determining merges", -1)
    ZDEF_(1, 0x7, "angles computed for ridge convexity", -1)
    ZDEF_(1, 0xf, "best merges used centrum instead of vertices", -1)
    ZDEF_(1, 0x10, "distance tests for best merge", -1)
    ZDEF_(1, 0x11, "distance tests for centrum convexity", -1)
    ZDEF_(1, 0x37, "distance tests for checking simplicial convexity", -1)
    ZDEF_(1, 0x1c, "coplanar angles in getmergeset", -1)
    ZDEF_(1, 0x1d, "coplanar centrums in getmergeset", -1)
    ZDEF_(1, 0x18, "concave ridges in getmergeset", -1)
}

// @decomp va=0x140586080 symbol=qh_initstat_merging status=cleaned name=qh_initstat_merging subsys=physics
extern "C" DECOMP_NOINLINE void qh_initstat_merging()
{
    ZDEF_(0, 0x3e, "statistics for merging", -1)
    ZDEF_(1, 0x96, "merge iterations", -1)
    ZDEF_(2, 0x69, "ave. initial non-convex ridges per iteration", 150)
    ZDEF_(2, 0x6a, "  maximum", -1)
    ZDEF_(2, 0x6e, "  ave. additional non-convex ridges per iteration", 150)
    ZDEF_(2, 0x6f, "  maximum additional in one pass", -1)
    ZDEF_(2, 0x6b, "initial non-convex ridges for post merging", -1)
    ZDEF_(2, 0x70, "  additional non-convex ridges", -1)
    ZDEF_(7, 0x5e, "max distance of vertex or coplanar point above facet (w/roundoff)", -1)
    ZDEF_(8, 0x74, "max distance of merged vertex below facet (or roundoff)", -1)
    ZDEF_(1, 0xc0, "centrums frozen due to a wide merge", -1)
    ZDEF_(1, 0xc1, "centrums frozen due to extra vertices", -1)
    ZDEF_(1, 0xb0, "total number of facets or cycles of facets merged", -1)
    ZDEF_(1, 0x71, "merged a simplex", -1)
    ZDEF_(1, 0x8c, "simplices merged into coplanar horizon", -1)
    ZDEF_(1, 0x25, "cycles of facets merged into coplanar horizon", -1)
    ZDEF_(2, 0x24, "  ave. facets per cycle", 37)
    ZDEF_(3, 0x23, "  max. facets", -1)
    ZDEF_(1, 0x6c, "new facets merged into horizon", -1)
    ZDEF_(1, 0x6d, "new facets merged", -1)
    ZDEF_(1, 0x68, "horizon facets merged into new facets", -1)
    ZDEF_(1, 0x72, "vertices deleted by merging", -1)
    ZDEF_(1, 0x26, "vertices deleted by merging into coplanar horizon", -1)
    ZDEF_(1, 0x2a, "vertices deleted by degenerate facet", -1)
    ZDEF_(1, 0x67, "merges due to flipped facets in duplicated ridge", -1)
    ZDEF_(1, 0x78, "merges due to redundant neighbors", -1)
    ZDEF_(2, 0xad, "non-convex vertex neighbors", -1)
}

// @decomp va=0x140586650 symbol=qh_initstat_merge_reasons status=cleaned name=qh_initstat_merge_reasons subsys=physics
extern "C" DECOMP_NOINLINE void qh_initstat_merge_reasons()
{
    ZDEF_(1, 0x0, "merges due to angle coplanar facets", -1)
    ZDEF_(6, 0x2, "  average merge distance", 0)
    ZDEF_(7, 0x1, "  maximum merge distance", -1)
    ZDEF_(1, 0x19, "merges due to coplanar facets", -1)
    ZDEF_(6, 0x1b, "  average merge distance", 25)
    ZDEF_(7, 0x1a, "  maximum merge distance", -1)
    ZDEF_(1, 0x14, "merges due to concave facets", -1)
    ZDEF_(6, 0x16, "  average merge distance", 20)
    ZDEF_(7, 0x15, "  maximum merge distance", -1)
    ZDEF_(1, 0xb, "coplanar/concave merges due to avoiding old merge", -1)
    ZDEF_(6, 0xd, "  average merge distance", 11)
    ZDEF_(7, 0xc, "  maximum merge distance", -1)
    ZDEF_(1, 0x27, "merges due to degenerate facets", -1)
    ZDEF_(6, 0x29, "  average merge distance", 39)
    ZDEF_(7, 0x28, "  maximum merge distance", -1)
    ZDEF_(1, 0x4c, "merges due to removing flipped facets", -1)
    ZDEF_(6, 0x4e, "  average merge distance", 76)
    ZDEF_(7, 0x4d, "  maximum merge distance", -1)
    ZDEF_(1, 0x46, "merges due to duplicated ridges", -1)
    ZDEF_(6, 0x48, "  average merge distance", 70)
    ZDEF_(7, 0x47, "  maximum merge distance", -1)
}

// @decomp va=0x140586a90 symbol=qh_initstat_vertex_memory status=cleaned name=qh_initstat_vertex_memory subsys=physics
extern "C" DECOMP_NOINLINE void qh_initstat_vertex_memory()
{
    ZDEF_(0, 0x3f, "renamed vertex statistics", -1)
    ZDEF_(1, 0x9c, "renamed vertices shared by two facets", -1)
    ZDEF_(1, 0x9b, "renamed vertices in a pinched facet", -1)
    ZDEF_(1, 0x9a, "renamed vertices shared by multiple facets", -1)
    ZDEF_(1, 0x4b, "rename failures due to duplicated ridges", -1)
    ZDEF_(1, 0x49, "  duplicate ridges detected", -1)
    ZDEF_(1, 0x2c, "deleted ridges due to renamed vertices", -1)
    ZDEF_(1, 0x44, "dropped neighbors due to renamed vertices", -1)
    ZDEF_(1, 0x43, "degenerate facets due to dropped neighbors", -1)
    ZDEF_(1, 0x2b, "  facets deleted because of no neighbors", -1)
    ZDEF_(1, 0x98, "vertices removed from facets due to no ridges", -1)
    ZDEF_(1, 0x99, "  deleted", -1)
    ZDEF_(1, 0x5a, "vertex intersections for locating redundant vertices", -1)
    ZDEF_(1, 0x58, "intersections failed to find a redundant vertex", -1)
    ZDEF_(1, 0x57, "intersections found redundant vertices", -1)
    ZDEF_(2, 0x5b, "   ave. number found per vertex", 87)
    ZDEF_(3, 0x59, "   max. found for a vertex", -1)
    ZDEF_(1, 0xb8, nullptr, -1)
    ZDEF_(2, 0xb9, "  ave. number of ridges per tested vertex", 184)
    ZDEF_(3, 0xba, "  max. number of ridges per tested vertex", -1)
    ZDEF_(0, 0x41, "memory usage statistics (in bytes)", -1)
    ZDEF_(2, 0x63, "for facets and their normals, neighbor and vertex sets", -1)
    ZDEF_(2, 0x66, "for vertices and their neighbor sets", -1)
    ZDEF_(2, 0x64, "for input points and outside and coplanar sets", -1)
    ZDEF_(2, 0x65, "for ridges and their vertex sets", -1)
}

// @decomp va=0x140586fd0 symbol=qh_initstat_voronoi status=cleaned name=qh_initstat_voronoi subsys=physics
extern "C" DECOMP_NOINLINE void qh_initstat_voronoi()
{
    g_qhstat_14d411710.voff = g_qhstat_14d411710.next;
    ZDEF_(0, 0x42, "Voronoi ridge statistics", -1)
    ZDEF_(1, 0x9f, "non-simplicial Voronoi vertices for all ridges", -1)
    ZDEF_(6, 0xa0, "  ave. distance to ridge", 159)
    ZDEF_(7, 0xa1, "  max. distance to ridge", -1)
    ZDEF_(1, 0xa5, "bounded ridges", -1)
    ZDEF_(6, 0xa6, "  ave. distance of midpoint to ridge", 165)
    ZDEF_(7, 0xa7, "  max. distance of midpoint to ridge", -1)
    ZDEF_(1, 0xa8, "bounded ridges with ok normal", -1)
    ZDEF_(6, 0xa9, "  ave. angle to ridge", 168)
    ZDEF_(7, 0xaa, "  max. angle to ridge", -1)
    ZDEF_(1, 0xa2, "bounded ridges with near-zero normal", -1)
    ZDEF_(6, 0xa3, "  ave. angle to ridge", 162)
    ZDEF_(7, 0xa4, "  max. angle to ridge", -1)
}

// ---------------------------------------------------------------------------

// QHull point lookup and point_add helpers


namespace QHullPointImpl
{
    union setelemT
    {
        void* p;
        s32 i;
    };

    struct setT
    {
        s32 maxsize;
        setelemT e[1];
    };

    extern "C" s32 g_qhNumPoints_14D410D38;
    extern "C" s32 g_qhHullDim_14D410D30;
    extern "C" double* g_qhFirstPoint_14D410D40;
    extern "C" setT* g_qhOtherPoints_14D4115F0;

    extern "C" s32 qh_setsize(setT* set);
    extern "C" s32 qh_pointid_w3k(double* point);
    extern "C" void QHull_PrintFunc(const char* fmt, ...);
    extern "C" void QHullError_140588280(s32 exitcode, void* facet, void* ridge);

    // @decomp va=0x140583280 symbol=qh_point status=cleaned name=qh_point subsys=physics
    extern "C" DECOMP_NOINLINE void* qh_point(s32 id)
    {
        if (id < 0)
            return nullptr;
        if (id < g_qhNumPoints_14D410D38)
            return reinterpret_cast<void*>(reinterpret_cast<u8*>(g_qhFirstPoint_14D410D40) + static_cast<s64>(id * g_qhHullDim_14D410D30) * 8);
        id -= g_qhNumPoints_14D410D38;
        if (id < qh_setsize(g_qhOtherPoints_14D4115F0))
            return g_qhOtherPoints_14D4115F0->e[id].p;
        return nullptr;
    }

    // @decomp va=0x1405832f0 symbol=qh_point_add status=cleaned name=qh_point_add subsys=physics
    extern "C" DECOMP_NOINLINE void qh_point_add(setT* set, void* point, void* elem)
    {
        s32 maxsize = set->maxsize;
        s32 last = set->e[maxsize].i;
        s32 size = last ? last - 1 : maxsize;
        s32 id = qh_pointid_w3k(static_cast<double*>(point));
        if (id < 0)
        {
            QHull_PrintFunc("qhull internal warning (point_add): unknown point %p id %d\n", point, id);
        }
        else if (id >= size)
        {
            QHull_PrintFunc("qhull internal error (point_add): point p%d is out of bounds (%d)\n", id, size);
            QHullError_140588280(5, nullptr, nullptr);
        }
        else
        {
            set->e[id].p = elem;
        }
    }
}