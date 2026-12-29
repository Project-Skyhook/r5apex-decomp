// vphysics / qhull: qh_vertexneighbors.
#include "tier0/platform.h"

namespace QHullVNW3K {

struct setelem_t {
    union {
        void* p;
        s32 i;
    };
};

struct setT {
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

struct vertexT {
    u8 pad00[0x18];
    setT* neighbors;  // 0x18
    s32 visitid;      // 0x20
};

struct facetT {
    u8 pad00[0x38];
    facetT* next;     // 0x38
    setT* vertices;   // 0x40
    u8 pad48[0x28];
    u32 flags70;      // 0x70
};

extern "C" {
void __cdecl qh_fprintf_1401DBCB0_w3kvn(void* fp, const char* fmt, ...);
setT* __fastcall qh_setnew_1405841B0_w3kvn(s32 size);
void __fastcall qh_setlarger_1405840D0_w3kvn(setT** setp);

extern s32 g_qh_VERTEXneighbors_14d411164_w3kvn;
extern s32 g_qh_IStracing_14d410b54_w3kvn;
extern void* g_qh_fout_14d4114a8_w3kvn;
extern s32 g_qh_visit_id_14d4115cc_w3kvn;
extern facetT* g_qh_facet_list_14d4114c8_w3kvn;
extern s32 g_qh_hull_dim_14d410d30_w3kvn;
}

} // namespace QHullVNW3K

using namespace QHullVNW3K;

// @decomp va=0x140583970 size=318 status=cleaned symbol=qh_vertexneighbors_w3k
extern "C" DECOMP_NOINLINE void qh_vertexneighbors_w3k() {
    if (g_qh_VERTEXneighbors_14d411164_w3kvn) {
        return;
    }
    if (g_qh_IStracing_14d410b54_w3kvn >= 1) {
        qh_fprintf_1401DBCB0_w3kvn(
            g_qh_fout_14d4114a8_w3kvn,
            "qh_vertexneighbors: determining neighboring facets for each vertex\n");
    }
    g_qh_visit_id_14d4115cc_w3kvn++;
    for (facetT* facet = g_qh_facet_list_14d4114c8_w3kvn; facet && facet->next; facet = facet->next) {
        if (!(facet->flags70 & 0x400)) {
            if (facet->vertices) {
                setelem_t* vp = &facet->vertices->e[0];
                vertexT* v;
                while ((v = static_cast<vertexT*>((vp++)->p)) != nullptr) {
                    if (v->visitid != g_qh_visit_id_14d4115cc_w3kvn) {
                        v->visitid = g_qh_visit_id_14d4115cc_w3kvn;
                        v->neighbors = qh_setnew_1405841B0_w3kvn(g_qh_hull_dim_14d410d30_w3kvn);
                    }
                    s32* sizep;
                    if (!v->neighbors ||
                        *(sizep = &v->neighbors->e[v->neighbors->maxsize].i) == 0) {
                        qh_setlarger_1405840D0_w3kvn(&v->neighbors);
                        sizep = &v->neighbors->e[v->neighbors->maxsize].i;
                    }
                    setT* set = v->neighbors;
                    s32 size = *sizep;
                    set->e[size - 1].p = facet;
                    (*sizep)++;
                    set->e[size].p = nullptr;
                }
            }
        }
    }
    g_qh_VERTEXneighbors_14d411164_w3kvn = 1;
}
