// Qhull: iteratively merges coplanar, concave, and degenerate facets from the merge set.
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

struct Vertex
{
    Vertex* next;
    Vertex* previous;
    double* point;
    Set* neighbors;
    unsigned visit, flags;
};
struct Merge
{
    double angle;
    Facet* first;
    Facet* second;
    int type;
};
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void* qh_ferr;
extern "C" int qh_IStracing, qh_hull_dim, qh_num_facets;
extern "C" int qh_vertexneighbors_14D411164, qh_exact_14D410B78, qh_independent_14D410B7C;
extern "C" int qh_post_14D4115A8, qh_check_14D410B0C, qh_pause_14D410C80, qh_saved_14D411658;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" Set* qh_merges_14D4115D8;
extern "C" Vertex* qh_vertex_list;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" int qhmem_cntquickfree;
extern "C" int SetSize_1405845C0(Set*);
extern "C" Merge* PopMerge_140583EA0(Set*);
extern "C" void MergePair_140576580(Facet*, Facet*, int);
extern "C" int MergeDegenerate_140576190();
extern "C" int qh_reducevertices();
extern "C" void CollectMerges_140575310(Facet*);
extern "C" int TestNeighbors_14057AFC0();
extern "C" void CheckFlipped_14057E7D0(Facet*, int);
extern "C" void PrintHull_140583670();
}

// @decomp va=0x1405730c0 symbol=qh_all_merges status=cleaned name=qh_all_merges subsys=physics
extern "C" DECOMP_NOINLINE void qh_all_merges(int reduce, int test)
{
    int coplanar = 0, concave = 0, degenerate = 0, recent = 0;
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_all_merges: starting to merge facets beginning from f%d\n",
                   qh_newfacet_14D4114E0 ? qh_newfacet_14D4114E0->id : -1);
restart:
    int merged = 0;
    while (SetSize_1405845C0(qh_merges_14D4115D8))
    {
        while (Merge* m = PopMerge_140583EA0(qh_merges_14D4115D8))
        {
            Facet* a = m->first;
            Facet* b = m->second;
            int type = m->type;
            ++qhmem_cntquickfree;
            void** slot = &qhmem_freelists[qhmem_indextable[sizeof(Merge)]];
            *reinterpret_cast<void**>(m) = *slot;
            *slot = m;
            if ((_mm_cvtsi128_si32(_mm_cvtsi32_si128(a->flags)) & 0x400) || (b->flags & 0x400))
                continue;
            if (((a->flags & 0x200) && !(_mm_cvtsi128_si32(_mm_cvtsi32_si128(a->flags)) & 0x4000000) ||
                 (b->flags & 0x200) && !(_mm_cvtsi128_si32(_mm_cvtsi32_si128(b->flags)) & 0x4000000)) &&
                qh_independent_14D410B7C && type <= 2)
                continue;
            MergePair_140576580(a, b, type);
            degenerate += MergeDegenerate_140576190();
            ++recent;
            merged = 1;
            if (type == 3)
                ++concave;
            else
                ++coplanar;
        }
        if (qh_post_14D4115A8 && qh_hull_dim <= 5 && recent > 2)
        {
            recent = 0;
            qh_reducevertices();
        }
        CollectMerges_140575310(qh_newfacet_14D4114E0);
    }
    if (qh_vertexneighbors_14D411164)
    {
        int update = 0;
        if (qh_hull_dim >= 4 && qh_post_14D4115A8)
        {
            for (Vertex* v = qh_vertex_list; v && v->next; v = v->next)
                v->flags |= 0x4000000;
            update = 1;
        }
        if ((merged || reduce) && (!qh_exact_14D410B78 || qh_post_14D4115A8) && qh_hull_dim <= 5)
        {
            reduce = 0;
            update = 1;
        }
        if (update && qh_reducevertices())
        {
            CollectMerges_140575310(qh_newfacet_14D4114E0);
            goto restart;
        }
    }
    if (test && TestNeighbors_14057AFC0())
        goto restart;
    if (qh_check_14D410B0C && !qh_exact_14D410B78)
    {
        qh_saved_14D411658 = qh_pause_14D410C80;
        qh_pause_14D410C80 = 0;
        CheckFlipped_14057E7D0(qh_newfacet_14D4114E0, 0);
        qh_pause_14D410C80 = qh_saved_14D411658;
    }
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_all_merges: merged %d coplanar facets %d concave facets and %d degen or redundant facets.\n",
                   coplanar, concave, degenerate);
    if (qh_IStracing >= 4 && qh_num_facets < 50)
        PrintHull_140583670();
}
