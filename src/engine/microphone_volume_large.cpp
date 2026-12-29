// Source Engine: Queries the mixer volume level for an audio channel.
#include "tier0/platform.h"

namespace
{
struct AudioVar
{
    u8 pad[0x68];
    float scale;
    int enabled;
};
struct Mixer
{
    struct Methods
    {
        void* reserved;
        bool (*get)(Mixer*, int, float*);
    }* methods;
};
}
extern "C" Mixer* g_mixer_14B3836B8;
extern "C" AudioVar* g_enabled_141746298;
extern "C" AudioVar* g_gain_141745BD8;
extern "C" int g_peak_14B383424;
extern "C" void InitMixer_1402A1FF0();

// @decomp va=0x1402a34a0 symbol=GetMixerLevel_1402A34A0 status=cleaned name=GetMixerLevel subsys=engine_core
extern "C" DECOMP_NOINLINE float GetMixerLevel_1402A34A0(int channel)
{
    auto* mixer = g_mixer_14B3836B8;
    if (!mixer && g_enabled_141746298->enabled)
    {
        InitMixer_1402A1FF0();
        mixer = g_mixer_14B3836B8;
    }
    if (!mixer)
        return 0.0f;
    if (channel == 0)
    {
        float level = 1.0f;
        mixer->methods->get(mixer, 1, &level);
        return level;
    }
    else if (channel == 1)
        return g_gain_141745BD8->scale;
    else if (channel == 3)
        return g_peak_14B383424 * (1.0f / 32768.0f);
    else if (channel == 2)
    {
        float level = 1.0f;
        mixer->methods->get(mixer, 0, &level);
        return level;
    }
    return 1.0f;
}
