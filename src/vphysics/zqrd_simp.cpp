// Physics (QHull): qh_makenew_simplicial — creates simplicial replacement facets from horizon ridges.
#include "tier0/platform.h"

namespace
{
struct Vertex
{
    byte pad[0x24];
    unsigned id : 24;
};
struct Facet;
struct FacetSet { int capacity, pad; Facet* entries[1]; };
struct VertexSet { int capacity, pad; Vertex* entries[1]; };
struct Facet
{
    byte pad[0x20];
    Facet* cycle;
    byte reserved[0x28];
    FacetSet* neighbors;
    byte reserved58[0x14];
    int id;
    unsigned flags;
};
extern "C" __declspec(noalias) VertexSet* MatchVertices_14057C040(Facet*, Facet*, int*, int*);
extern "C" Facet* MakeFacet_14057C300(VertexSet*, int, Facet*);
extern "C" int qh_PREmerge_14D410BC0, qh_MERGEexact_14D410B78, qh_ONLYgood_14D410BB0, qh_IStracing;
extern "C" void* qh_ferr;
extern "C" int qh_fprintf(void*, const char*, ...);
}

// @decomp va=0x14057c820 symbol=qh_makenew_simplicial status=cleaned name=qh_makenew_simplicial subsys=physics
extern "C" DECOMP_NOINLINE Facet* qh_makenew_simplicial(Facet* visible, Vertex* apex, int* count)
{
    Facet* result = nullptr;
    int skipHorizon = 0, skipVisible = 0;
    Facet** it = visible->neighbors->entries;
    while (Facet* horizon = *it)
    {
        ++it;
        if (horizon->flags & 0x2400)
            continue;
        VertexSet* vertices = MatchVertices_14057C040(horizon, visible, &skipHorizon, &skipVisible);
        vertices->entries[0] = apex;
        int flip = (skipVisible ^ skipHorizon) & 1;
        int top = (horizon->flags & 0x800) ? (skipHorizon & 1) : !(skipHorizon & 1);
        result = MakeFacet_14057C300(vertices, top, horizon);
        ++*count;
        if ((horizon->flags & 0x800000) && (qh_PREmerge_14D410BC0 || qh_MERGEexact_14D410B78))
        {
            result->flags |= 0x1000000;
            result->cycle = result;
        }
        if (!qh_ONLYgood_14D410BB0)
            horizon->neighbors->entries[skipHorizon] = result;
        if (qh_IStracing >= 4)
            qh_fprintf(qh_ferr, "qh_makenew_simplicial: create facet f%d top %d from v%d and horizon f%d skip %d top %d and visible f%d skip %d, flip? %d\n",
                       result->id, top, apex->id, horizon->id, skipHorizon,
                       (horizon->flags >> 11) & 1, visible->id, skipVisible, flip);
    }
    return result;
}
