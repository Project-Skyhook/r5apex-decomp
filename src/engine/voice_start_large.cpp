// Source Engine: Starts audio voice capture and initializes channel buffers.
#include "tier0/platform.h"

namespace
{
struct VoiceVar
{
    u8 pad[0x6c];
    int enabled;
};
struct VoiceDevice
{
    struct Methods
    {
        void* pad[2];
        bool (*start)(VoiceDevice*);
        void* reserved[2];
        void (*reset)(VoiceDevice*);
    }* methods;
};
}

extern "C" bool g_started_14B383396;
extern "C" void* g_mixer_14B3836B8;
extern "C" VoiceVar* g_enabled_141746298;
struct VoiceChannel
{
    int channel;
    u8 pad[0x40a24];
    int source;
    u8 tail[4];
};
extern "C" VoiceChannel g_channels_16069FD40[2];
extern "C" VoiceDevice* g_device_14B383698;
extern "C" VoiceDevice* g_input_14B383678;
extern "C" bool g_recording_14B3836A4;
extern "C" void InitVoice_1402A1FF0();
extern "C" void ResetVoice_1402A2940();
extern "C" void UpdateVoice_1402A2D90(int, float);
extern "C" void CreateMixer_1402A4250();

// @decomp va=0x1402a3250 symbol=StartVoice_1402A3250 status=cleaned name=StartVoice subsys=engine_core
extern "C" DECOMP_NOINLINE int StartVoice_1402A3250()
{
    if (g_started_14B383396)
        return 0;
    if (!g_mixer_14B3836B8)
    {
        if (!g_enabled_141746298->enabled)
            return 0;
        InitVoice_1402A1FF0();
        if (!g_mixer_14B3836B8)
            return 0;
    }
    for (int i = 0; i < 2; ++i)
    {
        if (g_channels_16069FD40[i].channel != -1)
        {
            g_channels_16069FD40[i].channel = -1;
            g_channels_16069FD40[i].source = -1;
        }
    }
    if (g_device_14B383698)
    {
        ResetVoice_1402A2940();
        g_device_14B383698->methods->reset(g_device_14B383698);
        g_recording_14B3836A4 = false;
        if (g_input_14B383678)
            g_recording_14B3836A4 = g_input_14B383678->methods->start(g_input_14B383678);
    }
    UpdateVoice_1402A2D90(-500, 0.0f);
    g_started_14B383396 = true;
    CreateMixer_1402A4250();
    return 1;
}
