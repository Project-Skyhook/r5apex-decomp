// Client entities: initializes the table of controller rumble waveform patterns.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ClientRumble
{
struct Wave
{
    float frequency, scale;
    bool first;
    float high, low;

    FORCEINLINE Wave(bool left, float level, float rate = 1.0f)
        : frequency(rate), scale(1.0f), first(left), high(level), low(0.0f) {}
};

struct Pattern
{
    float first[30], second[30];
    int count;
};

extern "C" Pattern Patterns_16447AE5C[29];
extern "C" bool Initialized_16447CA04;

struct Motor
{
    byte reserved[8];
    int state;
    bool active;
    byte pad[7];
};
extern "C" Motor Motors_16447AE20[3];

static DECOMP_NOINLINE void FillChannels_1406C6290(Pattern* output, const Wave& wave)
{
    for (int i = 0; i < 30; ++i)
    {
        if (wave.first)
            output->first[i] = wave.high;
        else
            output->second[i] = wave.high;
    }
}
extern "C" void BuildSquareWave_1406C60B0(Pattern*, const Wave&);
static DECOMP_NOINLINE void BuildSawtooth_1406C5E80(Pattern* output, const Wave& wave)
{
    int period = int(30.0f / wave.frequency);
    float step = (wave.high - wave.low) / period;
    float value = wave.low;
    for (int i = 0; i < 30; ++i)
    {
        if (wave.first)
            output->first[i] = value;
        else
            output->second[i] = value;
        value += step;
        if (value > wave.high)
            value = wave.low;
    }
}

extern "C" void FadeChannels_1406C5CE0(Pattern*);
}
using namespace ClientRumble;

// @decomp va=0x1406c65a0 symbol=InitRumblePatterns status=cleaned name=InitRumblePatterns subsys=client_entities
extern "C" DECOMP_NOINLINE void InitRumblePatterns()
{
    Initialized_16447CA04 = true;
    for (int i = 0; i < 3; ++i)
    {
        Motors_16447AE20[i].active = false;
        Motors_16447AE20[i].state = 0;
    }
    auto& patterns = Patterns_16447AE5C;
    for (int i = 0; i < 29; ++i)
        patterns[i].count = 30;

    FillChannels_1406C6290(&patterns[11], Wave(false, 0.15f));
    FillChannels_1406C6290(&patterns[1], Wave(false, 0.6f));
    patterns[1].count = 1;

    FillChannels_1406C6290(&patterns[3], Wave(true, 0.1f));
    FillChannels_1406C6290(&patterns[3], Wave(false, 0.3f));
    patterns[3].count = 1;

    FillChannels_1406C6290(&patterns[4], Wave(true, 0.5f));
    FillChannels_1406C6290(&patterns[4], Wave(false, 0.3f));
    patterns[4].count = 1;

    FillChannels_1406C6290(&patterns[7], Wave(true, 0.5f));
    for (int i = 0; i < 5; ++i)
        patterns[7].first[i] *= i * 0.2f;
    FillChannels_1406C6290(&patterns[7], Wave(false, 0.7f));
    patterns[7].count = 7;

    for (int i = 0; i < 5; ++i)
        patterns[7].second[i] *= i * 0.2f;
    FillChannels_1406C6290(&patterns[2], Wave(true, 0.75f));
    FillChannels_1406C6290(&patterns[2], Wave(false, 0.75f));
    patterns[2].count = 2;

    FillChannels_1406C6290(&patterns[5], Wave(true, 0.7f));
    FillChannels_1406C6290(&patterns[5], Wave(false, 0.7f));
    patterns[5].count = 3;

    FillChannels_1406C6290(&patterns[6], Wave(true, 1.0f));
    FillChannels_1406C6290(&patterns[6], Wave(false, 1.0f));
    patterns[6].count = 3;

    FillChannels_1406C6290(&patterns[8], Wave(false, 0.3f));
    FadeChannels_1406C5CE0(&patterns[8]);
    patterns[8].count = 6;

    FillChannels_1406C6290(&patterns[20], Wave(false, 0.25f));
    patterns[20].count = 4;

    FillChannels_1406C6290(&patterns[22], Wave(true, 0.2f));
    BuildSquareWave_1406C60B0(&patterns[22], Wave(false, 0.25f, 6.0f));
    FillChannels_1406C6290(&patterns[9], Wave(false, 0.35f));
    FadeChannels_1406C5CE0(&patterns[9]);
    patterns[9].count = 4;

    FillChannels_1406C6290(&patterns[10], Wave(false, 0.4f));
    BuildSawtooth_1406C5E80(&patterns[10], Wave(true, 0.5f, 12.0f));
    FillChannels_1406C6290(&patterns[12], Wave(true, 1.0f));
    FillChannels_1406C6290(&patterns[13], Wave(false, 1.0f));
    FillChannels_1406C6290(&patterns[14], Wave(true, 1.0f));
    FillChannels_1406C6290(&patterns[14], Wave(false, 1.0f));
    FillChannels_1406C6290(&patterns[18], Wave(false, 0.5f));
    FillChannels_1406C6290(&patterns[18], Wave(true, 0.5f));
    patterns[18].count = 3;

    FillChannels_1406C6290(&patterns[19], Wave(false, 0.3f));
    FillChannels_1406C6290(&patterns[19], Wave(true, 0.3f));
    patterns[19].count = 2;

    FillChannels_1406C6290(&patterns[25], Wave(true, 0.3f));
    patterns[25].count = 2;

    FillChannels_1406C6290(&patterns[26], Wave(false, 0.3f));
    patterns[26].count = 2;

    FillChannels_1406C6290(&patterns[28], Wave(true, 1.0f));
    FillChannels_1406C6290(&patterns[28], Wave(false, 1.0f));
    BuildSquareWave_1406C60B0(&patterns[27], Wave(true, 0.25f, 4.0f));
    BuildSquareWave_1406C60B0(&patterns[27], Wave(false, 0.25f, 4.0f));
    patterns[27].count = 6;
}

