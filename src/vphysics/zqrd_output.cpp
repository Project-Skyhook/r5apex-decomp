// Physics (QHull): qh_produce_output — runs requested QHull output formatting passes.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct Facet;
struct Set;
extern "C" Set* qhmem_tempstack;
extern "C" Facet* qh_facet_list;
extern "C" void* qh_ferr;
extern "C" void* qh_fout;
extern "C" int qh_hull_dim, qh_normal_size, qh_PRINTout[28];
extern "C" int qh_flag_14D410D00, qh_flag_14D410D28, qh_flag_14D410B58, qh_flag_14D410B64;
extern "C" int qh_flag_14D410C6C, qh_flag_14D410BEC, qh_flag_14D410B80, qh_flag_14D410CAC;
extern "C" int qh_flag_14D410CF8, qh_flag_14D410C68;
extern "C" int qh_count_14D411C08, qh_count_14D411C38, qh_stat_14D412754, qh_stat_14D412758;
extern "C" double qh_bound_14D410B68, qh_bound_14D411560;
extern "C" byte qh_stat_flags_14D412646[194];
extern "C" int SetSize_1405845C0(Set*);
extern "C" void ClearCenters_1405800A0(int);
extern "C" void VertexNeighbors_140583970();
extern "C" void GetArea_14055EF00(Facet*);
extern "C" void MarkFacets_140580E80(Facet*);
extern "C" void FilterFacets_140569230(Facet*);
extern "C" void PrintSummary_14055A920(void*);
extern "C" void PrintFacets_14056EC70(void*, int, Facet*, Set*, int);
extern "C" void PrintStat_140587C80(void*, int, int);
extern "C" void GatherStats_1405872B0();
extern "C" void PrintStats_140587980(void*, const char*);
extern "C" void MemoryStats_140572C80(void*);
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
}

// @decomp va=0x140567370 symbol=qh_produce_output status=cleaned name=qh_produce_output subsys=physics
extern "C" DECOMP_NOINLINE void qh_produce_output()
{
    int depth = SetSize_1405845C0(qhmem_tempstack);
    if (qh_flag_14D410D00)
    {
        ClearCenters_1405800A0(1);
        VertexNeighbors_140583970();
    }
    if (qh_flag_14D410D28)
        GetArea_14055EF00(qh_facet_list);
    MarkFacets_140580E80(qh_facet_list);
    if (qh_flag_14D410B58 || qh_flag_14D410B64 || qh_bound_14D410B68 < DBL_MAX / 2)
        FilterFacets_140569230(qh_facet_list);
    if (qh_flag_14D410C6C)
        PrintSummary_14055A920(qh_ferr);
    else if (!qh_PRINTout[0])
        PrintSummary_14055A920(qh_fout);
    for (int i = 0; i < 28; ++i)
        PrintFacets_14056EC70(qh_fout, qh_PRINTout[i], qh_facet_list, nullptr, 0);
    for (int i = 194; i; )
        qh_stat_flags_14D412646[--i] = 0;
    if (qh_flag_14D410BEC && !qh_flag_14D410B80 && (qh_bound_14D411560 > DBL_MAX / 2 || qh_flag_14D410CAC))
        PrintStat_140587C80(qh_ferr, qh_stat_14D412754, 0);
    if (qh_flag_14D410CF8 && (qh_count_14D411C08 > 0 || qh_count_14D411C38 > 0))
        PrintStat_140587C80(qh_ferr, qh_stat_14D412758, 0);
    if (qh_flag_14D410C68)
    {
        GatherStats_1405872B0();
        PrintStats_140587980(qh_ferr, "");
        MemoryStats_140572C80(qh_ferr);
        int bytes = qh_hull_dim * 8 + 8;
        QHullPrint_14058a1c0("size in bytes: hashentry %d merge %d ridge %d vertex %d facet %d\nnormal %d ridge vertices %d facet vertices or neighbors %d\n",
                             size_t(24), size_t(32), size_t(32), size_t(40), size_t(120), qh_normal_size, bytes, bytes + sizeof(void*));
    }
    if (SetSize_1405845C0(qhmem_tempstack) != depth)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_produce_output): temporary sets not empty (%d)\n", SetSize_1405845C0(qhmem_tempstack));
        QHullError_140588280(5, nullptr, nullptr);
    }
}
