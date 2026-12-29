// Qhull: marks facets to retain based on area, merge count, and minimum area thresholds.
#include <intrin.h>
// @decomp-flags /fp:precise
#include <float.h>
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
    double area;
    byte pad28[0x10];
    Facet* next;
    byte pad40[0x30];
    unsigned unused:10, visible:1, unused2:7, good:1, hasArea:1;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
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

extern "C" int qh_num_facets, qh_num_good, qh_IStracing;
extern "C" int qh_KEEParea, qh_KEEPmerge;
extern "C" double qh_KEEPminArea;
extern "C" void* qh_ferr;
extern "C" void SortSizes_1411BBEE0(void*, size_t, size_t, int (*)(const void*, const void*));
extern "C" int CompareArea_1405675C0(const void*, const void*);
extern "C" int CompareMerge_140567610(const void*, const void*);

__forceinline void ClearFirst(Set* set, int count)
{
    if (count > 0 && set)
    {
        void** it = set->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            f->good = 0;
            if (!--count)
                break;
        }
    }
}
}

// @decomp va=0x140569230 symbol=qh_markkeep status=cleaned name=qh_markkeep subsys=physics
extern "C" DECOMP_NOINLINE void qh_markkeep(Facet* list)
{
    Set* set = SetTemp_140584640(qh_num_facets);
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_markkeep: only keep %d largest and/or %d most merged facets and/or min area %.2g\n", qh_KEEParea, qh_KEEPmerge, qh_KEEPminArea);
    if (list)
        for (Facet* f = list; f && f->next; f = reinterpret_cast<Facet*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<__int64>(f))))->next)
            if (!f->visible && f->good)
                Append(set, f);
    int count = SetSize_1405845C0(set);
    if (qh_KEEParea)
    {
        SortSizes_1411BBEE0(set->entries, count, sizeof(Facet*), CompareArea_1405675C0);
        ClearFirst(set, count - qh_KEEParea);
    }
    if (qh_KEEPmerge)
    {
        SortSizes_1411BBEE0(set->entries, count, sizeof(Facet*), CompareMerge_140567610);
        ClearFirst(set, count - qh_KEEPmerge);
    }
    if (qh_KEEPminArea < DBL_MAX / 2 && set)
    {
        void** it = set->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (!f->hasArea || f->area < qh_KEEPminArea)
                f->good = 0;
        }
    }
    if (set)
        FreeTemp(set);
    int good = 0;
    for (Facet* f = list; f && f->next; f = f->next)
        if (f->good)
            ++good;
    qh_num_good = good;
}
