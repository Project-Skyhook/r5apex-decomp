// Physics (QHull): qh_facetvertices — collects the unique vertices referenced by a facet set.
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
    int visit, id;
    unsigned flags;
};

struct Vertex
{
    Vertex* next;
    byte pad[24];
    unsigned visit;
};
extern "C" unsigned qh_vertex_visit_14D4115CC;
extern "C" Facet* qh_facet_list;
extern "C" Vertex* qh_vertex_list;
extern "C" int qh_num_vertices, qh_setsize_14D4114C0;
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);
extern "C" int SkipFacet_1405726D0(Facet*);

__forceinline void Append(Set*& result, Vertex* vertex)
{
    vertex->visit = qh_vertex_visit_14D4115CC;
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

__forceinline void Collect(Set*& result, Facet* f, int all)
{
    if ((all || !SkipFacet_1405726D0(f)) && f->vertices)
    {
        void** it = f->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v->visit != qh_vertex_visit_14D4115CC)
                Append(result, v);
        }
    }
}
}

// @decomp va=0x140568ed0 symbol=FacetVertices_140568ED0 status=cleaned name=qh_facetvertices subsys=physics
extern "C" DECOMP_NOINLINE Set* FacetVertices_140568ED0(Facet* list, Set* facets, int all)
{
    ++qh_vertex_visit_14D4115CC;
    Set* result;
    if (list == qh_facet_list && all && !facets)
    {
        result = SetTemp_140584640(qh_num_vertices);
        for (Vertex* v = qh_vertex_list; v && v->next; v = v->next)
            Append(result, v);
        goto done;
    }
    result = SetTemp_140584640(qh_setsize_14D4114C0);
    for (Facet* f = list; f && f->next; f = f->next)
        Collect(result, f, all);
    if (facets)
    {
        void** it = facets->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            Collect(result, f, all);
        }
    }
done:
    return result;
}
