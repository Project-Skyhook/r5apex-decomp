#include "tier0/platform.h"
#include <stddef.h>

// Verify the consistency of hull facets, vertices and their neighbor sets.

namespace QhCheckPolygon
{
struct setelem_t
{
    union
    {
        void* p;
        int i;
    };
};

// A full set ends with a null slot. Otherwise the last slot holds the count plus one.
struct setT
{
    int maxsize;
    u32 pad04;
    setelem_t e[];
};

struct vertexT
{
    vertexT* next;     // 0x00
    vertexT* previous; // 0x08
    void* point;       // 0x10
    setT* neighbors;   // 0x18
    int visitid;       // 0x20
    u32 id : 24;       // 0x24
    u32 seen : 1;      // bit 24 (0x18)
    u32 reserved : 2;
    u32 skipNeighbors : 1;
};

struct facetT
{
    u8 pad00[0x38];
    facetT* next;     // 0x38
    setT* vertices;   // 0x40
    setT* ridges;     // 0x48
    setT* neighbors;  // 0x50
    setT* outsideset; // 0x58
    u8 pad60[0x0c];
    int id;    // 0x6c
    u32 flags; // 0x70 (0x400 = visible, 0x1000 = simplicial)
};

static_assert(offsetof(vertexT, neighbors) == 0x18, "vertex neighbor set");
static_assert(offsetof(facetT, flags) == 0x70, "facet flags");
static_assert(offsetof(setT, e) == 8, "set header");

extern "C"
{
    extern int g_qh_IStracing_14d410b54;
    extern int g_qh_checkOutside_14d410b0c;
    extern int g_qh_onlyGood_14d410bb0;
    extern int g_qh_hull_dim_14d410d30;
    extern void* g_qh_first_point_14d410d40;
    extern int g_qh_VERTEXneighbors_14d411164;
    extern int g_qh_narrow_14d4111f8;
    extern void* g_qh_traceStream_14d4114a8;
    extern facetT* g_qh_facet_list_14d4114c8;
    extern facetT* g_qh_facet_next_14d4114d8;
    extern facetT* g_qh_newfacet_list_14d4114e0;
    extern facetT* g_qh_visible_list_14d4114e8;
    extern int g_qh_num_visible_14d4114f0;
    extern vertexT* g_qh_vertex_list_14d411510;
    extern vertexT* g_qh_newvertex_list_14d411520;
    extern int g_qh_num_facets_14d411528;
    extern int g_qh_num_vertices_14d41152c;
    extern int g_qh_visit_id_14d4115cc;
    extern setT* g_qh_del_vertices_14d4115f8;
    extern void* g_qh_ferr_14d4116d0;

    void qh_fprintf_1401dbcb0(void* fp, const char* fmt, ...);
    void qh_fprintf_err_14058a1c0(const char* fmt, ...);
    [[noreturn]] void qh_errexit_140588280(int exitcode, void* facet, void* ridge);
    int qh_setsize_call_1405845c0(setT* set);
    void qh_setprint_140584480(void* fp, const char* str, setT* set);
    void qh_checkfacet_14057edf0(facetT* facet, int newmerge, int* waserrorp);
    int qh_pointid_14057d980(void* point);
    void qh_printLists_140583670();
}

static FORCEINLINE int qh_setsize(setT* set)
{
    if (!set)
        return 0;
    int maxsize = set->maxsize;
    int size = set->e[maxsize].i;
    if (size)
    {
        --size;
        if (size > maxsize)
        {
            qh_fprintf_err_14058a1c0(
                "qhull internal error (qh_setsize): current set size %d is greater than maximum size %d\n",
                size, maxsize);
            qh_setprint_140584480(g_qh_ferr_14d4116d0, "set: ", set);
            qh_errexit_140588280(5, nullptr, nullptr);
        }
    }
    else
        size = maxsize;
    return size;
}

static FORCEINLINE void qh_setcheck(setT* set, const char* tname, int id)
{
    if (!set)
        return;
    int maxsize = set->maxsize;
    int size = set->e[maxsize].i;
    int actsize = size ? size - 1 : maxsize;
    if (actsize > maxsize || !maxsize)
    {
        qh_fprintf_err_14058a1c0(
            "qhull internal error (qh_setcheck): actual size %d of %s%d is greater than max size %d\n", actsize,
            tname, id, maxsize);
    }
    else if (set->e[actsize].p)
    {
        qh_fprintf_err_14058a1c0(
            "qhull internal error (qh_setcheck): %s%d (size %d max %d) is not null terminated.\n", tname, id,
            maxsize, actsize - 1);
    }
    else
        return;
    qh_setprint_140584480(g_qh_ferr_14d4116d0, "ERRONEOUS", set);
    qh_errexit_140588280(5, nullptr, nullptr);
}
} // namespace QhCheckPolygon

