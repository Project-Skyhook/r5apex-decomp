// Physics (QHull): prints boundary vertices for facets in a hull set.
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
    byte pad[0x70];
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

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" Set* FacetVertices_140568ED0(Facet*, Set*, int);
extern "C" void VertexNeighbors_140583970();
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
}

// @decomp va=0x14056ca00 symbol=PrintBoundaryVertices_14056CA00 status=cleaned name=PrintBoundaryVertices subsys=physics
extern "C" DECOMP_NOINLINE void PrintBoundaryVertices_14056CA00(void* fp, Facet* list, Set* facets, int all)
{
    int count = 0;
    Set* vertices = FacetVertices_140568ED0(list, facets, all);
    VertexNeighbors_140583970();
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            int lower = 0, upper = 0;
            if (v->neighbors)
            {
                void** neighbor = v->neighbors->entries;
                while (Facet* f = static_cast<Facet*>(*neighbor))
                {
                    ++neighbor;
                    if (f->flags & 0x10000)
                        upper = 1;
                    else
                        lower = 1;
                }
            }
            if (upper && lower)
            {
                v->flags |= 0x1000000;
                ++count;
            }
            else
                v->flags &= ~0x1000000;
        }
    }
    qh_fprintf(fp, "%d\n", count);
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v->flags & 0x1000000)
                qh_fprintf(fp, "%d\n", PointId_14057D980(v->point));
        }
        FreeTemp(vertices);
    }
}
