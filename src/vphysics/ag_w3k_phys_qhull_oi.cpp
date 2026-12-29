// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// vphysics / qhull: outer and inner plane distance bounds.
#include "tier0/platform.h"
#include <math.h>

namespace QHullOIW3K {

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
};

struct facetT {
    u8 pad00[0x08];
    double maxoutside;// 0x08
    u8 pad10[0x30];
    setT* vertices;   // 0x40
};

extern "C" {
void __cdecl qh_fprintf_1401DBCB0_w3koi(void* fp, const char* fmt, ...);
void __fastcall qh_distplane_14055B4F0_w3koi(double* point, facetT* facet, double* dist);

extern s32 g_qh_IStracing_14d410b54_w3koi;
extern void* g_qh_fout_14d4114a8_w3koi;
extern s32 g_qh_hull_dim_14d410d30_w3koi;
extern double g_qh_DISTround_14d4111a8_w3koi;
extern s32 g_qh_KEEPinside_or_outer_14d411568_w3koi;
extern double g_qh_max_outside_14d411570_w3koi;
extern double g_qh_JOGGLEmax_14d411560_w3koi;
extern double g_qh_min_vertex_14d411580_w3koi;
extern s32 g_qh_Zdistouter_14d4118a8_w3koi;
}

} // namespace QHullOIW3K

using namespace QHullOIW3K;

// @decomp va=0x14055ffe0 size=397 status=cleaned symbol=qh_outerinner_w3k
extern "C" DECOMP_NOINLINE void qh_outerinner_w3k(facetT* facet, double* outerplane, double* innerplane) {
    double dist;
    double big = 8.988465674311579e+307;
    if (outerplane) {
        if (facet && g_qh_KEEPinside_or_outer_14d411568_w3koi) {
            dist = facet->maxoutside + g_qh_DISTround_14d4111a8_w3koi;
        } else {
            dist = (g_qh_DISTround_14d4111a8_w3koi > g_qh_max_outside_14d411570_w3koi)
                       ? g_qh_DISTround_14d4111a8_w3koi
                       : g_qh_max_outside_14d411570_w3koi;
            dist += g_qh_DISTround_14d4111a8_w3koi;
            if (g_qh_IStracing_14d410b54_w3koi >= 4) {
                qh_fprintf_1401DBCB0_w3koi(
                    g_qh_fout_14d4114a8_w3koi,
                    "qh_maxouter: max distance from facet to outer plane is %2.2g max_outside is %2.2g\n",
                    dist, g_qh_max_outside_14d411570_w3koi);
            }
        }
        *outerplane = dist;
        if (g_qh_JOGGLEmax_14d411560_w3koi < big) {
            *outerplane = dist + g_qh_JOGGLEmax_14d411560_w3koi * sqrt(static_cast<double>(g_qh_hull_dim_14d410d30_w3koi));
        }
    }
    if (innerplane) {
        double minv;
        if (facet) {
            minv = 1.7976931348623157e+308;
            if (facet->vertices) {
                setelem_t* vp = &facet->vertices->e[0];
                vertexT* v;
                while ((v = static_cast<vertexT*>((vp++)->p)) != nullptr) {
                    double d;
                    g_qh_Zdistouter_14d4118a8_w3koi++;
                    qh_distplane_14055B4F0_w3koi(v->point, facet, &d);
                    if (d < minv) {
                        minv = d;
                    }
                }
            }
        } else {
            minv = g_qh_min_vertex_14d411580_w3koi;
        }
        minv -= g_qh_DISTround_14d4111a8_w3koi;
        *innerplane = minv;
        if (g_qh_JOGGLEmax_14d411560_w3koi < big) {
            *innerplane = minv - g_qh_JOGGLEmax_14d411560_w3koi * sqrt(static_cast<double>(g_qh_hull_dim_14d410d30_w3koi));
        }
    }
}
