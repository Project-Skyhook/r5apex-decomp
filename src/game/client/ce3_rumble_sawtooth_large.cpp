#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: BuildSawtooth.
// ---------------------------------------------------------------------------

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

// @decomp va=0x1406c5e80 symbol=BuildSawtooth_1406C5E80 status=cleaned name=BuildSawtooth subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildSawtooth_1406C5E80(Samples* output, const WaveParams* p)
{
    int period = int(30.0f / p->frequency);
    float step = (p->high - p->low) / period;
    float value = p->low;
    for (int i = 0; i < 30; ++i)
    {
        if (p->left)
            output->left[i] = value;
        else
            output->right[i] = value;
        value += step;
        if (value > p->high)
            value = p->low;
    }
}
