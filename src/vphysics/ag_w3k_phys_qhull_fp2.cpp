// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// vphysics / qhull: distance rounding tolerance helper.
#include "tier0/platform.h"
#include <math.h>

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
