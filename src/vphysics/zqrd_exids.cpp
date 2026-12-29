#include <string.h>
// @decomp-ltcg
// Physics (QHull): prints extreme point indices in input order.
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
extern "C" Set* SetTemp_140584640(int);
extern "C" Set* qh_other_14D4115F0;
extern "C" int qh_num_points;

static DECOMP_NOINLINE void SetZero_1405848F0(Set* set, int first, int total)
{
    memset(set->entries + first, 0, (total + 1 - first) * sizeof(void*));
    if (total < set->capacity)
        *reinterpret_cast<int*>(&set->entries[set->capacity]) = total + 1;
}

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

// @decomp va=0x14056c4f0 symbol=PrintExtremeIds_14056C4F0 status=cleaned name=PrintExtremeIds subsys=physics
extern "C" DECOMP_NOINLINE void PrintExtremeIds_14056C4F0(void* fp, Facet* list, Set* facets, int all)
{
    int count = 0;
    int total = qh_num_points + SetSize_1405845C0(qh_other_14D4115F0);
    Set* points = SetTemp_140584640(total);
    SetZero_1405848F0(points, 0, total);
    Set* vertices = FacetVertices_140568ED0(list, facets, all);
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            void* point = v->point;
            int id = PointId_14057D980(point);
            if (id >= 0)
            {
                points->entries[id] = point;
                ++count;
            }
        }
        FreeTemp(vertices);
    }
    qh_fprintf(fp, "%d\n", count);
    if (points)
    {
        void** it = points->entries;
        void* point = *it;
        int index = 0;
        int n = SetSize_1405845C0(points);
        for (__int64 i = 0; i < n; ++i, point = *++it, ++index)
            if (point)
                qh_fprintf(fp, "%d\n", index);
        FreeTemp(points);
    }
}
