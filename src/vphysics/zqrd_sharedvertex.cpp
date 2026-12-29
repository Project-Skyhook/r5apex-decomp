// Qhull: resolves a pinched vertex shared between two facets by renaming where valid.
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
    byte pad[8];
    double* point;
    Set* neighbors;
    unsigned visit;
    unsigned flags;
};
extern "C" Set* SetTemp_140584640(int);
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int PointId_14057D980(void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack;
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void qh_memfree(void*, int);

static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, SetSize_1405845C0(set), SetSize_1405845C0(qhmem_tempstack) + 1, last, SetSize_1405845C0(last));
        QHullError_140588280(5, nullptr, nullptr);
    }
    int bytes = set->capacity * 8 + 16;
    if (bytes <= qhmem_LASTsize)
    {
        ++qhmem_cntquickfree;
        void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
        *reinterpret_cast<void**>(set) = *slot;
        *slot = set;
    }
    else
        qh_memfree(set, bytes);
}
__forceinline void Remove(Set* set, Vertex* vertex)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != vertex && *it)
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

extern "C" int qh_hull_dim, qh_setsize_14D4114C0, qh_IStracing, qh_shared_14D4119E0;
extern "C" unsigned qh_visit_id;
extern "C" void* qh_ferr;
extern "C" Set* SetTemp_140584640(int);
extern "C" void PrintError_140588570(const char*, void*, void*, void*, void*);
extern "C" __declspec(noalias) void VertexRidges_14057B670(Vertex*, Facet*, Set**);
extern "C" Set* Intersect_140583890(Set*, Set*);
extern "C" Vertex* FindNew_140573E30(Vertex*, Set*, Set*);
extern "C" void RenameVertex_14057A7E0(Vertex*, Vertex*, Set*, Facet*, Facet*);
}

// @decomp va=0x14057a140 symbol=qh_rename_sharedvertex status=cleaned name=qh_rename_sharedvertex subsys=physics
extern "C" DECOMP_NOINLINE Vertex* qh_rename_sharedvertex(Vertex* v, Facet* f)
{
    Facet* other = nullptr;
    if (SetSize_1405845C0(v->neighbors) == 2)
    {
        other = static_cast<Facet*>(v->neighbors->entries[0]);
        if (other == f)
            other = static_cast<Facet*>(v->neighbors->entries[1]);
    }
    else
    {
        if (qh_hull_dim == 3)
            return nullptr;
        ++qh_visit_id;
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* n = static_cast<Facet*>(*it))
            {
                ++it;
                n->visit = qh_visit_id;
            }
        }
        if (v->neighbors)
        {
            void** it = v->neighbors->entries;
            while (Facet* n = static_cast<Facet*>(*it))
            {
                ++it;
                if (n->visit == qh_visit_id)
                {
                    if (other)
                        return nullptr;
                    other = n;
                }
            }
        }
        if (!other)
        {
            QHullPrint_14058a1c0("qhull internal error (qh_rename_sharedvertex): v%d's neighbors not in f%d\n", v->flags & 0xffffff, f->id);
            PrintError_140588570("ERRONEOUS", f, nullptr, nullptr, v);
            QHullError_140588280(5, nullptr, nullptr);
        }
    }
    Set* ridges = SetTemp_140584640(qh_setsize_14D4114C0);
    other->visit = ++qh_visit_id;
    if (f->ridges)
        VertexRidges_14057B670(v, f, &ridges);
    else
        f->visit = qh_visit_id - 1;
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_rename_sharedvertex: p%d (v%d) is shared by f%d (%d ridges) and f%d\n",
                   PointId_14057D980(v->point), v->flags & 0xffffff, f->id, SetSize_1405845C0(ridges), other->id);
    ++qh_shared_14D4119E0;
    Set* vertices = Intersect_140583890(f->vertices, other->vertices);
    Remove(vertices, v);
    PushTemp_140584840(vertices);
    Vertex* replacement = FindNew_140573E30(v, vertices, ridges);
    if (replacement)
        RenameVertex_14057A7E0(v, replacement, ridges, f, other);
    if (vertices)
        FreeTemp(vertices);
    if (ridges)
        FreeTemp(ridges);
    return replacement;
}
