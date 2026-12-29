// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: dDQfromW implementation.
#include "tier0/platform.h"

// @decomp va=0x140f79ad0 symbol=dDQfromW_140F79AD0 status=cleaned name=dDQfromW subsys=particles
extern "C" DECOMP_NOINLINE void dDQfromW_140F79AD0(const float* w, const float* q, float* __restrict dq)
{
    dq[0] = 0.5f * (-(w[0] * q[1]) - w[1] * q[2] - w[2] * q[3]);
    dq[1] = 0.5f * ( w[0] * q[0] + w[1] * q[3] - w[2] * q[2]);
    dq[2] = 0.5f * (w[1] * q[0] - w[0] * q[3] + w[2] * q[1]);
    dq[3] = 0.5f * ( w[0] * q[2] - w[1] * q[1] + w[2] * q[0]);
}
