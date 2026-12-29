// Physics (QHull): qh_createsimplex — initializes the starting simplex facets from seed vertices.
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
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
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
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, Facet* facet)
{
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = facet;
    ++*size;
    slot[1] = nullptr;
}


extern "C" int qh_hull_dim, qh_IStracing;
struct Counts { int facets, vertices; };
extern "C" Counts qh_counts_14D411528;
extern "C" void* qh_ferr;
extern "C" void* qhmem_ferr;
extern "C" Facet *qh_facet_list, *qh_facet_tail, *qh_newfacet_list;
extern "C" Vertex *qh_vertex_list, *qh_vertex_tail, *qh_newvertex_list;
extern "C" Facet* NewFacet_14057D7C0();
extern "C" Vertex* NewVertex_1405831A0(void*);
extern "C" void AppendFacet_14057B770(Facet*);
extern "C" void AppendVertex_14057B7F0(Vertex*);
extern "C" Set* DeleteNth_140584280(Set*, int, int, int);
extern "C" void PrintSet_140584480(void*, const char*, Set*);

__forceinline void Truncate(Set* set, int size)
{
    if (size < 0 || size > set->capacity)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_settruncate): size %d out of bounds for set:\n", size);
        PrintSet_140584480(qhmem_ferr, "", set);
        QHullError_140588280(5, nullptr, nullptr);
    }
    *reinterpret_cast<int*>(&set->entries[set->capacity]) = size + 1;
    set->entries[size] = nullptr;
}
}

// @decomp va=0x140580150 symbol=qh_createsimplex status=cleaned name=qh_createsimplex subsys=physics
extern "C" DECOMP_NOINLINE void qh_createsimplex(Set* vertices)
{
    int top = 1;
    Set* facets = SetTemp_140584640(qh_hull_dim + 1);
    qh_facet_list = qh_newfacet_list = qh_facet_tail = NewFacet_14057D7C0();
    qh_counts_14D411528.facets = qh_counts_14D411528.vertices = 0;
    qh_vertex_list = qh_newvertex_list = qh_vertex_tail = NewVertex_1405831A0(nullptr);
    if (vertices)
    {
        void** it = vertices->entries;
        Vertex* vertex = static_cast<Vertex*>(*it);
        int size = SetSize_1405845C0(vertices);
        for (int i = 0; i < size; ++i, vertex = static_cast<Vertex*>(*++it))
        {
            Facet* f = NewFacet_14057D7C0();
            f->vertices = DeleteNth_140584280(vertices, size, i, 0);
            f->flags &= ~0x800;
            f->flags |= (top & 1) << 11;
            AppendFacet_14057B770(f);
            f->flags |= 0x200;
            AppendVertex_14057B7F0(vertex);
            Append(facets, f);
            top ^= 1;
        }
    }

    for (Facet* f = qh_newfacet_list; f && f->next; f = f->next)
    {
        int count = 0;
        for (Facet* other = qh_newfacet_list; other && other->next; other = other->next)
            if (other != f)
                f->neighbors->entries[count++] = other;
        Truncate(f->neighbors, qh_hull_dim);
    }
    if (facets)
        FreeTemp(facets);
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_createsimplex: created simplex\n");
}