// @decomp va=0x14057fa40 symbol=Qhull_CheckPolygon_14057FA40 status=cleaned name=qh_checkpolygon subsys=physics
extern "C" DECOMP_NOINLINE void Qhull_CheckPolygon_14057FA40(QhCheckPolygon::facetT* facetlist)
{
    using namespace QhCheckPolygon;

    // Hull lists include a sentinel. The final node carries no facet or vertex data.
    int numfacets = 0;
    int numvertices = 0;
    int numridges = 0;
    int totvneighbors = 0;
    int totv = 0;
    int waserror = 0;
    int seen_next = 0;
    int seen_visible = 0;
    int facetError = 0;

    if (g_qh_IStracing_14d410b54 >= 1)
        qh_fprintf_1401dbcb0(g_qh_traceStream_14d4114a8, "qh_checkpolygon: check all facets from f%d\n",
                             facetlist->id);

    if (facetlist != g_qh_facet_list_14d4114c8 || g_qh_onlyGood_14d410bb0)
        seen_next = 1;

    if (facetlist)
    {
        for (facetT* facet = facetlist; facet && facet->next; facet = facet->next)
        {
            if (facet == g_qh_visible_list_14d4114e8)
                seen_visible = 1;
            if (facet->flags & 0x400)
                continue;
            if (!seen_next)
            {
                if (facet == g_qh_facet_next_14d4114d8)
                    seen_next = 1;
                else if (qh_setsize_call_1405845c0(facet->outsideset) &&
                         (!g_qh_narrow_14d4111f8 || !g_qh_checkOutside_14d410b0c))
                {
                    qh_fprintf_err_14058a1c0(
                        "qhull internal error (qh_checkpolygon): f%d has outside set before qh facet_next\n",
                        facet->id);
                    qh_errexit_140588280(5, facet, nullptr);
                }
            }
            ++numfacets;
            qh_checkfacet_14057edf0(facet, 0, &facetError);
        }
        waserror = facetError;
    }

    if (g_qh_visible_list_14d4114e8 && !seen_visible && facetlist == g_qh_facet_list_14d4114c8)
    {
        qh_fprintf_err_14058a1c0(
            "qhull internal error (qh_checkpolygon): visible list f%d no longer on facet list\n",
            g_qh_visible_list_14d4114e8->id);
        qh_printLists_140583670();
        qh_errexit_140588280(5, g_qh_visible_list_14d4114e8, nullptr);
    }

    vertexT* vertex;
    if (facetlist == g_qh_facet_list_14d4114c8)
        vertex = g_qh_vertex_list_14d411510;
    else if (facetlist == g_qh_newfacet_list_14d4114e0)
        vertex = g_qh_newvertex_list_14d411520;
    else
        vertex = nullptr;

    for (vertexT* v = vertex; v && v->next; v = v->next)
    {
        v->seen = 0;
        v->visitid = 0;
    }

    if (facetlist)
    {
        for (facetT* facet = facetlist; facet && facet->next; facet = facet->next)
        {
            if (facet->flags & 0x400)
                continue;
            if (facet->flags & 0x1000)
                numridges += g_qh_hull_dim_14d410d30;
            else
                numridges += qh_setsize_call_1405845c0(facet->ridges);
            if (facet->vertices)
            {
                setelem_t* vp = facet->vertices->e;
                while (vertexT* v = static_cast<vertexT*>(vp->p))
                {
                    ++vp;
                    ++v->visitid;
                    if (!v->seen)
                    {
                        v->seen = 1;
                        ++numvertices;
                        void* point = v->point;
                        unsigned id = v->id;
                        if (qh_pointid_14057d980(point) == -1)
                        {
                            qh_fprintf_err_14058a1c0(
                                "qhull internal error (qh_checkpolygon): unknown point %p for "
                                "vertex v%d first_point %p\n",
                                point, id, g_qh_first_point_14d410d40);
                            waserror = 1;
                        }
                    }
                }
            }
        }
    }

    g_qh_visit_id_14d4115cc += numfacets;
    if (facetlist == g_qh_facet_list_14d4114c8)
    {
        if (numfacets != g_qh_num_facets_14d411528 - g_qh_num_visible_14d4114f0)
        {
            qh_fprintf_err_14058a1c0("qhull internal error (qh_checkpolygon): actual number of facets is %d, "
                                     "cumulative facet count is %d\n",
                                     numfacets, g_qh_num_facets_14d411528 - g_qh_num_visible_14d4114f0);
            waserror = 1;
        }
        ++g_qh_visit_id_14d4115cc;
        if (g_qh_VERTEXneighbors_14d411164)
        {
            for (vertexT* v = g_qh_vertex_list_14d411510; v && v->next; v = v->next)
            {
                qh_setcheck(v->neighbors, "neighbors for v", v->id);
                if (!v->skipNeighbors)
                    totvneighbors += qh_setsize(v->neighbors);
            }
            for (facetT* facet = facetlist; facet && facet->next; facet = facet->next)
                totv += qh_setsize(facet->vertices);
            if (totvneighbors != totv)
            {
                qh_fprintf_err_14058a1c0("qhull internal error (qh_checkpolygon): vertex neighbors "
                                         "inconsistent.  Totvneighbors %d, totvertices %d\n",
                                         totvneighbors, totv);
                waserror = 1;
            }
        }
        int expectedVerts = g_qh_num_vertices_14d41152c - qh_setsize(g_qh_del_vertices_14d4115f8);
        if (numvertices != expectedVerts)
        {
            qh_fprintf_err_14058a1c0("qhull internal error (qh_checkpolygon): actual number of vertices is %d, "
                                     "cumulative vertex count is %d\n",
                                     numvertices,
                                     g_qh_num_vertices_14d41152c - qh_setsize(g_qh_del_vertices_14d4115f8));
            waserror = 1;
        }
        if (g_qh_hull_dim_14d410d30 == 2 && numvertices != numfacets)
        {
            qh_fprintf_err_14058a1c0("qhull internal error (qh_checkpolygon): #vertices %d != #facets %d\n",
                                     numvertices, numfacets);
            waserror = 1;
        }
        if (g_qh_hull_dim_14d410d30 == 3 && numvertices + numfacets - numridges / 2 != 2)
        {
            qh_fprintf_err_14058a1c0(
                "qhull internal error (qh_checkpolygon): #vertices %d + #facets %d - #edges %d != 2\n",
                numvertices, numfacets, numridges / 2);
            waserror = 1;
        }
    }
    if (waserror)
        qh_errexit_140588280(5, nullptr, nullptr);
}
