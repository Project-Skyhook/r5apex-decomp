// QHull convex hull polyhedron geometry and IVP compact ledge helpers

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// QHull & IVP structures
// ---------------------------------------------------------------------------

struct qh_setT
{
    s32 maxsize;
    u32 _pad04;
    void* e[1];
};

struct qh_vertexT
{
    qh_vertexT* next;       // +0x00
    qh_vertexT* previous;   // +0x08
    f64* point;             // +0x10
    qh_setT* neighbors;     // +0x18
    u32 visitid;            // +0x20
    union
    {
        u32 id_and_flags;   // +0x24
        struct
        {
            u32 id : 24;
            u32 seen : 1;
            u32 seen2 : 1;
            u32 delridge : 1;
            u32 deleted : 1;
            u32 newlist : 1;
            u32 _res : 3;
        };
    };
};

struct qh_facetT;

struct qh_ridgeT
{
    qh_setT* vertices;      // +0x00
    qh_facetT* top;         // +0x08
    qh_facetT* bottom;      // +0x10
    union
    {
        u32 id_and_flags;   // +0x18
        struct
        {
            u32 id : 24;
            u32 top_flag : 1;
            u32 tested : 1;
            u32 nonconvex : 1;
            u32 _res : 5;
        };
    };
};

struct qh_facetT
{
    u64 f00;                // +0x00
    f64 furthestdist;       // +0x08
    u64 f10;                // +0x10
    f64* normal;            // +0x18
    qh_facetT* replace;     // +0x20
    f64* center;            // +0x28
    u64 f30;                // +0x30
    qh_facetT* next;        // +0x38
    qh_setT* vertices;      // +0x40
    qh_setT* ridges;        // +0x48
    qh_setT* neighbors;     // +0x50
    qh_setT* outsideset;    // +0x58
    qh_setT* coplanarset;   // +0x60
    u32 visitid;            // +0x68
    u32 id;                 // +0x6C
    union
    {
        u32 flags;          // +0x70
        struct
        {
            u32 _f0_8 : 9;
            u32 newfacet : 1;     // bit 9
            u32 visible : 1;      // bit 10
            u32 toporient : 1;    // bit 11
            u32 simplicial : 1;   // bit 12
            u32 seen : 1;         // bit 13
            u32 seen2 : 1;        // bit 14
            u32 _f15 : 1;
            u32 upperdelaunay : 1;// bit 16
            u32 _f17_25 : 9;
            u32 newmerge : 1;     // bit 26 (0x1a)
            u32 _f27_31 : 5;
        };
    };
    u32 _pad74;
};

extern "C"
{
    extern s32 qh_IStracing;
    extern void* qh_ferr;
    extern u32 qh_visit_id;
    extern qh_setT* qh_facet_mergeset;
    extern s32 qh_MERGEexact;
    extern s32 qh_POSTmerging;
    extern s32 qhstat_totmerge;
    extern s32 qhstat_maxmerge;
    extern s32 qhstat_postmerge;
    void Util_qsort(void* base, size_t num, size_t size, s32 (__cdecl* cmp)(const void*, const void*));
    s32 qh_compare_facetmerge(const void* a, const void* b);
    s32 qh_compare_facetmerge2(const void* a, const void* b);
    s32 qh_fprintf(void* fp, const char* fmt, ...);
    s32 qh_setsize(qh_setT* set);
    s32 qh_test_appendmerge(qh_facetT* f1, qh_facetT* f2);
}

// @decomp va=0x140575310 symbol=qh_getmergeset status=matched name=qh_getmergeset subsys=physics
extern "C" DECOMP_NOINLINE void qh_getmergeset(qh_facetT* facetlist)
{
    qh_setsize(qh_facet_mergeset);
    if (qh_IStracing >= 4)
        qh_fprintf(qh_ferr, "qh_getmergeset: started.\n");
    ++qh_visit_id;
    for (qh_facetT* facet = facetlist; facet && facet->next; facet = facet->next)
    {
        if (facet->newmerge)
            continue;
        facet->visitid = qh_visit_id;
        facet->newmerge = 1;
        if (facet->neighbors)
        {
            auto np = reinterpret_cast<qh_facetT**>(&facet->neighbors->e[0]);
            qh_facetT* neighbor;
            while ((neighbor = *np++) != nullptr)
                neighbor->seen = 0;
        }
        if (facet->ridges)
        {
            auto rp = reinterpret_cast<qh_ridgeT**>(&facet->ridges->e[0]);
            qh_ridgeT* ridge;
            while ((ridge = *rp++) != nullptr)
            {
                if (ridge->tested && !ridge->nonconvex)
                    continue;
                auto* neighbor = ridge->top == facet ? ridge->bottom : ridge->top;
                if (neighbor->seen)
                {
                    ridge->nonconvex = 0;
                    ridge->tested = 1;
                }
                else if (neighbor->visitid != qh_visit_id)
                {
                    ridge->nonconvex = 0;
                    ridge->tested = 1;
                    neighbor->seen = 1;
                    if (qh_test_appendmerge(facet, neighbor))
                        ridge->nonconvex = 1;
                }
            }
        }
    }
    s32 num = qh_setsize(qh_facet_mergeset);
    if (qh_MERGEexact)
    {
        Util_qsort(&qh_facet_mergeset->e[0], static_cast<size_t>(num), sizeof(void*), qh_compare_facetmerge);
    }
    else
    {
        Util_qsort(&qh_facet_mergeset->e[0], static_cast<size_t>(num), sizeof(void*), qh_compare_facetmerge2);
    }
    if (qh_POSTmerging)
    {
        qhstat_postmerge += num;
    }
    else
    {
        qhstat_totmerge += num;
        qhstat_maxmerge = (qhstat_maxmerge < num) ? num : qhstat_maxmerge;
    }
    if (qh_IStracing >= 2)
    {
        qh_fprintf(qh_ferr, "qh_getmergeset: %d merges found\n", num);
    }
}
