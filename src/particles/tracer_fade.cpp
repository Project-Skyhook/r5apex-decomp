// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct FadeKillOp
{
    byte reserved[0x78];
    float fadeInStart, fadeInEnd;
    float fadeOutStart, fadeOutEnd;
    float inverseFadeIn, inverseFadeOut;
};

static FORCEINLINE void Swap(float& a, float& b)
{
    float temp = a;
    a = b;
    b = temp;
}
}

// @decomp va=0x140ace420 symbol=C_OP_FadeAndKillForTracers_vfunc_1 status=cleaned name=C_OP_FadeAndKillForTracers::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_FadeAndKillForTracers_vfunc_1(FadeKillOp* self)
{
    if (self->fadeInStart > self->fadeInEnd)
        self->fadeInEnd = self->fadeInStart;
    if (self->fadeOutStart > self->fadeOutEnd)
        self->fadeOutEnd = self->fadeOutStart;
    if (self->fadeInStart > self->fadeOutStart)
        Swap(self->fadeInStart, self->fadeOutStart);
    if (self->fadeOutEnd < self->fadeInEnd)
        Swap(self->fadeInEnd, self->fadeOutEnd);

    const float fadeInDuration = self->fadeInEnd - self->fadeInStart;
    self->inverseFadeIn = (fadeInDuration == 0.0f) ? (1.0f / FLT_EPSILON) : (1.0f / fadeInDuration);
    const float fadeOutDuration = self->fadeOutEnd - self->fadeOutStart;
    self->inverseFadeOut = (fadeOutDuration == 0.0f) ? (1.0f / FLT_EPSILON) : (1.0f / fadeOutDuration);
}
