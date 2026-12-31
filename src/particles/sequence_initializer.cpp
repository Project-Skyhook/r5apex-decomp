// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Settings
{
    byte pad[0x78];
    int lo, hi;
    bool shuffle, sequential;
};
struct State
{
    int index;
    int values[256];
};
extern "C" const float g_Random_14131BD50[4096];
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
        return data[id] + (i / 4)*strides[id] + (i & 3);
    }
    FORCEINLINE float Random()
    {
        unsigned index = cursor++;
        return g_Random_14131BD50[(seed + index) & 4095];
    }
    FORCEINLINE int Choose(int lo, int hi)
    {
        return lo + int(float(hi - lo + 1) * Random());
    }
};

// @decomp va=0x140ab6f60 symbol=ParticleSequence_140AB6F60 status=cleaned name=ParticleSequence subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ParticleSequence_140AB6F60(Settings* selfInput, Context* ctxInput, int first, int count, int, State* state)
{
    Context* const ctx = ctxInput;
    Settings* const self = selfInput;
    if (self->shuffle || self->sequential)
    {
        while (count--)
        {
            if (state->index > self->hi)
            {
                if (self->shuffle)
                {
                    for (int j = self->hi; j > self->lo; --j)
                    {
                        int k = ctx->Choose(self->lo, j);
                        int old = state->values[j];
                        state->values[j] = state->values[k];
                        state->values[k] = old;
                    }
                }
                state->index = self->lo;
            }
            *ctx->Attribute(9, first) = float(state->values[state->index]);
            ++state->index;
            ++first;
        }
    }
    else
    {
        while (count--)
        {
            float* value = ctx->Attribute(9, first);
            *value = float(ctx->Choose(self->lo, self->hi));
            ++first;
        }
    }
}
}
