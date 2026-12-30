#include "tier0/platform.h"

namespace
{
struct Facet
{
    byte pad[0x48];
    void* ridges;
    byte pad50[0x18];
    u32 visit;
};
struct FacetSet
{
    int capacity;
    Facet* entries[1];
};
struct Vertex
{
    byte pad[0x18];
    FacetSet* neighbors;
    u32 visit;
    u32 id;
};
struct Set;
extern "C" Set* qh_settemp_Impl(int);
extern "C" void qh_vertexridges_facet_Impl(Vertex*, Facet*, Set**);
extern "C" int qh_setsize(Set*);
extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" int g_QHullCheckHull_14D410C68;
extern "C" int g_QHullMaxPoints_14D4114C0;
extern "C" int g_QHullStatRidgeCnt_14D411CD0;
extern "C" int g_QHullStatRidgeMax_14D411CE0;
extern "C" int g_QHullStatRidgeTot_14D411CD8;
extern "C" void* g_QHullTraceFile_14D4114A8;
extern "C" int g_QHullTraceLevel_14D410B54;
extern "C" int g_QHullVisitId_14D4115C8;

}

// @decomp va=0x14057b550 symbol=qh_vertexridges status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE Set* qh_vertexridges(Vertex* vertex)
{
    Set* result = qh_settemp_Impl(g_QHullMaxPoints_14D4114C0);
    Set* ridges = result;
    // Mark adjacent facets before collecting their shared ridges.
    ++g_QHullVisitId_14D4115C8;
    if (vertex->neighbors)
    {
        Facet** cursor = vertex->neighbors->entries;
        for (Facet* facet = *cursor; facet; facet = *++cursor)
            facet->visit = g_QHullVisitId_14D4115C8;
    }
    if (vertex->neighbors)
    {
        Facet** cursor = vertex->neighbors->entries;
        if (*cursor)
        {
            for (Facet* facet = *cursor; facet; facet = *cursor)
            {
                ++cursor;
                if (!*cursor)
                    continue;
                if (facet->ridges)
                    qh_vertexridges_facet_Impl(vertex, facet, &ridges);
                else
                    facet->visit = g_QHullVisitId_14D4115C8 - 1;
            }
            result = ridges;
        }
    }

    if (g_QHullCheckHull_14D410C68 || g_QHullTraceLevel_14D410B54)
    {
        s32 sz = qh_setsize(result);
        g_QHullStatRidgeTot_14D411CD8 += sz;
        g_QHullStatRidgeCnt_14D411CD0++;
        if (g_QHullStatRidgeMax_14D411CE0 < sz)
            g_QHullStatRidgeMax_14D411CE0 = sz;
        if (g_QHullTraceLevel_14D410B54 >= 3)
            PrintStream_1401DBCB0(g_QHullTraceFile_14D4114A8, "qh_vertexridges: found %d ridges for v%d\n", sz, vertex->id & 0xffffffu);
    }
    return result;
}
