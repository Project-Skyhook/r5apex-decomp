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
    byte pad[0x20];
    Facet* cycle;
    byte pad2[0x10];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    unsigned visit;
    int id;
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


extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void* qhmem_ferr_14D4116D0;
extern "C" void PrintSet_140584480(void*, const char*, Set*);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" __declspec(noreturn) void CycleError_140581430();
extern "C" void Compact_140583D10(Set*);
extern "C" void qh_makeridges(Facet*);

__forceinline void Replace(Set* set, Facet* old, Facet* replacement)
{
    void** it = set->entries;
    while (*it != old && *it)
        ++it;
    if (!*it)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_setreplace): elem %p not found in set\n", old);
        PrintSet_140584480(qhmem_ferr_14D4116D0, "", set);
        QHullError_140588280(5, nullptr, nullptr);
    }
    *it = replacement;
}
}

// @decomp va=0x140576e10 symbol=CycleNeighbors_140576E10 status=cleaned name=qh_mergecycle_neighbors subsys=physics
extern "C" DECOMP_NOINLINE void CycleNeighbors_140576E10(Facet* cycle, Facet* horizon)
{
    int deleted = 0, added = 0;
    unsigned visit = ++qh_visit_id;
    for (Facet* f = cycle->cycle; f; f = f->cycle)
    {
        if (f->visit == visit || (f->flags & 0x400))
            CycleError_140581430();
        f->visit = visit;
        if (f == cycle)
            break;
    }
    horizon->visit = ++qh_visit_id;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_mergecycle_neighbors: delete shared neighbors from newfacet\n");
    if (horizon->neighbors)
    {
        void** it = horizon->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (n->visit == visit)
            {
                it[-1] = nullptr;
                ++deleted;
            }
            else
                n->visit = qh_visit_id;
        }
    }
    Compact_140583D10(horizon->neighbors);
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_mergecycle_neighbors: update neighbors\n");
    for (Facet* f = cycle->cycle; f; f = f->cycle)
    {
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* n = static_cast<Facet*>(*it))
            {
                ++it;
                if (n->visit == visit)
                    continue;
                if (n->flags & 0x1000)
                {
                    if (n->visit != qh_visit_id)
                    {
                        Append(horizon->neighbors, n);
                        Replace(n->neighbors, f, horizon);
                        ++added;
                        n->visit = qh_visit_id;
                        if (n->ridges)
                        {
                            void** edge = n->ridges->entries;
                            while (Ridge* r = static_cast<Ridge*>(*edge))
                            {
                                ++edge;
                                if (r->top == f)
                                {
                                    r->top = horizon;
                                    break;
                                }
                                if (r->bottom == f)
                                {
                                    r->bottom = horizon;
                                    break;
                                }
                            }
                        }
                    }
                    else
                    {
                        qh_makeridges(n);
                        Remove(n->neighbors, f);
                    }
                }
                else
                {
                    Remove(n->neighbors, f);
                    if (n->visit != qh_visit_id)
                    {
                        Append(n->neighbors, horizon);
                        Append(horizon->neighbors, n);
                        ++added;
                        n->visit = qh_visit_id;
                    }
                }
            }
        }
        if (f == cycle)
            break;
    }
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_mergecycle_neighbors: deleted %d neighbors and added %d\n", deleted, added);
}
