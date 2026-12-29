// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <math.h>

// --- Merged from vphysics_ops_fpprecise_6.cpp ---
namespace ag_u0 {
// vphysics / qhull: last-coordinate scaling helper.

namespace QHullW3KFP {

extern "C" {
void __cdecl QHull_PrintFunc_14058A1C0_w3kqh(const char* fmt, ...);
void __cdecl qh_fprintf_1401DBCB0_w3kqh(void* fp, const char* fmt, ...);
__declspec(noreturn) void __fastcall qh_errexit_nr_140588280_w3kqh(s32 exitcode, void* facet, void* ridge);

extern void* g_qh_fout_14d4114a8_w3kqh;
extern s32 g_qh_IStracing_14d410b54_w3kqh;
extern double g_qh_MINdenom_14d4111d0_w3kqh;
extern double g_qh_last_low_14d411638_w3kqh;
extern double g_qh_last_high_14d411640_w3kqh;
extern double g_qh_last_newhigh_14d411648_w3kqh;
}

} // namespace QHullW3KFP

using namespace QHullW3KFP;

// @decomp va=0x140560a30 size=387 status=cleaned symbol=qh_scalelast_w3k
extern "C" DECOMP_NOINLINE void qh_scalelast_w3k(double* points, s32 numpoints, s32 dim, double low, double high, double newhigh) {
    if (g_qh_IStracing_14d410b54_w3kqh >= 4) {
        qh_fprintf_1401DBCB0_w3kqh(
            g_qh_fout_14d4114a8_w3kqh,
            "qh_scalelast: scale last coordinate from [%2.2g, %2.2g] to [0,%2.2g]\n",
            low, high, newhigh);
    }
    double width = high - low;
    g_qh_last_low_14d411638_w3kqh = low;
    g_qh_last_high_14d411640_w3kqh = high;
    g_qh_last_newhigh_14d411648_w3kqh = newhigh;
    double mindenom = g_qh_MINdenom_14d4111d0_w3kqh;
    double ratio;
    if (newhigh < mindenom && newhigh > -mindenom) {
        if (!(fabs(newhigh) < fabs(width))) {
            goto err;
        }
    } else {
        ratio = width / newhigh;
        if (!(ratio > mindenom) && !(-mindenom > ratio)) {
            goto err;
        }
    }
    {
        double scale = newhigh / width;
        double shift = -(low * newhigh) / width;
        double* p = points + dim - 1;
        for (s32 i = numpoints; i != 0; i--) {
            *p = scale * (*p) + shift;
            p += dim;
        }
        return;
    }
err:
    QHull_PrintFunc_14058A1C0_w3kqh(
        "qhull input error: last coordinate's new bounds [0, %2.2g] too wide for\nexisting bounds [%2.2g, %2.2g] with width %2.2g\n",
        newhigh, low, high, width);
    qh_errexit_nr_140588280_w3kqh(1, nullptr, nullptr);
}
} // namespace ag_u0

// --- Merged from vphysics_ops_fpprecise_7.cpp ---
namespace ag_u1 {
// vphysics / qhull: distance rounding tolerance helper.

namespace QHullFP2W3K {

extern "C" {
void __cdecl qh_fprintf_1401DBCB0_w3kqf(void* fp, const char* fmt, ...);
extern s32 g_qh_IStracing_14d410b54_w3kqf;
extern void* g_qh_fout_14d4114a8_w3kqf;
}

} // namespace QHullFP2W3K

using namespace QHullFP2W3K;

// @decomp va=0x14055e9f0 size=159 status=cleaned symbol=qh_distround_w3k
extern "C" DECOMP_NOINLINE double qh_distround_w3k(s32 dimension, double maxabs, double maxsumabs) {
    double maxdistsum = sqrt(static_cast<double>(dimension)) * maxabs;
    if (maxsumabs < maxdistsum) {
        maxdistsum = maxsumabs;
    }
    double distround = (static_cast<double>(dimension) * maxdistsum * 1.01 + maxabs) * 2.220446049250313e-16;
    if (g_qh_IStracing_14d410b54_w3kqf >= 4) {
        qh_fprintf_1401DBCB0_w3kqf(
            g_qh_fout_14d4114a8_w3kqf,
            "qh_distround: %2.2g maxabs %2.2g maxsumabs %2.2g maxdistsum %2.2g\n",
            distround, maxabs, maxsumabs, maxdistsum);
    }
    return distround;
}
} // namespace ag_u1

// --- Merged from vphysics_ops_fpprecise_8.cpp ---
namespace ag_u2 {
// vphysics / qhull: outer and inner plane distance bounds.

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
} // namespace ag_u2

// --- Merged from vphysics_ops_fpprecise_9.cpp ---
namespace ag_u3 {
// vphysics / ivp: IVP_U_Point::normize.

struct IVP_U_Point {
    float k[3];
};

// @decomp va=0x140589b40 size=163 status=cleaned symbol=IVP_U_Point_normize_w3l
extern "C" DECOMP_NOINLINE s32 IVP_U_Point_normize_w3l(IVP_U_Point* self) {
    float qlen = self->k[0] * self->k[0] + self->k[1] * self->k[1] + self->k[2] * self->k[2];
    if (qlen < 1e-10f) {
        return 0;
    }
    float invLen = 1.0f / sqrtf(qlen);
    self->k[0] *= invLen;
    self->k[1] *= invLen;
    self->k[2] *= invLen;
    return 1;
}
} // namespace ag_u3
