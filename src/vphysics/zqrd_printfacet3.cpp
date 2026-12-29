// @decomp-flags /fp:precise
// Qhull: prints a 3D facet along with its ridges and inner/outer plane lines.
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
    unsigned visit, id;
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

struct Vertex
{
    byte pad[0x10];
    double* point;
};
extern "C" unsigned qh_visit_id;
extern "C" int qh_hull_dim, qh_visible_14D411588, qh_setsize_14D4114C0;
extern "C" int qh_skip_14D410BE0, qh_dots_14D410B24, qh_lines_14D410C60;
extern "C" int qh_outer_14D410BE8, qh_inner_14D410BD8;
extern "C" double qh_max_14D4111B0;
extern "C" void PrintRidge_14056F600(void*, Facet*, Facet*, Set*, double*);
extern "C" void PrintLine_14056FB80(void*, double*, double*, double*);
extern "C" void PrintOffFacet_14056D1D0(void*, Set*, Facet*, double, double*);
extern "C" Set* qh_facet3vertex(Facet*);
extern "C" __declspec(noalias) void OuterInner_140569130(Facet*, double*, double*);
extern "C" Set* DeleteNth_140584280(Set*, int, int, int);

__forceinline void FreeSet(Set* set)
{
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

// @decomp va=0x14056d4e0 symbol=PrintFacet3_14056D4E0 status=cleaned name=PrintFacet3 subsys=physics
extern "C" DECOMP_NOINLINE void PrintFacet3_14056D4E0(void* fp, Facet* f, double* color)
{
    double black[3] = {0, 0, 0};
    double green[3] = {0, 1, 0};
    double inner, outer;
    OuterInner_140569130(f, &outer, &inner);
    Set* vertices = qh_facet3vertex(f);
    Set* points = SetTemp_140584640(qh_setsize_14D4114C0);
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            Append(points, v->point);
        }
    }
    if (qh_outer_14D410BE8 || (!qh_skip_14D410BE0 && !qh_inner_14D410BD8))
        PrintOffFacet_14056D1D0(fp, points, f, outer, color);
    if (qh_inner_14D410BD8 || (!qh_skip_14D410BE0 && !qh_outer_14D410BE8 && outer - inner > 2.0 * qh_max_14D4111B0 * 0.002))
    {
        for (int i = 2; i >= 0; --i)
            color[i] = 1.0 - color[i];
        PrintOffFacet_14056D1D0(fp, points, f, inner, color);
    }
    if (points)
        FreeTemp(points);
    if (vertices)
        FreeTemp(vertices);
    if ((qh_dots_14D410B24 || qh_lines_14D410C60) && !((f->flags & 0x400) && qh_visible_14D411588))
    {
        f->visit = qh_visit_id;
        if (f->neighbors)
        {
            void** it = f->neighbors->entries;
            while (Facet* n = static_cast<Facet*>(*it))
            {
                ++it;
                if (n->visit == qh_visit_id)
                    continue;
                Set* edge = DeleteNth_140584280(f->vertices, qh_hull_dim, int(it - (f->neighbors->entries + 1)), 0);
                if (qh_dots_14D410B24 && fp)
                    PrintRidge_14056F600(fp, f, n, edge, black);
                if (qh_lines_14D410C60 && fp)
                    PrintLine_14056FB80(fp, static_cast<Vertex*>(edge->entries[0])->point, static_cast<Vertex*>(edge->entries[1])->point, green);
                if (edge)
                    FreeSet(edge);
            }
        }
    }
}
