// Qhull: deletes shared ridges and transfers remaining ridges from source to destination facet.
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
    byte pad[24];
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
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);

__forceinline void Remove(Set* set, Ridge* ridge)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != ridge && *it)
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

__forceinline void DeleteRidge(Ridge* ridge)
{
    if (ridge->vertices)
    {
        void** it = ridge->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            v->flags |= 0x4000000;
        }
    }
    Remove(ridge->top->ridges, ridge);
    Remove(ridge->bottom->ridges, ridge);
    if (ridge->vertices)
    {
        int bytes = ridge->vertices->capacity * 8 + 16;
        if (bytes <= qhmem_LASTsize)
        {
            ++qhmem_cntquickfree;
            void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
            *reinterpret_cast<void**>(ridge->vertices) = *slot;
            *slot = ridge->vertices;
        }
        else
            qh_memfree(ridge->vertices, bytes);
        ridge->vertices = nullptr;
    }
    ++qhmem_cntquickfree;
    void** slot = &qhmem_freelists[qhmem_indextable[sizeof(Ridge)]];
    *reinterpret_cast<void**>(ridge) = *slot;
    *slot = ridge;
}
}

// @decomp va=0x140578790 symbol=qh_mergeridges status=cleaned name=qh_mergeridges subsys=physics
extern "C" DECOMP_NOINLINE void qh_mergeridges(Facet* src, Facet* dest)
{
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_mergeridges: merge ridges of f%d and f%d\n", src->id, dest->id);
    if (dest->ridges)
    {
        void** it = dest->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            if (r->top == src || r->bottom == src)
            {
                DeleteRidge(r);
                --it;
            }
        }
    }
    if (src->ridges)
    {
        void** it = src->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            if (r->top == src)
                r->top = dest;
            else
                r->bottom = dest;
            Append(dest->ridges, r);
        }
    }
}
