// Qhull: iterates Voronoi ridges around a site vertex and invokes the output callback.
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

extern "C" int qh_num_facets, qh_hull_dim, qh_IStracing, qh_setsize_14D4114C0;
extern "C" unsigned qh_vertex_visit_14D4115CC;
extern "C" void* qh_ferr;
extern "C" Set* qh_detvridge3(Vertex*, Vertex*);
extern "C" void SortSizes_1411BBEE0(void*, size_t, size_t, int (*)(const void*, const void*));
extern "C" int CompareVisit_140567630(const void*, const void*);
using Callback = void (*)(void*, Vertex*, Vertex*, Set*, int);

__forceinline Set* Collect(Vertex* v)
{
    Set* set = SetTemp_140584640(qh_setsize_14D4114C0);
    int infinity = 1;
    if (v->neighbors)
    {
        void** it = v->neighbors->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (f->flags & 0x2000)
            {
                if (f->visit)
                    Append(set, f);
                else if (infinity)
                {
                    infinity = 0;
                    Append(set, f);
                }
            }
        }
    }
    SortSizes_1411BBEE0(set->entries, SetSize_1405845C0(set), sizeof(Facet*), CompareVisit_140567630);
    return set;
}
}

// @decomp va=0x140568a40 symbol=qh_eachvoronoi status=cleaned name=qh_eachvoronoi subsys=physics
extern "C" DECOMP_NOINLINE int qh_eachvoronoi(void* fp, Callback output, Vertex* site, int count, int select, int order)
{
    ++qh_vertex_visit_14D4115CC;
    unsigned facets = qh_num_facets;
    count = 0;
    site->flags |= 0x1000000;
    if (site->neighbors)
    {
        void** it = site->neighbors->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (unsigned(f->visit) < facets)
                f->flags |= 0x2000;
        }
    }
    if (site->neighbors)
    {
        void** it = site->neighbors->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            if (!(f->flags & 0x2000) || !f->vertices)
                continue;
            void** points = f->vertices->entries;
            while (Vertex* v = static_cast<Vertex*>(*points))
            {
                ++points;
                if (v->visit == qh_vertex_visit_14D4115CC || (v->flags & 0x1000000))
                    continue;
                v->visit = qh_vertex_visit_14D4115CC;
                int total = 0;
                int infinity = 1;
                if (v->neighbors)
                {
                    void** neighbors = v->neighbors->entries;
                    while (Facet* n = static_cast<Facet*>(*neighbors))
                    {
                        ++neighbors;
                        if (n->flags & 0x2000)
                        {
                            if (n->visit)
                                ++total;
                            else if (infinity)
                            {
                                ++total;
                                infinity = 0;
                            }
                        }
                    }
                }
                if (total < qh_hull_dim - 1)
                    continue;
                int unbounded;
                if (infinity)
                {
                    if (select == 2)
                        continue;
                    unbounded = 0;
                }
                else
                {
                    if (select == 1)
                        continue;
                    unbounded = 1;
                }
                ++count;
                if (qh_IStracing >= 4)
                    qh_fprintf(qh_ferr, "qh_eachvoronoi: Voronoi ridge of %d vertices between sites %d and %d\n",
                               total, PointId_14057D980(site->point), PointId_14057D980(v->point));
                if (output)
                {
                    Set* ridge = order && qh_hull_dim == 4 ? qh_detvridge3(site, v) : Collect(v);
                    output(fp, site, v, ridge, unbounded);
                    if (ridge)
                        FreeTemp(ridge);
                }
            }
        }
    }
    if (site->neighbors)
    {
        void** it = site->neighbors->entries;
        while (Facet* f = static_cast<Facet*>(*it))
        {
            ++it;
            f->flags &= ~0x2000;
        }
    }
    return count;
}
