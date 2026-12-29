// @decomp-flags /fp:precise
// Qhull: merges flipped facets into their best neighboring facets.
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
    unsigned padFlags : 10;
    unsigned visible : 1;
    unsigned padMore : 4;
    unsigned flipped : 1;
    unsigned padHigh : 14;
    unsigned redundant : 1;
};

extern "C" void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* vertex)
{
    if (!vertex)
        return;
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = vertex;
    ++*size;
    slot[1] = nullptr;
}


extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" int qh_IStracing;
extern "C" void* qh_ferr;
extern "C" unsigned qh_visit_id;
extern "C" int qh_hull_dim, qhmem_cntquick;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void* qh_memalloc(int);
struct Merge
{
    double angle;
    Facet* first;
    Facet* second;
    int type;
};
__forceinline Merge* MakeMerge(Facet* a, Facet* b, int type)
{
    __int64 index = qhmem_indextable[sizeof(Merge)];
    void** table = qhmem_freelists;
    Merge* m = static_cast<Merge*>(table[_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))]);
    if (m)
    {
        ++qhmem_cntquick;
        table[index] = *static_cast<void**>(table[index]);
    }
    else
        m = static_cast<Merge*>(qh_memalloc(sizeof(Merge)));
    m->first = a;
    m->second = b;
    m->type = type;
    return m;
}

extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" int PointId_14057D980(void*);
extern "C" int SetSize_1405845C0(Set*);
extern "C" Set* PopTemp_140584780();
extern "C" void PushTemp_140584840(Set*);
extern "C" Set* qhmem_tempstack;
extern "C" int qhmem_LASTsize, qhmem_cntquickfree;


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
extern "C" int qh_trace_14D410CF0, qh_merges_14D411C90, qh_level_14D410CD8, qh_memtrace_14D4116D8;
extern "C" int qh_stats_14D410C68, qh_count_14D411970, qh_furthest_14D411554, qh_setsize_14D4114C0;
extern "C" double qh_sum_14D411980, qh_max_14D411978;
extern "C" Set* qh_merges_14D4115D8;
extern "C" Set* SetTemp_140584640(int);
extern "C" void MergeFacet_140577B50(Facet*, Facet*, double*, double*, int);
extern "C" Facet* BestNeighbor_140574760(Facet*, double*, double*, double*);
extern "C" int MergeDegenerate_140576190();
}

// @decomp va=0x140574a90 symbol=qh_flippedmerges status=cleaned name=qh_flippedmerges subsys=physics
extern "C" DECOMP_NOINLINE void qh_flippedmerges(Facet* list, int* merged)
{
    int count = 0;
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_flippedmerges: begin\n");
    for (Facet* f = list; f && f->next; f = f->next)
    {
        if (f->flipped && !f->visible && !f->redundant)
            Append(qh_merges_14D4115D8, MakeMerge(f, f, 4));
    }
    Set* old = PopTemp_140584780();
    qh_merges_14D4115D8 = SetTemp_140584640(qh_setsize_14D4114C0);
    PushTemp_140584840(old);
    if (old)
    {
        void** it = old->entries;
        while (Merge* m = static_cast<Merge*>(*it))
        {
            ++it;
            Facet* f = m->first;
            if (m->type != 4 || f->visible)
                continue;
            if (qh_trace_14D410CF0 - 1 == qh_merges_14D411C90)
                qh_memtrace_14D4116D8 = qh_IStracing = qh_level_14D410CD8;
            double out, low, high;
            Facet* other = BestNeighbor_140574760(f, &out, &low, &high);
            double dist = out;
            if (qh_IStracing)
                qh_fprintf(qh_ferr, "qh_flippedmerges: merge flipped f%d into f%d dist %2.2g during p%d\n",
                           f->id, other->id, dist, qh_furthest_14D411554);
            MergeFacet_140577B50(f, other, &low, &high, 0);
            ++count;
            if (qh_stats_14D410C68)
            {
                ++qh_count_14D411970;
                qh_sum_14D411980 += dist;
                if (dist > qh_max_14D411978)
                    qh_max_14D411978 = dist;
            }
            MergeDegenerate_140576190();
        }
        it = old->entries;
        while (Merge* m = static_cast<Merge*>(*it))
        {
            ++it;
            if (!m->first->visible && !m->second->visible)
                Append(qh_merges_14D4115D8, m);
            else
                qh_memfree(m, sizeof(Merge));
        }
        FreeTemp(old);
    }
    if (count)
        *merged = 1;
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_flippedmerges: merged %d flipped facets into a good neighbor\n", count);
}




