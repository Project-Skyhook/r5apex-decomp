// Qhull: removes extra vertices from a facet once they have lost all incident ridges.
#include <intrin.h>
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
    byte pad[16];
    Set* neighbors;
    unsigned visit;
    unsigned flags;
};
extern "C" Set* SetTemp_140584640(int);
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
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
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

extern "C" int SetSize_1405845C0(Set*);
extern "C" int qh_extra_14D411BD0, qh_deleted_14D411BD8;
extern "C" Set* qh_del_vertices;

__forceinline void RemoveSorted(Set* set, Vertex* vertex)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != vertex && *it)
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
}

// @decomp va=0x140579e80 symbol=qh_remove_extravertices status=cleaned name=qh_remove_extravertices subsys=physics
extern "C" DECOMP_NOINLINE int qh_remove_extravertices(Facet* f)
{
    int changed = 0;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_remove_extravertices: test f%d for extra vertices\n", f->id);
    if (f->vertices)
    {
        void** it = f->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            v->flags &= ~0x1000000;
        }
    }
    if (f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            if (r->vertices)
            {
                void** vertex = r->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*vertex))
                {
                    ++vertex;
                    v->flags |= 0x1000000;
                }
            }
        }
    }
    if (f->vertices)
    {
        void** it = f->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v->flags & 0x1000000)
                continue;
            ++qh_extra_14D411BD0;
            changed = 1;
            RemoveSorted(f->vertices, v);
            Remove(v->neighbors, f);
            if (!SetSize_1405845C0(v->neighbors))
            {
                v->flags |= 0x8000000;
                Append(qh_del_vertices, v);
                ++qh_deleted_14D411BD8;
                if (qh_IStracing >= 2)
                    qh_fprintf(qh_ferr, "qh_remove_extravertices: v%d deleted because it's lost all ridges\n", v->flags & 0xffffff);
            }
            else if (qh_IStracing >= 3)
                qh_fprintf(qh_ferr, "qh_remove_extravertices: v%d removed from f%d because it's lost all ridges\n", v->flags & 0xffffff, f->id);
            --it;
        }
    }
    return changed;
}
