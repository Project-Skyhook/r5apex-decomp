// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// vphysics / qhull: last-coordinate scaling helper.
#include "tier0/platform.h"
#include <math.h>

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
