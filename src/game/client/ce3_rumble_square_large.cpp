// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"

namespace
{
struct WaveParams
{
    float frequency, amplitude;
    bool left;
    float high, low;
};
struct Samples
{
    float left[30], right[30];
};
}

// @decomp va=0x1406c60b0 symbol=BuildSquareWave_1406C60B0 status=matched name=sub_1406c60b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildSquareWave_1406C60B0(Samples* output, const WaveParams* p)
{
    int halfPeriod = int(30.0f / (p->frequency * 2.0f));
    int i = 0;
    while (i < 30)
    {
        for (int j = 0; j < halfPeriod; ++j)
        {
            if (p->left)
                output->left[i++] = p->low;
            else
                output->right[i++] = p->low;
        }
        for (int j = 0; j < halfPeriod; ++j)
        {
            if (p->left)
                output->left[i++] = p->high;
            else
                output->right[i++] = p->high;
        }
    }
}
