// Qhull: removes redundant and shared vertices across newly created facets.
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
extern "C" int qh_IStracing, qh_hull_dim, qh_merge_14D410B98;
extern "C" void* qh_ferr;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" Vertex* qh_newvertex_14D411520;
extern "C" int MergeDegenerate_140576190();
extern "C" int qh_remove_extravertices(Facet*);
extern "C" Vertex* qh_rename_sharedvertex(Vertex*, Facet*);
extern "C" Set* Intersections_1405797F0(Vertex*);
extern "C" Set* VertexRidges_14057B550(Vertex*);
extern "C" Vertex* FindNew_140573E30(Vertex*, Set*, Set*);
extern "C" void qh_renamevertex(Vertex*, Vertex*, Set*, Facet*, Facet*);

__forceinline Vertex* Redundant(Vertex* v)
{
    if (qh_hull_dim < 4)
        return nullptr;
    if (qh_IStracing >= 3)
        qh_fprintf(qh_ferr, "qh_redundant_vertex: check if v%d can be renamed\n", v->flags & 0xffffff);
    Set* vertices = Intersections_1405797F0(v);
    if (!vertices)
        return nullptr;
    Set* ridges = VertexRidges_14057B550(v);
    Vertex* replacement = FindNew_140573E30(v, vertices, ridges);
    if (replacement)
        qh_renamevertex(v, replacement, ridges, nullptr, nullptr);
    if (ridges)
        FreeTemp(ridges);
    FreeTemp(vertices);
    return replacement;
}
}

// @decomp va=0x140579ac0 symbol=qh_reducevertices status=cleaned name=qh_reducevertices subsys=physics
extern "C" DECOMP_NOINLINE int qh_reducevertices()
{
    int shared = 0, redundant = 0;
    if (qh_hull_dim == 2)
        return 0;
    int degenerate = 0;
    if (MergeDegenerate_140576190())
        degenerate = 1;
restart:
    for (Facet* f = qh_newfacet_14D4114E0; f && f->next; f = f->next)
    {
        if (f->flags & 0x10000000)
        {
            if (!qh_merge_14D410B98)
                f->flags &= ~0x10000000;
            qh_remove_extravertices(f);
        }
    }
    if (!qh_merge_14D410B98)
        return 0;
    for (Facet* f = qh_newfacet_14D4114E0; f && f->next; f = f->next)
    {
        if (f->flags & 0x10000000)
        {
            f->flags &= ~0x10000000;
            if (f->vertices)
            {
                void** it = f->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*it))
                {
                    ++it;
                    if ((v->flags & 0x4000000) && qh_rename_sharedvertex(v, f))
                    {
                        ++shared;
                        --it;
                    }
                }
            }
        }
    }
    for (Vertex* v = qh_newvertex_14D411520; v && v->next; v = v->next)
    {
        if ((v->flags & 0x4000000) && !(_mm_cvtsi128_si32(_mm_cvtsi32_si128(v->flags)) & 0x8000000))
        {
            v->flags &= ~0x4000000;
            if (Redundant(v))
            {
                ++redundant;
                if (MergeDegenerate_140576190())
                {
                    degenerate = 1;
                    goto restart;
                }
            }
        }
    }
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_reducevertices: renamed %d shared vertices and %d redundant vertices. Degen? %d\n",
                   shared, redundant, degenerate);
    return degenerate;
}
