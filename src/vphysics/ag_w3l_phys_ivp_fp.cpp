// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// vphysics / ivp: IVP_U_Point::normize.
#include "tier0/platform.h"
#include <math.h>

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
