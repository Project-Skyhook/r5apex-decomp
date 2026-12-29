// Qhull: checks whether a facet shares no ridges with a neighbor and drops the neighbor link.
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
extern "C" unsigned qh_visit_id;
extern "C" int qh_hull_dim, qhmem_cntquick;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void* qh_memalloc(int);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* qh_degen_14D4115E0;
extern "C" void Insert_140583AB0(Set**, int, void*);
extern "C" void Append_140583BA0(Set**, void*);
struct Merge
{
    double angle;
    Facet* first;
    Facet* second;
    int type;
};
__forceinline Merge* MakeMerge(Facet* a, Facet* b, int type)
{
    __int64 index = qhmem_indextable[sizeof(Merge)];
    void** table = qhmem_freelists;
    Merge* m = static_cast<Merge*>(table[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))]);
    if (m)
    {
        ++qhmem_cntquick;
        table[index] = *static_cast<void**>(table[index]);
    }
    else
        m = static_cast<Merge*>(qh_memalloc(sizeof(Merge)));
    m->first = a;
    m->second = b;
    m->type = type;
    return m;
}

__forceinline Merge* Last(Set* set)
{
    if (!set)
        return nullptr;
    int size = *reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!size)
        return static_cast<Merge*>(set->entries[set->capacity - 1]);
    if (size > 1)
        return static_cast<Merge*>(set->entries[size - 2]);
    return nullptr;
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


extern "C" int qh_furthest_14D411554, qh_removed_14D411930, qh_degenerate_14D411928, qh_angle_14D410AE4;

template<bool direct>
__forceinline void TestFacet(Facet* f)
{
    if (SetSize_1405845C0(f->neighbors) < qh_hull_dim)
    {
        ++qh_degenerate_14D411928;
        if (!(f->flags & 0x60000000))
        {
            Merge* m = MakeMerge(f, f, 6);
            if (qh_angle_14D410AE4)
                m->angle = 5.0;
            f->flags |= 0x20000000;
            Merge* last = Last(qh_degen_14D4115E0);
            if (last && last->type != 6)
                Insert_140583AB0(&qh_degen_14D4115E0, 0, m);
            else if (direct)
                Append(qh_degen_14D4115E0, m);
            else
                Append_140583BA0(&qh_degen_14D4115E0, m);
        }
        if (qh_IStracing >= 2)
            qh_fprintf(qh_ferr, "qh_maydropneighbors: f%d is degenerate.\n", f->id);
    }
}
}

// @decomp va=0x140575d90 symbol=qh_maydropneighbor status=cleaned name=qh_maydropneighbor subsys=physics
extern "C" DECOMP_NOINLINE void qh_maydropneighbor(Facet* f)
{
    ++qh_visit_id;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_maydropneighbor: test f%d for no ridges to a neighbor\n", f->id);
    if (f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            r->top->visit = qh_visit_id;
            r->bottom->visit = qh_visit_id;
        }
    }
    if (f->neighbors)
    {
        void** it = f->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (n->visit != qh_visit_id)
            {
                if (qh_IStracing)
                    qh_fprintf(qh_ferr, "qh_maydropneighbor: facets f%d and f%d are no longer neighbors during p%d\n",
                               f->id, n->id, qh_furthest_14D411554);
                ++qh_removed_14D411930;
                Remove(f->neighbors, n);
                --it;
                Remove(n->neighbors, f);
                TestFacet<false>(n);
            }
        }
    }
    TestFacet<true>(f);
}
