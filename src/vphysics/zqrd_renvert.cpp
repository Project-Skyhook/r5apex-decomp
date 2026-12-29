// @decomp-ltcg
// Qhull: renames a vertex across ridges and facets, updating neighbor links and cleaning extras.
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

extern "C" void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* vertex)
{
    if (!vertex)
        return;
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


struct Ridge
{
    Set* vertices;
    Facet* top;
    Facet* bottom;
    unsigned flags;
};
struct Vertex
{
    byte pad[0x18];
    Set* neighbors;
    unsigned visit, flags;
};

extern "C" int qh_IStracing, qh_trace_vertex_14D411500;
extern "C" int qh_multiple_14D411BE0, qh_pinched_14D411BE8, qh_pair_14D411BF0;
extern "C" Set* qh_deleted_14D4115F8;
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void qh_renameridgevertex(Ridge*, Vertex*, Vertex*);
extern "C" void qh_maydropneighbor(Facet*);
extern "C" int qh_remove_extravertices(Facet*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" void Delete_140583E30(Set*, Facet*);

__forceinline void Remove(Set* set, Vertex* v)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != v && *it)
        ++it;
    if (!*it)
        return;
    void** next = it + 1;
    while ((*it++ = *next++) != nullptr)
    {
    }
    int* size = reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!(*size)--)
        *size = set->capacity;
}

static DECOMP_NOINLINE void DeleteSorted_140583F90(Set* set, Vertex* v)
{
    Remove(set, v);
}
}

// @decomp va=0x14057a7e0 symbol=qh_renamevertex status=cleaned name=qh_renamevertex subsys=physics
extern "C" DECOMP_NOINLINE void qh_renamevertex(Vertex* from, Vertex* to, Set* ridges, Facet* oldfacet, Facet* neighbor)
{
    int trace = 0;
    if (qh_IStracing >= 2 || (from->flags & 0xffffff) == qh_trace_vertex_14D411500 ||
        (to->flags & 0xffffff) == qh_trace_vertex_14D411500)
        trace = 1;
    if (ridges)
    {
        void** it = ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            qh_renameridgevertex(r, from, to);
        }
    }
    if (!oldfacet)
    {
        ++qh_multiple_14D411BE0;
        if (trace)
            QHullPrint_14058a1c0("qh_renamevertex: renamed v%d to v%d in several facets\n", from->flags & 0xffffff, to->flags & 0xffffff);
        if (from->neighbors)
        {
            void** it = from->neighbors->entries;
            while (Facet* f = static_cast<Facet*>(*it))
            {
                ++it;
                qh_maydropneighbor(f);
                Remove(f->vertices, from);
                if (qh_remove_extravertices(f))
                    --it;
            }
        }
        if (!(from->flags & 0x8000000))
        {
            from->flags |= 0x8000000;
            Append(qh_deleted_14D4115F8, from);
        }
    }
    else if (SetSize_1405845C0(from->neighbors) == 2)
    {
        ++qh_pair_14D411BF0;
        if (trace)
            QHullPrint_14058a1c0("qh_renamevertex: renamed v%d to v%d in oldfacet f%d\n",
                                 from->flags & 0xffffff, to->flags & 0xffffff, oldfacet->id);
        if (from->neighbors)
        {
            void** it = from->neighbors->entries;
            while (Facet* f = static_cast<Facet*>(*it))
            {
                ++it;
                DeleteSorted_140583F90(f->vertices, from);
            }
        }
        from->flags |= 0x8000000;
        Append(qh_deleted_14D4115F8, from);
    }
    else
    {
        ++qh_pinched_14D411BE8;
        if (trace || qh_IStracing)
            QHullPrint_14058a1c0("qh_renamevertex: renamed pinched v%d to v%d between f%d and f%d\n",
                                 from->flags & 0xffffff, to->flags & 0xffffff, oldfacet->id, neighbor->id);
        DeleteSorted_140583F90(oldfacet->vertices, from);
        Delete_140583E30(from->neighbors, oldfacet);
        qh_remove_extravertices(neighbor);
    }
}
