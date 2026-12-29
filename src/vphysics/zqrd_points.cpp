#include <string.h>
// @decomp-ltcg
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

extern "C" void SetPrint_140584480(void*, const char*, Set*);
extern "C" void* qhmem_ferr_14D4116D0;
__forceinline int Size(Set* set)
{
    if (!set)
        return 0;
    int n = *reinterpret_cast<int*>(&set->entries[set->capacity]);
    if (n)
    {
        if (--n > set->capacity)
        {
            QHullPrint_14058a1c0("qhull internal error (qh_setsize): current set size %d is greater than maximum size %d\n", n, set->capacity);
            SetPrint_140584480(qhmem_ferr_14D4116D0, "set: ", set);
            QHullError_140588280(5, nullptr, nullptr);
        }
    }
    else
        n = set->capacity;
    return n;
}

template<bool expand>
static FORCEINLINE void FreeTemp(Set* set)
{
    Set* last = PopTemp_140584780();
    if (last != set)
    {
        PushTemp_140584840(last);
        if (expand)
            QHullPrint_14058a1c0("qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
                             set, Size(set), Size(qhmem_tempstack) + 1, last, Size(last));
        else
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
extern "C" Set* FacetVertices_140568ED0(Facet*, Set*, int);
extern "C" int SkipFacet_1405726D0(Facet*);
static DECOMP_NOINLINE void SetZero_1405848F0(Set* set, int first, int total)
{
    memset(set->entries + first, 0, (total + 1 - first) * sizeof(void*));
    if (total < set->capacity)
        *reinterpret_cast<int*>(&set->entries[set->capacity]) = total + 1;
}

extern "C" int qh_num_points, qh_hull_dim, qh_cdd_14D410B08;
extern "C" int qh_keep_14D410B60, qh_keep_14D410B5C, qh_keep_14D410D2C;
extern "C" char qh_command_14D410D5C[], qh_input_14D410E5C[];
extern "C" Set* qh_other_14D4115F0;

__forceinline void Collect(Set* result, Facet* f, int all)
{
    if ((all || !SkipFacet_1405726D0(f)) && f->coplanar)
    {
        void** it = f->coplanar->entries;
        while (void* point = *it)
        {
            ++it;
            int id = PointId_14057D980(point);
            if (id >= 0)
                result->entries[id] = point;
        }
    }
}
}

// @decomp va=0x140570550 symbol=PrintPoints_140570550 status=cleaned name=PrintPoints subsys=physics
extern "C" DECOMP_NOINLINE void PrintPoints_140570550(void* fp, Facet* list, Set* facets, int all)
{
    int total = qh_num_points + SetSize_1405845C0(qh_other_14D4115F0);
    int count = 0;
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
                points->entries[id] = point;
        }
    }
    if (qh_keep_14D410B60 || qh_keep_14D410B5C || qh_keep_14D410D2C)
    {
        for (Facet* f = list; f && f->next; f = f->next)
            Collect(points, f, all);
        if (facets)
        {
            void** it = facets->entries;
            while (Facet* f = static_cast<Facet*>(*it))
            {
                ++it;
                Collect(points, f, all);
            }
        }
    }
    if (vertices)
        FreeTemp<false>(vertices);
    if (points)
    {
        void** it = points->entries;
        void* point = *it;
        int n = Size(points);
        for (__int64 i = 0; i < n; ++i, point = *++it)
            if (point)
                ++count;
    }
    if (qh_cdd_14D410B08)
        qh_fprintf(fp, "%s | %s\nbegin\n%d %d real\n", qh_input_14D410E5C, qh_command_14D410D5C, count, qh_hull_dim + 1);
    else
        qh_fprintf(fp, "%d\n%d\n", qh_hull_dim, count);
    if (points)
    {
        void** it = points->entries;
        double* point = static_cast<double*>(*it);
        int n = Size(points);
        for (__int64 i = 0; i < n; ++i, point = static_cast<double*>(*++it))
        {
            if (!point)
                continue;
            if (qh_cdd_14D410B08)
                qh_fprintf(fp, "1 ");
            if (fp)
            {
                int d = qh_hull_dim;
                while (d--)
                {
                    double value = *point++;
                    qh_fprintf(fp, "%6.16g ", value);
                }
                qh_fprintf(fp, "\n");
            }
        }
    }
    if (qh_cdd_14D410B08)
        qh_fprintf(fp, "end\n");
    if (points)
        FreeTemp<true>(points);
}
