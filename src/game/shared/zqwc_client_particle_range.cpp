// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
extern "C" double fabs(double);
#pragma intrinsic(fabs)

namespace ClientParticleRange
{
struct Source
{
    struct Methods
    {
        void* pad[6];
        bool (*enabled)(Source*);
    }* methods;
};
struct Settings
{
    byte pad[0x48];
    bool fixed;
    byte reserved[15];
    Source* source;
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

extern "C" void Scale_140B14330(Context*, Settings*, float*, int);

// @decomp va=0x140aaef20 symbol=ParticleRange_140AAEF20 status=cleaned name=ParticleRange subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ParticleRange_140AAEF20(Settings* self, int id, float lo, float hi,
                                                        float exponent, Context* ctx, int first, int count, float scale)
{
    if (!self->fixed)
    {
        float factor;
        if (self->source->methods->enabled(self->source))
            factor = 1.f;
        else
            Scale_140B14330(ctx,self,&factor,0);
        lo *= factor;
        hi *= factor;
    }
    if (scale == 0.f)
        scale = 1.f;
    if (exponent == 1.f)
    {
        while (count--)
        {
            float* target = ctx->Attribute(id,first);
            *target = ((hi-lo)*ctx->Random()+lo)*scale;
            ++first;
        }
    }
    else
    {
        while (count--)
        {
            float* target = ctx->Attribute(id,first);
            *target = ctx->Biased(lo,hi,exponent)*scale;
            ++first;
        }
    }
}
}

