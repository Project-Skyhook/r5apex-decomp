// Qhull: updates vertex neighbor sets when merging a facet cycle into a horizon facet.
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
    Facet* samecycle;
    byte pad28[0x10];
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
extern "C" void QHullError_140588280(int, void*, void*);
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
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* facet)
{
    if (!facet)
        return;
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

__forceinline void RemoveSorted(Set* set, Vertex* vertex)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != vertex && *it)
        ++it;
    if (!*it)
        return;
    void** next = it + 1;
    while ((*it++ = *next++) != nullptr)
    {
    }
    int* size = reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (!(*size)--)
        *size = set->capacity;
}

extern "C" unsigned qh_visit_id, qh_vertex_visit_14D4115CC;
extern "C" int qh_IStracing, qh_setsize_14D4114C0, qh_deleted_14D411840;
extern "C" void* qh_ferr;
extern "C" Set* qh_del_vertices;
extern "C" void Compact_140583D10(Set*);

__forceinline Set* BaseVertices(Facet* cycle)
{
    Set* vertices = SetTemp_140584640(qh_setsize_14D4114C0);
    Vertex* apex = static_cast<Vertex*>(cycle->vertices->entries[0]);
    apex->visit = ++qh_vertex_visit_14D4115CC;
    for (Facet* f = cycle->samecycle; f; f = f->samecycle)
    {
        if (!(f->flags & 0x200000) && f->vertices)
        {
            void** it = f->vertices->entries;
            while (Vertex* v = static_cast<Vertex*>(*it))
            {
                ++it;
                if (v->visit != qh_vertex_visit_14D4115CC)
                {
                    Append(vertices, v);
                    v->visit = qh_vertex_visit_14D4115CC;
                    v->flags &= ~0x1000000;
                }
            }
        }
        if (f == cycle)
            break;
    }
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_basevertices: found %d vertices\n", SetSize_1405845C0(vertices));
    return vertices;
}
}

// @decomp va=0x140577700 symbol=qh_mergecycle_vneighbors status=cleaned name=qh_mergecycle_vneighbors subsys=physics
extern "C" DECOMP_NOINLINE void qh_mergecycle_vneighbors(Facet* cycle, Facet* merged)
{
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_mergecycle_vneighbors: update vertex neighbors for newfacet\n");
    unsigned visit = qh_visit_id - 1;
    merged->visit = visit;
    Set* vertices = BaseVertices(cycle);
    Append(vertices, cycle->vertices->entries[0]);
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            v->flags |= 0x4000000;
            if (v->neighbors)
            {
                void** neighbors = v->neighbors->entries;
                while (Facet* n = static_cast<Facet*>(*neighbors))
                {
                    ++neighbors;
                    if (n->visit == visit)
                        neighbors[-1] = nullptr;
                }
            }
            Compact_140583D10(v->neighbors);
            Append(v->neighbors, merged);
            if (!v->neighbors->entries[1])
            {
                ++qh_deleted_14D411840;
                if (qh_IStracing >= 2)
                    qh_fprintf(qh_ferr, "qh_mergecycle_vneighbors: deleted v%d when merging cycle f%d into f%d\n",
                               v->flags & 0xffffff, cycle->id, merged->id);
                RemoveSorted(merged->vertices, v);
                v->flags |= 0x8000000;
                Append(qh_del_vertices, v);
            }
        }
        FreeTemp(vertices);
    }
    if (qh_IStracing >= 3)
        qh_fprintf(qh_ferr, "qh_mergecycle_vneighbors: merged vertices from cycle f%d into f%d\n", cycle->id, merged->id);
}
