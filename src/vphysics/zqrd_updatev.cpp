// Qhull: deletes interior vertices and refreshes vertex neighbor lists.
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


__forceinline void Remove(Set* set, Facet* facet)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != facet && *it)
        ++it;
    if (!*it)
        return;
    int* size = reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!(*size)--)
        *size = set->capacity;
    void** last = set->entries + *size - 1;
    *it = *last;
    *last = nullptr;
}


struct Vertex
{
    Vertex* next;
    Vertex* previous;
    double* point;
    Set* neighbors;
    unsigned visit, flags;
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void* qh_ferr;
extern "C" int qh_IStracing, qh_vertexneighbors_14D411164;
extern "C" Vertex* qh_newvertex_14D411520;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" Facet* qh_visible_14D4114E8;
extern "C" Set* qh_deleted_14D4115F8;
extern "C" void Compact_140583D10(Set*);
extern "C" int PointId_14057D980(double*);

__forceinline void Delete(Vertex* v, Facet* f)
{
    v->flags |= 0x8000000;
    Append(qh_deleted_14D4115F8, v);
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_updatevertices: delete vertex p%d (v%d) in f%d\n",
                   PointId_14057D980(v->point), v->flags & 0xffffff, f->id);
}

template<bool neighbors>
__forceinline void Update()
{
    for (Facet* f = qh_visible_14D4114E8; f && (f->flags & 0x400); f = f->next)
    {
        if (f->vertices)
        {
            void** it = f->vertices->entries;
            while (Vertex* v = static_cast<Vertex*>(*it))
            {
                ++it;
                if (v->flags & 0x18000000)
                    continue;
                if (neighbors && v->neighbors)
                {
                    void** next = v->neighbors->entries;
                    while (Facet* n = static_cast<Facet*>(*next))
                    {
                        ++next;
                        if (!(n->flags & 0x400))
                        {
                            Remove(v->neighbors, f);
                            goto next_vertex;
                        }
                    }
                }
                Delete(v, f);
            next_vertex:;
            }
        }
    }
}
}

// @decomp va=0x14057db10 symbol=qh_updatevertices status=cleaned name=qh_updatevertices subsys=physics
extern "C" DECOMP_NOINLINE void qh_updatevertices()
{
    if (qh_IStracing >= 3)
        qh_fprintf(qh_ferr, "qh_updatevertices: delete interior vertices and update vertex->neighbors\n");
    if (qh_vertexneighbors_14D411164)
    {
        for (Vertex* v = qh_newvertex_14D411520; v && v->next; v = v->next)
        {
            if (v->neighbors)
            {
                void** it = v->neighbors->entries;
                while (Facet* f = static_cast<Facet*>(*it))
                {
                    ++it;
                    if (f->flags & 0x400)
                        it[-1] = nullptr;
                }
            }
            Compact_140583D10(v->neighbors);
        }
        for (Facet* f = qh_newfacet_14D4114E0; f && f->next; f = f->next)
        {
            if (f->vertices)
            {
                void** it = f->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*it))
                {
                    ++it;
                    Append(v->neighbors, f);
                }
            }
        }
        Update<true>();
    }
    else
        Update<false>();
}
