// @decomp-flags /fp:precise
// Source Engine C_OP_FadeOut operator initialization helper (/fp:precise).

#include "tier0/platform.h"
#include <intrin.h>

struct FadeOutOp
{
    u8     pad_00[0x70];
    float  f70;
    float  f74;
    float  f78;
    u8     f7c;
    u8     pad_7d[3];
    float  f80;
    u8     pad_84[0x0c];
    __m128 inv90;
    u8     fa0;
    u8     pad_a1[7];
    void*  fnA8;
};

extern "C" {
extern void* g_FadeOutTable_1414d1cb0[2][2][2];
}

// @decomp va=0x140acf420 symbol=C_OP_FadeOut_vfunc_1 status=cleaned name=C_OP_FadeOut::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_FadeOut_vfunc_1(FadeOutOp* self)
{
    float raw = self->f80;
    float frac = (raw == 0.0f) ? 0.5f : raw;
    if (frac < 0.01f)
        frac = 0.01f;
    else if (frac > 0.99f)
        frac = 0.99f;
    __m128 d = _mm_set1_ps(frac);
    __m128 r = _mm_rcp_ps(d);
    r = _mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(r, r), d));
    self->inv90 = _mm_sub_ps(r, _mm_set1_ps(2.0f));
    bool randExp = (self->f70 != self->f74);
    self->fa0 = randExp;
    if (randExp && self->f70 == 0.0f)
    {
        self->f74 = 0x1p-23f;
        self->f70 = 0x1p-23f;
    }
    self->fnA8 = g_FadeOutTable_1414d1cb0[randExp][self->f7c != 0][raw == 0.5f];
}
