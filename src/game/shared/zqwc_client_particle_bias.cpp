// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
extern "C" double fabs(double);
#pragma intrinsic(fabs)

namespace ClientParticleBias
{
struct Settings
{
    struct Methods
    {
        void* pad[49];
        int (*attribute)(Settings*);
    }* methods;
    byte pad[0x7c];
    float lo,hi,offset,exponent;
    bool flip;
};
extern "C" const float g_Random_14131BD50[4096];
extern "C" __declspec(noalias) float powf(float,float);
struct Context
{
    byte pad[0x228];
    float* data[25];
    size_t strides[25];
    byte pad2[0x348];
    unsigned cursor;
    unsigned seed;

    FORCEINLINE float* Attribute(int id, int i)
    {
        return data[id] + (i/4)*strides[id] + (i&3);
    }
    FORCEINLINE float Random()
    {
        unsigned index=cursor++;
        return g_Random_14131BD50[(seed+index)&4095];
    }
    FORCEINLINE float Biased(float lo,float hi,float exponent)
    {
        return powf(Random(),float(fabs(double(exponent)))) * (hi-lo) + lo;
    }
};

// @decomp va=0x140ab5750 symbol=BiasParticleAttribute_140AB5750 status=cleaned name=BiasParticleAttribute subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BiasParticleAttribute_140AB5750(Settings* self, Context* ctx, int start, int count)
{
    if (!self->flip)
    {
        while (count--)
        {
            float* target = ctx->Attribute(self->methods->attribute(self),start);
            *target = ctx->Biased(self->lo,self->hi,self->exponent) + self->offset;
            ++start;
        }
    }
    else
    {
        while (count--)
        {
            float* target = ctx->Attribute(self->methods->attribute(self),start);
            float value = ctx->Biased(self->lo,self->hi,self->exponent) + self->offset;
            float sign = ctx->Random();
            if (!(sign+sign-1.f >= 0.f))
                value = -value;
            *target = value;
            ++start;
        }
    }
}
}


