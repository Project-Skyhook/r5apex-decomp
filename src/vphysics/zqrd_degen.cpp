// Qhull: tests a facet for containment or degeneracy and queues a merge when needed.
#include <intrin.h>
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
extern "C" unsigned qh_vertex_visit_14D4115CC;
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

__forceinline bool Contains(Facet* outer, Facet* inner)
{
    ++qh_vertex_visit_14D4115CC;
    if (outer->vertices)
    {
        void** it = outer->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            v->visit = qh_vertex_visit_14D4115CC;
        }
    }
    if (inner->vertices)
    {
        void** it = inner->vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v->visit != qh_vertex_visit_14D4115CC)
                return false;
        }
    }
    return true;
}
}

// @decomp va=0x140573720 symbol=qh_degen_redundant_facet status=cleaned name=qh_degen_redundant_facet subsys=physics
extern "C" DECOMP_NOINLINE void qh_degen_redundant_facet(Facet* f)
{
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_degen_redundant_facet: test facet f%d for degen/redundant\n", f->id);
    if (f->neighbors)
    {
        void** it = f->neighbors->entries;
        while (Facet* n = static_cast<Facet*>(*it))
        {
            ++it;
            if (Contains(n, f))
            {
                if (!(f->flags & 0x40000000))
                {
                    Merge* m = MakeMerge(f, n, 7);
                    f->flags |= 0x40000000;
                    Append(qh_degen_14D4115E0, m);
                }
                if (qh_IStracing >= 2)
                    qh_fprintf(qh_ferr, "qh_degen_redundant_facet: f%d is contained in f%d.  merge\n", f->id, reinterpret_cast<Facet*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<__int64>(n))))->id);
                return;
            }
        }
    }
    if (SetSize_1405845C0(f->neighbors) < qh_hull_dim)
    {
        if (!(f->flags & 0x60000000))
        {
            Merge* m = MakeMerge(f, f, 6);
            f->flags |= 0x20000000;
            Merge* last = Last(qh_degen_14D4115E0);
            if (last && last->type != 6)
                Insert_140583AB0(&qh_degen_14D4115E0, 0, m);
            else
                Append_140583BA0(&qh_degen_14D4115E0, m);
        }
        if (qh_IStracing >= 2)
            qh_fprintf(qh_ferr, "qh_degen_redundant_neighbors: f%d is degenerate.\n", f->id);
    }
}
