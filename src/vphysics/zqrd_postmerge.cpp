// Physics (QHull): qh_postmerge — merges non-convex facets after main hull construction.
#include <emmintrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Set;
struct Facet
{
    byte pad[0x38];
    Facet* next;
    byte pad40[0x30];
    unsigned flags;
};
struct Vertex
{
    Vertex* next;
    byte pad8[0x1c];
    unsigned flags;
};

extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" int qh_IStracing, qh_flag_14D410CA4, qh_flag_14D410C68;
extern "C" void* qh_ferr;
extern "C" byte qh_stat_flags_14D412646[194];
extern "C" void CountPartition_140558DC0(int, int);
extern "C" void PrintSummary_14055A920(void*);
extern "C" void GatherStats_1405872B0();
extern "C" void PrintStats_140587980(void*, const char*);
extern "C" void MemoryStats_140572C80(void*);
extern "C" int qh_setsize_14D4114C0, qh_postmerging, qh_visible_14D411588, qh_count_14D411BB8;
extern "C" int qh_VERTEXneighbors, qh_MERGEexact_14D410B78, qh_PREmerge_14D410BC0, qh_hull_dim;
extern "C" double qh_centrum_14D411198, qh_cos_14D4111A0;
extern "C" Set* qh_degen_14D4115E0;
extern "C" Set* qh_merge_14D4115D8;
extern "C" Vertex* qh_vertex_list;
extern "C" Vertex* qh_newvertex_list;
extern "C" Facet* qh_facet_list;
extern "C" Facet* qh_visible_list;
extern "C" Facet* qh_facets_14D4114E0;
extern "C" Set* SetTemp_140584640(int);
extern "C" void FreeTemp_1405846E0(Set**);
extern "C" void ReduceVertices_140579AC0();
extern "C" void CheckMerges_140574A90(Facet*, volatile int*);
extern "C" void FindMerges_1405754F0(Facet*);
extern "C" void MergeAll_1405730C0(int, int);
}

// @decomp va=0x140572e60 symbol=qh_postmerge status=cleaned name=qh_postmerge subsys=physics
extern "C" DECOMP_NOINLINE void qh_postmerge(const char* reason, double centrum, double cosine, int test)
{
    volatile int merged = 0;
    if (qh_flag_14D410CA4 || qh_IStracing)
    {
        CountPartition_140558DC0(0, 0);
        PrintSummary_14055A920(qh_ferr);
        if (qh_flag_14D410C68)
        {
            void* fp = qh_ferr;
            for (int i = 194; i; )
                qh_stat_flags_14D412646[--i] = 0;
            GatherStats_1405872B0();
            PrintStats_140587980(fp, "reason");
            MemoryStats_140572C80(fp);
        }
        QHullPrint_14058a1c0("\n%s with 'C%.2g' and 'A%.2g'\n", reason, centrum, cosine);
    }
    if (qh_IStracing >= 2)
        qh_fprintf(qh_ferr, "qh_postmerge: postmerge.  test vneighbors? %d\n", test);
    qh_centrum_14D411198 = centrum;
    qh_cos_14D4111A0 = cosine;
    qh_postmerging = 1;
    qh_degen_14D4115E0 = SetTemp_140584640(qh_setsize_14D4114C0);
    qh_merge_14D4115D8 = SetTemp_140584640(qh_setsize_14D4114C0);
    if (qh_visible_list != qh_facet_list)
    {
        qh_visible_14D411588 = 1;
        qh_facets_14D4114E0 = qh_facet_list;
        qh_visible_list = qh_facet_list;
        for (Facet* f = qh_facet_list; f && f->next; f = f->next)
        {
            f->flags |= 0x200;
            if (!(f->flags & 0x1000))
                f->flags |= 0x10000000;
            ++qh_count_14D411BB8;
        }
        qh_newvertex_list = qh_vertex_list;
        for (Vertex* v = qh_vertex_list; v && v->next; v = v->next)
            v->flags |= 0x10000000;
        if (qh_VERTEXneighbors)
        {
            for (Vertex* v = qh_vertex_list; v && v->next; v = v->next)
                v->flags |= 0x4000000;
            if (qh_MERGEexact_14D410B78 && qh_hull_dim <= 5)
                ReduceVertices_140579AC0();
        }
        if (!qh_PREmerge_14D410BC0 && !qh_MERGEexact_14D410B78)
        {
            const auto address = _mm_cvtsi64_si128(reinterpret_cast<__int64>(&merged));
            CheckMerges_140574A90(qh_facets_14D4114E0, reinterpret_cast<volatile int*>(_mm_cvtsi128_si64(address)));
        }
    }
    FindMerges_1405754F0(qh_facets_14D4114E0);
    MergeAll_1405730C0(0, test);
    FreeTemp_1405846E0(&qh_merge_14D4115D8);
    FreeTemp_1405846E0(&qh_degen_14D4115E0);
}
