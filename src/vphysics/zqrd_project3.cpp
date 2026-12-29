// Qhull: prints a 3D facet projected onto its plane with inner/outer offset geometry.
#include <intrin.h>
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
extern "C" int qh_projected_14D4118A8, qh_normal_size;
extern "C" void DistPlane_14055B4F0(double*, Facet*, double*);
extern "C" double* ProjectPoint_14055CFE0(double*, Facet*, double);
struct Ridge
{
    Set* vertices;
    Facet* top;
    Facet* bottom;
};
}

// @decomp va=0x14056cd40 symbol=PrintProjectedFacet3_14056CD40 status=cleaned name=PrintProjectedFacet3 subsys=physics
extern "C" DECOMP_NOINLINE void PrintProjectedFacet3_14056CD40(void* fp, Facet* f, double* color)
{
    double black[3] = {0, 0, 0};
    double green[3] = {0, 1, 0};
    double inner, distance, outer;
    OuterInner_140569130(f, &outer, &inner);
    Set* vertices = qh_facet3vertex(f);
    Set* points = SetTemp_140584640(SetSize_1405845C0(vertices));
    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            ++qh_projected_14D4118A8;
            DistPlane_14055B4F0(v->point, f, &distance);
            Append(points, ProjectPoint_14055CFE0(v->point, f, distance));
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
    {
        void** it = points->entries;
        while (void* pt = *it)
        {
            ++it;
            qh_memfree(pt, qh_normal_size);
        }
        FreeTemp(points);
    }
    if (vertices)
        FreeTemp(vertices);
    if ((qh_dots_14D410B24 || qh_lines_14D410C60) && !((f->flags & 0x400) && qh_visible_14D411588))
    {
        Set* ridges = f->ridges;
        reinterpret_cast<Facet*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<__int64>(f))))->visit = qh_visit_id;
        if (ridges)
        {
            void** it = ridges->entries;
            while (Ridge* r = static_cast<Ridge*>(*it))
            {
                ++it;
                Facet* n = r->top == f ? r->bottom : r->top;
                if (n->visit == qh_visit_id)
                    continue;
                if (qh_dots_14D410B24 && fp)
                    PrintRidge_14056F600(fp, f, n, r->vertices, black);
                if (qh_lines_14D410C60 && fp)
                    PrintLine_14056FB80(fp, static_cast<Vertex*>(r->vertices->entries[0])->point, static_cast<Vertex*>(r->vertices->entries[1])->point, green);
            }
        }
    }
}
