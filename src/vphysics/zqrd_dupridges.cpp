// Qhull: identifies facets with duplicate ridges and queues them for merging.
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
    union { unsigned flags; struct { unsigned unused:21, duplicate:1, merged:1; }; };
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


extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
extern "C" int qhmem_cntquick;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void* qh_memalloc(int);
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

extern "C" Set* qh_merge_14D4115D8;
extern "C" void qh_makeridges(Facet*);

__forceinline bool HasNeighbor(Facet* n, Facet* f)
{
    if (n->neighbors)
    {
        void** it = reinterpret_cast<Set*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<__int64>(n->neighbors))))->entries;
        while (Facet* other = static_cast<Facet*>(*it))
        {
            ++it;
            if (other == f)
                return true;
        }
    }
    return false;
}
}

// @decomp va=0x140575ad0 symbol=qh_mark_dupridges status=cleaned name=qh_mark_dupridges subsys=physics
extern "C" DECOMP_NOINLINE void qh_mark_dupridges(Facet* list)
{
    int count = 0;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_mark_dupridges: identify duplicate ridges\n");
    if (!list)
        return;
    for (Facet* f = list; f && f->next; f = f->next)
    {
        if ((f->flags & 0x100000) && f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* n = static_cast<Facet*>(*it))
            {
                ++it;
                if (n == reinterpret_cast<Facet*>(2))
                    f->flags |= 0x200000;
                else if ((n->flags & 0x100000) && !HasNeighbor(n, f))
                {
                    if (!(f->flags & 0x40000000))
                        Append(qh_merge_14D4115D8, MakeMerge(f, n, 5));
                    f->flags |= 0x600000;
                    ++count;
                }
            }
        }
    }
    if (!count)
        return;
    for (Facet* f = list; f && f->next; f = f->next)
        if (f->duplicate && !f->merged)
            qh_makeridges(f);
    if (qh_merge_14D4115D8)
    {
        void** it = qh_merge_14D4115D8->entries;
        while (Merge* m = static_cast<Merge*>(*it))
        {
            ++it;
            if (m->type == 5)
            {
                Append(m->second->neighbors, m->first);
                qh_makeridges(m->first);
            }
        }
    }
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_mark_dupridges: found %d duplicated ridges\n", count);
}
