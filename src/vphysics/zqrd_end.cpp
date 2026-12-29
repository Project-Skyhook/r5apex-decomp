// Physics (QHull): qh_printend — prints the closing trailer for a QHull output format.
#include "tier0/platform.h"

namespace
{
struct Facet { byte pad[56]; Facet* next; };
struct FacetSet { int capacity, pad; Facet* entries[1]; };
extern "C" int qh_numfacets_printed, qh_hull_dim, qh_DROPdim, qh_PRINTdim_flag;
extern "C" int qh_visit_id, qh_numridges, qh_printed_ridges, qh_CDDoutput;
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void PrintRidges_14056C250(void*, Facet*, int*, int, int);
extern "C" void QHullError_140588280(int, Facet*, Facet*);
extern "C" int qh_fprintf(void*, const char*, ...);

static FORCEINLINE int PrintRidgeList(void* fp, Facet* first, FacetSet* set, int all)
{
    int ridges = 0;
    for (Facet* list = first; list && list->next; list = list->next)
        PrintRidges_14056C250(fp, list, &ridges, all, ridges);
    if (set)
    {
        Facet** it = set->entries;
        Facet* facet;
        while ((facet = *it++) != nullptr)
            PrintRidges_14056C250(fp, facet, &ridges, all, ridges);
    }
    return ridges;
}
}

// @decomp va=0x14056c090 symbol=qh_printend status=cleaned name=qh_printend subsys=physics
extern "C" DECOMP_NOINLINE void qh_printend(void* fp, int format, Facet* first, FacetSet* set, int all)
{
    if (!fp)
        return;
    if (!qh_numfacets_printed)
        QHullPrint_14058a1c0("qhull warning: no facets printed\n");
    switch (format)
    {
    case 7:
        if (qh_hull_dim == 4 && qh_DROPdim < 0 && !qh_PRINTdim_flag)
        {
            ++qh_visit_id;
            int count = PrintRidgeList(fp, first, set, all);
            if (count != qh_numridges || qh_printed_ridges != qh_numridges)
            {
                QHullPrint_14058a1c0("qhull internal error (qh_printend): number of ridges %d != number printed %d and at end %d\n", qh_numridges, qh_printed_ridges, count);
                QHullError_140588280(5, nullptr, nullptr);
            }
            break;
        }
    case 14:
        qh_fprintf(fp, "}\n");
        break;
    case 9:
    case 11:
    case 12:
    case 20:
        if (qh_CDDoutput)
            qh_fprintf(fp, "end\n");
        break;
    }
}
