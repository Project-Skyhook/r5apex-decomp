#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{
template<class T>
static FORCEINLINE T* Address(T* pointer)
{
    u64 address;
    _addcarry_u64(0, u64(pointer), 0, &address);
    return reinterpret_cast<T*>(address);
}

struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Facet
{
    byte pad[0x40];
    Set* vertices;
    byte pad48[0x28];
    unsigned flags;
};
struct Vertex
{
    byte pad[0x10];
    void* point;
    Set* neighbors;
    int visit;
    unsigned flags;
};

extern "C" void qh_fprintf_1401DBCB0(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack_14D4116C8;
extern "C" int qhmem_LASTsize_14D411690, qhmem_cntquickfree_14D4116EC;
extern "C" int* qhmem_indextable_14D4116A8;
extern "C" void** qhmem_freelists_14D411698;
extern "C" void qh_memfree(void*, int);

static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, SetSize_1405845C0(set), SetSize_1405845C0(qhmem_tempstack_14D4116C8) + 1, last, SetSize_1405845C0(last));
        QHullError_140588280(5, nullptr, nullptr);
    }
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize_14D411690)
    {
        ++qhmem_cntquickfree_14D4116EC;
        void** slot = &qhmem_freelists_14D411698[qhmem_indextable_14D4116A8[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
}

extern "C" Set* NewSet_1405841B0(int);
extern "C" Set* Intersect_140583890(Set*, Set*);
extern "C" void RemoveVertex_140583F90(Set*, Vertex*);
extern "C" void FreeTemp_1405846E0(Set**);
extern "C" int qh_intersections_14D4119E0, qh_empty_14D4119D0, qh_IStracing_14D410B54;
extern "C" void* qh_ferr_14D4114A8;

// @decomp va=0x1405797f0 symbol=qh_neighbor_intersections status=cleaned name=qh_neighbor_intersections subsys=physics
extern "C" DECOMP_NOINLINE Set* qh_neighbor_intersections(Vertex* v)
{
    if (v->neighbors)
    {
        void** it = v->neighbors->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (f->flags & 0x1000)
                return nullptr;
        }
    }
    Facet* a = static_cast<Facet*>(v->neighbors->entries[0]);
    Facet* b = static_cast<Facet*>(v->neighbors->entries[1]);
    ++qh_intersections_14D4119E0;
    if (!a)
        return nullptr;
    Set* vertices;
    if (!b)
    {
        Set* src = a->vertices;
        int length = *reinterpret_cast<int*>(&src->entries[src->capacity]);
        int n = length ? length - 1 : src->capacity;
        vertices = NewSet_1405841B0(n);
        *reinterpret_cast<int*>(&vertices->entries[vertices->capacity]) = n + 1;
        memcpy(vertices->entries, src->entries, (n + 1) * sizeof(void*));
    }
    else
        vertices = Intersect_140583890(a->vertices, b->vertices);
    PushTemp_140584840(vertices);
    RemoveVertex_140583F90(vertices, v);
    if (v->neighbors)
    {
        Facet* f = static_cast<Facet*>(v->neighbors->entries[0]);
        int size = SetSize_1405845C0(v->neighbors);
        for (int i = 0; i < size; f = static_cast<Facet*>(v->neighbors->entries[++i]))
        {
            if (i < 2)
                continue;
            ++qh_intersections_14D4119E0;
            Set* common = Intersect_140583890(vertices, f->vertices);
            if (vertices)
                FreeTemp(Address(vertices));
            vertices = common;
            Set* current = vertices;
            PushTemp_140584840(vertices);
            if (!vertices->entries[0])
            {
                ++qh_empty_14D4119D0;
                FreeTemp_1405846E0(&current);
                return nullptr;
            }
        }
    }
    if (qh_IStracing_14D410B54 >= 3)
        qh_fprintf_1401DBCB0(qh_ferr_14D4114A8, "qh_neighbor_intersections: %d vertices in neighbor intersection of v%d\n", SetSize_1405845C0(vertices), v->flags & 0xffffff);
    return vertices;
}
