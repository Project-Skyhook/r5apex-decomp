#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>
namespace HullStats
{
union Element
{
    void* pointer;
    int size;
};
struct Set
{
    int capacity;
    int pad;
    Element* Items()
    {
        return reinterpret_cast<Element*>(this + 1);
    }
};
struct Vertex
{
    Vertex* next;
    byte reserved[8];
    double* point;
    Set* neighbors;
    unsigned visit;
    unsigned flags;
};
struct Facet
{
    byte reserved[0x18];
    double* normal;
    byte pad[0x18];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    byte tail[8];
    unsigned flags;
};
extern "C"
{
    extern int randomDistance_14D410C80;
    extern int saved_14D411658;
    extern int normalSize_14D4114B8;
    extern int points_14D410D38;
    extern double angleSum_14D411730;
    extern int facetBytes_14D411A28;
    extern int ridgeBytes_14D411A38;
    extern int pointBytes_14D411A30;
    extern int vertexBytes_14D411A40;
    extern int angleCount_14D411728;
    extern int ridgeCount_14D411B50;
    extern int facetCount_14D411B30;
    extern int neighborCount_14D411B48;
    extern int vertexCount_14D411B58;
    extern int incidence_14D411B68;
    extern int merges_14D411B40;
    extern int maxMerges_14D411B38;
    extern Set* deleted_14D4115F8;
    extern int numVertices_14D41152C;
    extern int liveVertices_14D411CE8;
    extern int merging_14D410B80;
    extern int approx_14D410AE8;
    extern double joggle_14D411560;
    extern double outer_14D411570;
    extern double maxOuter_14D411A00;
    extern double inner_14D411580;
    extern double minInner_14D411AB0;
    extern Facet* facets_14D4114C8;
    extern int delaunay_14D410B20;
    extern int upper_14D410CF4;
    extern int newFacets_14D411588;
    extern void* errors_14D4116D0;
    extern int maxVertices_14D411A18;
    extern int maxNeighbors_14D4119F0;
    extern int maxRidges_14D411A08;
    extern int dim_14D410D30;
    extern double maxAngle_14D411738;
    extern double minAngle_14D411740;
    extern int distanceTests_14D4118B8;
    extern double maxDist_14D411CC0;
    extern double minDist_14D411CC8;
    extern Vertex* vertices_14D411510;
    extern int maxIncidence_14D411A20;
    int SetSize_1405845C0(Set*);
    void Error_14058A1C0(const char*, ...);
    void PrintSet_140584480(void*, const char*, Set*);
    void Exit_140588280(int, Facet*, void*);
    double Angle_14055C8E0(double*, double*);
    void DistPlane_14055B4F0(double*, Facet*, double*);
}
static_assert(sizeof(Vertex) == 40 && offsetof(Vertex, flags) == 36, "vertex layout");
static_assert(sizeof(Facet) == 120 && offsetof(Facet, flags) == 112, "facet layout");

// The last slot stores the count plus one, or zero when all slots are in use.
static FORCEINLINE int Count(Set* set)
{
    if (!set)
        return 0;
    int n = set->Items()[set->capacity].size;
    if (n)
    {
        --n;
        if (n > set->capacity)
        {
            Error_14058A1C0(
                "qhull internal error (qh_setsize): current set size %d is greater than maximum size %d\n", n,
                set->capacity);
            PrintSet_140584480(errors_14D4116D0, "set: ", set);
            Exit_140588280(5, nullptr, nullptr);
        }
    }
    else
        n = set->capacity;
    return n;
}
static FORCEINLINE void Max(int& x, int n)
{
    if (x < n)
        x = n;
}
// @decomp va=0x1405872b0 symbol=HullStats_1405872B0 status=cleaned name=qh_collectstatistics subsys=physics
extern "C" void HullStats_1405872B0()
{
    saved_14D411658 = randomDistance_14D410C80;
    randomDistance_14D410C80 = 0;
    angleSum_14D411730 = 0;
    facetBytes_14D411A28 = 0;
    ridgeBytes_14D411A38 = 0;
    pointBytes_14D411A30 = 0x1bf8u + unsigned(points_14D410D38) * normalSize_14D4114B8;
    vertexBytes_14D411A40 = 0;
    angleCount_14D411728 = 0;
    ridgeCount_14D411B50 = 0;
    facetCount_14D411B30 = 0;
    neighborCount_14D411B48 = 0;
    vertexCount_14D411B58 = 0;
    incidence_14D411B68 = 0;
    merges_14D411B40 = 0;
    maxMerges_14D411B38 = 0;
    liveVertices_14D411CE8 = numVertices_14D41152C - SetSize_1405845C0(deleted_14D4115F8);
    if (merging_14D410B80 || approx_14D410AE8 || joggle_14D411560 < DBL_MAX / 2)
    {
        if (outer_14D411570 > maxOuter_14D411A00)
            maxOuter_14D411A00 = outer_14D411570;
        if (merging_14D410B80 && inner_14D411580 < minInner_14D411AB0)
            minInner_14D411AB0 = inner_14D411580;
    }
    // Mark the opposite Delaunay hull as seen before collecting unique neighbor pairs.
    for (Facet* f = facets_14D4114C8; f && f->next; f = f->next)
        f->flags &= ~0x2000;
    if (delaunay_14D410B20)
        for (Facet* f = facets_14D4114C8; f && f->next; f = f->next)
            if (((f->flags >> 16) & 1) != upper_14D410CF4)
                f->flags |= 0x2000;
    for (Facet* f = facets_14D4114C8; f && f->next; f = f->next)
    {
        if ((f->flags & 0x400) && newFacets_14D411588)
            continue;
        int nv = Count(f->vertices);
        int nn = Count(PointerOps::ThroughCarry(f->neighbors));
        int nr = Count(f->ridges);
        ++facetCount_14D411B30;
        vertexCount_14D411B58 += nv;
        Max(maxVertices_14D411A18, nv);
        neighborCount_14D411B48 += nn;
        Max(maxNeighbors_14D4119F0, nn);
        merges_14D411B40 += f->flags & 511;
        Max(maxMerges_14D411B38, f->flags & 511);
        if (nr)
        {
            ridgeCount_14D411B50 += nr;
            Max(maxRidges_14D411A08, nr);
        }
        facetBytes_14D411A28 += normalSize_14D4114B8 + 8u * (nv + 19u + nn);
        // Two facets share each ridge, but each owns its list of ridge pointers.
        if (f->ridges)
            ridgeBytes_14D411A38 += (8ull * (dim_14D410D30 - 1 + 6ull) * nr) / 2 + 16 + 8 * nr;
        if (f->outside)
            pointBytes_14D411A30 += 16u + 8u * Count(f->outside);
        if (f->coplanar)
            pointBytes_14D411A30 += 16u + 8u * Count(f->coplanar);
        if (f->flags & 0x2000)
            continue;
        f->flags |= 0x2000;
        if (f->neighbors)
            for (Element* p = f->neighbors->Items(); p->pointer;)
            {
                Facet* other = static_cast<Facet*>((p++)->pointer);
                // The two reserved entries mark duplicate and merging ridges.
                if (reinterpret_cast<size_t>(other) - 1 <= 1 || (other->flags & 0x2000))
                    continue;
                if (f->normal && other->normal)
                {
                    double angle = Angle_14055C8E0(f->normal, other->normal);
                    ++angleCount_14D411728;
                    angleSum_14D411730 += angle;
                    if (angle > maxAngle_14D411738)
                        maxAngle_14D411738 = angle;
                    if (angle < minAngle_14D411740)
                        minAngle_14D411740 = angle;
                }
            }
        if (f->normal && f->vertices)
            for (Element* p = f->vertices->Items(); p->pointer;)
            {
                Vertex* v = static_cast<Vertex*>((p++)->pointer);
                double d;
                ++distanceTests_14D4118B8;
                DistPlane_14055B4F0(v->point, f, &d);
                if (d > maxDist_14D411CC0)
                    maxDist_14D411CC0 = d;
                if (d < minDist_14D411CC8)
                    minDist_14D411CC8 = d;
            }
    }
    for (Vertex* v = vertices_14D411510; v && v->next; v = v->next)
    {
        if (v->flags & 0x8000000)
            continue;
        vertexBytes_14D411A40 += 40;
        if (v->neighbors)
        {
            int n = Count(v->neighbors);
            incidence_14D411B68 += n;
            Max(maxIncidence_14D411A20, n);
            vertexBytes_14D411A40 += 40u + 8u * n;
        }
    }
    randomDistance_14D410C80 = saved_14D411658;
}
} // namespace HullStats
