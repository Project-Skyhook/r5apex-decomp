// Source Engine: Sets per-channel voice gain level and synchronizes the audio mixer.

#include "tier0/platform.h"

namespace
{
struct Mixer
{
    struct Methods
    {
        void* pad[2];
        void (*set)(Mixer*, int, float);
    }* methods;
};
struct VoiceVar
{
    struct Methods
    {
        void* pad[15];
        void (*set)(VoiceVar*, float);
    }* methods;
    u8 reserved[0x60];
    float value;
};
struct VoiceChannel
{
    int channel;
    u8 pad[0xac84];
    int samples;
    float target, rate;
    int state[3];
    float gain, left, right;
    int block, offset;
    u8 tail[0x35d7c];
};
static_assert(sizeof(VoiceChannel) == 0x40a30, "Voice channel stride");
}
extern "C" VoiceChannel g_channels_16069FD40[2];
extern "C" Mixer* g_mixer_14B3836B8;
extern "C" VoiceVar* g_gain_141745BD8;
extern "C" VoiceVar* g_rate_141745A98;
extern "C" VoiceVar* g_target_1417468B8;

// @decomp va=0x1402a3350 symbol=SetVoiceLevel_1402A3350 status=cleaned name=SetVoiceLevel_1402A3350 subsys=engine_core
extern "C" DECOMP_NOINLINE void SetVoiceLevel_1402A3350(int channel, float level)
{
    auto* mixer = g_mixer_14B3836B8;
    if (!mixer)
        return;
    if (channel == 0)
        mixer->methods->set(mixer, 1, level);
    else if (channel == 2)
        mixer->methods->set(mixer, 0, level);
    else if (channel == 1)
    {
        g_gain_141745BD8->methods->set(g_gain_141745BD8, level);
        for (int i = 0; i < 2; ++i)
        {
            auto& voice = g_channels_16069FD40[i];
            if (voice.channel <= -1)
                continue;
            float gain = g_gain_141745BD8->value;
            float rate = g_rate_141745A98->value;
            float target = g_target_1417468B8->value;
            voice.target = target;
            voice.rate = rate;
            voice.gain = gain;
            voice.samples = 128;
            voice.state[2] = voice.state[1] = voice.state[0] = 0;
            voice.right = voice.left = 1.0f;
            voice.block = 128;
            voice.offset = 0;
        }
    }
}
