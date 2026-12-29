// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// vphysics / qhull: maximum outer vertex distance between facets.
#include "tier0/platform.h"

namespace QHullFDW3K {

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
    u8 pad00[0x10];
    double* point;    // 0x10
    u8 pad18[0x0C];
    u32 flags;        // 0x24
};

struct facetT {
    u8 pad00[0x40];
    setT* vertices;   // 0x40
};

extern "C" {
void __fastcall qh_distplane_14055B4F0_w3kfd(double* point, facetT* facet, double* dist);
extern s32 g_qh_Zdistgeom_14d411790_w3kfd;
}

} // namespace QHullFDW3K

using namespace QHullFDW3K;

// @decomp va=0x14055cb40 size=305 status=cleaned symbol=qh_maxouter_facet_w3k
extern "C" DECOMP_NOINLINE double qh_maxouter_facet_w3k(
    facetT* facet1, facetT* facet2, double* mindistp, double* maxdistp) {
    double mindist = 0.0;
    double dist = 0.0;
    if (facet1->vertices) {
        setelem_t* vp = &facet1->vertices->e[0];
        vertexT* v;
        while ((v = static_cast<vertexT*>((vp++)->p)) != nullptr) {
            v->flags &= ~0x1000000u;
        }
    }
    if (facet2->vertices) {
        setelem_t* vp = &facet2->vertices->e[0];
        vertexT* v;
        while ((v = static_cast<vertexT*>((vp++)->p)) != nullptr) {
            v->flags |= 0x1000000u;
        }
    }
    double maxdist = mindist;
    if (facet1->vertices) {
        setelem_t* vp = &facet1->vertices->e[0];
        vertexT* v;
        while ((v = static_cast<vertexT*>((vp++)->p)) != nullptr) {
            if (!(v->flags & 0x1000000u)) {
                g_qh_Zdistgeom_14d411790_w3kfd++;
                qh_distplane_14055B4F0_w3kfd(v->point, facet2, &dist);
                if (mindist > dist) {
                    mindist = dist;
                } else if (dist > maxdist) {
                    maxdist = dist;
                }
            }
        }
    }
    *mindistp = mindist;
    *maxdistp = maxdist;
    if (maxdist > -mindist) {
        return maxdist;
    }
    return -mindist;
}
