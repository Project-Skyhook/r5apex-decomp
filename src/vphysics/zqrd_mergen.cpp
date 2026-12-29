// Qhull: merges neighbor lists of two facets and updates reciprocal references.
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

// @decomp va=0x140578410 symbol=qh_mergeneighbors status=cleaned name=qh_mergeneighbors subsys=physics
extern "C" DECOMP_NOINLINE void qh_mergeneighbors(Facet* a, Facet* b)
{
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_mergeneighbors: merge neighbors of f%d and f%d\n", a->id, b->id);
    ++qh_visit_id;
    if (b->neighbors)
    {
        void** it = b->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            n->visit = qh_visit_id;
        }
    }
    if (a->neighbors)
    {
        void** it = a->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (n->visit == qh_visit_id)
            {
                if (n->flags & 0x1000)
                    qh_makeridges(n);
                if (n->neighbors->entries[0] != a)
                    Remove(n->neighbors, a);
                else
                {
                    Remove(n->neighbors, b);
                    Replace(n->neighbors, a, b);
                }
            }
            else if (n != b)
            {
                Append(b->neighbors, n);
                Replace(n->neighbors, a, b);
            }
        }
    }
    Remove(a->neighbors, b);
    Remove(b->neighbors, a);
}
