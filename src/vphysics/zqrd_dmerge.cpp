// @decomp-flags /fp:precise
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
    Facet* replacement;
    byte pad2[0x10];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    int visit, id;
    unsigned flags;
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


__forceinline void Remove(Set* set, Facet* facet)
{
    if (!set)
        return;
    void** it = set->entries;
    while (*it != facet && *it)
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


struct Vertex
{
    Vertex* next;
    Vertex* previous;
    double* point;
    Set* neighbors;
    unsigned visit, flags;
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void* qh_ferr;
extern "C" int qh_IStracing, qh_vertexneighbors_14D411164;
extern "C" Vertex* qh_newvertex_14D411520;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" Facet* qh_visible_14D4114E8;
extern "C" Set* qh_deleted_14D4115F8;

struct Merge
{
    double angle;
    Facet* first;
    Facet* second;
    int type;
};
extern "C" Set* qh_degen_14D4115E0;
extern "C" int qh_hull_dim, qh_trace_14D410CF0, qh_merges_14D411C90, qh_level_14D410CD8, qh_memtrace_14D4116D8;
extern "C" int qh_contained_14D411AD0, qh_isolated_14D411868, qh_removed_14D411860, qh_numvisible_14D4114F0;
extern "C" int qh_stats_14D410C68, qh_count_14D411848;
extern "C" double qh_sum_14D411858, qh_max_14D411850;
extern "C" void qh_memfree(void*, int);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" void PrintFacets_140588570(const char*, Facet*, Facet*, Facet*, Facet*);
extern "C" void TestDegen_140573720(Facet*);
extern "C" void MergeFacet_140577B50(Facet*, Facet*, double*, double*, int);
extern "C" int SetSize_1405845C0(Set*);
extern "C" void RemoveFacet_14057DA10(Facet*);
extern "C" void Prepend_1405833F0(Facet*, Facet**);
extern "C" Facet* BestNeighbor_140574760(Facet*, double*, double*, double*);

__forceinline Merge* Pop(Set* s)
{
    if (!s || !s->entries[0])
        return nullptr;
    int capacity = s->capacity;
    int* size = reinterpret_cast<int*>(&s->entries[capacity]);
    void* result;
    if (*size)
    {
        result = s->entries[*size - 2];
        s->entries[*size - 2] = nullptr;
        --*size;
    }
    else
    {
        result = s->entries[capacity - 1];
        s->entries[capacity - 1] = nullptr;
        *size = capacity;
    }
    return static_cast<Merge*>(result);
}
}

// @decomp va=0x140576190 symbol=MergeDegenerate_140576190 status=cleaned name=qh_merge_degenredundant subsys=physics
extern "C" DECOMP_NOINLINE int MergeDegenerate_140576190()
{
    int count = 0;
    while (Merge* m = Pop(qh_degen_14D4115E0))
    {
        Facet* f = m->first;
        Facet* other = m->second;
        int type = m->type;
        qh_memfree(m, sizeof(Merge));
        if (f->flags & 0x400)
            continue;
        f->flags &= ~0x60000000;
        if (qh_trace_14D410CF0 - 1 == qh_merges_14D411C90)
            qh_memtrace_14D4116D8 = qh_IStracing = qh_level_14D410CD8;
        if (type == 7)
        {
            ++qh_contained_14D411AD0;
            while (other->flags & 0x400)
            {
                if (!other->replacement)
                {
                    QHullPrint_14058a1c0("qhull internal error (qh_merge_degenredunant): f%d redundant but f%d has no replacement\n", f->id, other->id);
                    PrintFacets_140588570("ERRONEOUS", f, other, nullptr, nullptr);
                    QHullError_140588280(5, nullptr, nullptr);
                }
                other = other->replacement;
            }
            if (f == other)
            {
                TestDegen_140573720(f);
                continue;
            }
            if (qh_IStracing >= 2)
                qh_fprintf(qh_ferr, "qh_merge_degenredundant: facet f%d is contained in f%d, will merge\n", f->id, other->id);
            MergeFacet_140577B50(f, other, nullptr, nullptr, 0);
            ++count;
            continue;
        }
        int n = SetSize_1405845C0(f->neighbors);
        if (!n)
        {
            ++qh_isolated_14D411868;
            if (qh_IStracing >= 2)
                qh_fprintf(qh_ferr, "qh_merge_degenredundant: facet f%d has no neighbors.  Deleted\n", f->id);
            RemoveFacet_14057DA10(f);
            Prepend_1405833F0(f, &qh_visible_14D4114E8);
            ++qh_numvisible_14D4114F0;
            f->flags |= 0x400;
            f->replacement = nullptr;
            if (f->vertices)
            {
                void** it = f->vertices->entries;
                while (Vertex* v = static_cast<Vertex*>(*it))
                {
                    ++it;
                    Remove(v->neighbors, f);
                    if (!v->neighbors->entries[0])
                    {
                        ++qh_removed_14D411860;
                        if (qh_IStracing >= 2)
                            qh_fprintf(qh_ferr, "qh_merge_degenredundant: deleted v%d because f%d has no neighbors\n", v->flags & 0xffffff, f->id);
                        v->flags |= 0x8000000;
                        Append(qh_deleted_14D4115F8, v);
                    }
                }
            }
            ++count;
        }
        else if (n < qh_hull_dim)
        {
            double out, low, high;
            other = BestNeighbor_140574760(f, &out, &low, &high);
            double dist = out;
            if (qh_IStracing >= 2)
                qh_fprintf(qh_ferr, "qh_merge_degenredundant: facet f%d has %d neighbors, merge into f%d dist %2.2g\n",
                           f->id, n, other->id, dist);
            MergeFacet_140577B50(f, other, &low, &high, 0);
            ++count;
            if (qh_stats_14D410C68)
            {
                ++qh_count_14D411848;
                qh_sum_14D411858 += dist;
                if (dist > qh_max_14D411850)
                    qh_max_14D411850 = dist;
            }
        }
    }
    return count;
}

