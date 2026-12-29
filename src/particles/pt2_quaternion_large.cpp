// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: dQtoR implementation.
#include "tier0/platform.h"

// @decomp va=0x140f797a0 symbol=dQtoR_140F797A0 status=cleaned name=dQtoR subsys=particles
extern "C" DECOMP_NOINLINE void dQtoR_140F797A0(const float* q, float* matrix)
{
    float xx = 2.0f * q[1] * q[1];
    float yy = 2.0f * q[2] * q[2];
    float zz = 2.0f * q[3] * q[3];

    matrix[0] = 1.0f - yy - zz;
    matrix[1] = 2.0f * (q[1] * q[2] - q[0] * q[3]);
    matrix[2] = 2.0f * (q[1] * q[3] + q[0] * q[2]);

    matrix[4] = 2.0f * (q[1] * q[2] + q[0] * q[3]);
    matrix[5] = 1.0f - xx - zz;
    matrix[6] = 2.0f * (q[2] * q[3] - q[0] * q[1]);

    matrix[8] = 2.0f * (q[1] * q[3] - q[0] * q[2]);
    matrix[9] = 2.0f * (q[2] * q[3] + q[0] * q[1]);
    matrix[10] = 1.0f - xx - yy;
}
