// @decomp-flags /fp:precise
// Qhull: writes a single facet in Geomview OFF format with optional projection offset and color.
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

extern "C" int qh_hull_dim, qh_DROPdim, qh_normal_size;
extern "C" double* ProjectPoint_14055CFE0(double*, Facet*, double);
}

// @decomp va=0x14056d1d0 symbol=PrintOffFacet_14056D1D0 status=cleaned name=PrintOffFacet subsys=physics
extern "C" DECOMP_NOINLINE void PrintOffFacet_14056D1D0(void* fp, Set* points, Facet* f, double offset, double* color)
{
    int count = SetSize_1405845C0(points);
    if (!fp)
        return;
    qh_fprintf(fp, "{ OFF %d 1 1 # f%d\n", count, f->id);
    Set* projected;
    if (!offset)
        projected = points;
    else
    {
        projected = SetTemp_140584640(count);
        if (points)
        {
            void** it = points->entries;
            while (double* point = static_cast<double*>(*it))
            {
                ++it;
                Append(projected, ProjectPoint_14055CFE0(point, f, -offset));
            }
        }
    }
    if (projected)
    {
        void** it = projected->entries;
        while (double* point = static_cast<double*>(*it))
        {
            ++it;
            for (int i = 0; i < qh_hull_dim; ++i)
            {
                if (i == qh_DROPdim)
                    qh_fprintf(fp, "0 ");
                else
                    qh_fprintf(fp, "%8.4g ", point[i]);
            }
            if (projected != points)
                qh_memfree(point, qh_normal_size);
            qh_fprintf(fp, "\n");
        }
    }
    if (projected != points && projected)
        FreeTemp(projected);
    qh_fprintf(fp, "%d ", count);
    for (int i = 0; i < count; ++i)
        qh_fprintf(fp, "%d ", i);
    qh_fprintf(fp, "%8.4g %8.4g %8.4g 1.0 }\n", color[0], color[1], color[2]);
}
