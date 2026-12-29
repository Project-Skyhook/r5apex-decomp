// Qhull: constructs ridge structures between a facet and its neighbors.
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
__forceinline bool Remove(Set* set, Facet* ridge)
{
    if (!set)
        return false;
    void** it = set->entries;
    while (*it != ridge && *it)
        ++it;
    if (!*it)
        return false;
    int* size = reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!(*size)--)
        *size = set->capacity;
    void** last = set->entries + *size - 1;
    *it = *last;
    *last = nullptr;
    return true;
}

extern "C" int qh_hull_dim;
extern "C" int SetSize_1405845C0(Set*);
extern "C" Ridge* NewRidge_14057D8B0();
extern "C" Set* DeleteNth_140584280(Set*, int, int, int);
}

// @decomp va=0x140575840 symbol=qh_makeridges status=cleaned name=qh_makeridges subsys=physics
extern "C" DECOMP_NOINLINE void qh_makeridges(Facet* f)
{
    Facet* const duplicate = reinterpret_cast<Facet*>(2);
    int hasDuplicate = 0;
    if (!(f->flags & 0x1000))
        return;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_makeridges: make ridges for f%d\n", f->id);
    f->flags &= ~0x1000;
    if (f->neighbors)
    {
        void** it = f->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (n == duplicate)
                hasDuplicate = 1;
            else
                n->flags &= ~0x2000;
        }
    }
    if (f->ridges)
    {
        void** it = f->ridges->entries;
        while (Ridge* r = static_cast<Ridge*>(*it))
        {
            ++it;
            Facet* n = r->top == f ? r->bottom : r->top;
            n->flags |= 0x2000;
        }
    }
    if (f->neighbors)
    {
        Facet* n = static_cast<Facet*>(f->neighbors->entries[0]);
        int count = SetSize_1405845C0(f->neighbors);
        for (int i = 0; i < count; n = static_cast<Facet*>(f->neighbors->entries[++i]))
        {
            if (n == duplicate || (n->flags & 0x2000))
                continue;
            Ridge* r = NewRidge_14057D8B0();
            r->vertices = DeleteNth_140584280(f->vertices, qh_hull_dim, i, 0);
            int top = ((f->flags >> 11) ^ i) & 1;
            if (top)
            {
                r->top = f;
                r->bottom = n;
            }
            else
            {
                r->top = n;
                r->bottom = f;
            }
            Append(f->ridges, r);
            Append(n->ridges, r);
        }
    }
    if (hasDuplicate)
        while (Remove(f->neighbors, duplicate))
        {
        }
}
