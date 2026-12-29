#include "tier0/platform.h"

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct ConVar
{
    void** methods;
    byte pad[0x6c - 8];
    u32 value;
};
struct DirectSound
{
    const byte* device;
    void* window;
};
struct Options
{
    void* output;
    DirectSound* direct;
    u32 channels, rate;
    byte tail[24];
};
extern "C"
{
extern Object CommandLine_141F07600;
extern bool Ready_167208B0D;
extern ConVar* Rate_1423377B8;
extern ConVar* Channels_142336B58;
extern const byte DefaultDevice_1412D6EA0[];
extern void* Driver_1655B96F0;
extern char Error_165600B60[];
extern void* (*GetActiveWindow_141296B58)();
extern void* (*Null_141297298)();
extern void* (*Wasapi_141297250)();
extern void* (*XAudio_1412970D0)();
extern void* (*DSound_141297120)();
extern void* (*Create_141297270)(Options*);
extern int (*GetRate_141297108)(void*);
extern int (*GetChannels_141297168)(void*, int);
int ToInt_1411ADD80(const char*);
void Report_1401EAF50(int, const char*, ...);
}
static FORCEINLINE const char* Check(const char* option, const char** value = nullptr)
{
    // The command-line service must be initialized before the audio driver.
    Object* cmd = !Ready_167208B0D ? nullptr : &CommandLine_141F07600;
    return Call<0x20, const char*>(cmd, option, value);
}
}

// @decomp va=0x1409587e0 symbol=MilesInit_1409587E0 status=cleaned name=MilesInit subsys=hud_and_rui
// An unused first argument is inferred from reuse of its home slot for RBX.
extern "C" DECOMP_NOINLINE void MilesInit_1409587E0(void*)
{
    u32 rate = 0, channels = 0;
    const char* rateText = nullptr;
    if (!Check("-rate", &rateText))
        rateText = "0";
    if (ToInt_1411ADD80(rateText))
        rate = ToInt_1411ADD80(rateText);
    const char* channelText = nullptr;
    if (!Check("-channels", &channelText))
        channelText = "0";
    if (ToInt_1411ADD80(channelText))
        channels = ToInt_1411ADD80(channelText);

    u32 rateOverride = Rate_1423377B8->value;
    if (!rateOverride)
        rateOverride = rate;
    rate = rateOverride;
    u32 channelsOverride = Channels_142336B58->value;
    if (!channelsOverride)
        channelsOverride = channels;
    channels = channelsOverride;
    Options config = {};
    DirectSound direct = {};
    if (Check("-xaudio2") || Check("-xaudio"))
        config.output = XAudio_1412970D0();
    else if (Check("-nosound"))
        config.output = Null_141297298();
    else if (Check("-wasapi"))
        config.output = Wasapi_141297250();
    else if (Check("-directsound") || Check("-dsound"))
    {
        direct.device = DefaultDevice_1412D6EA0;
        direct.window = GetActiveWindow_141296B58();
        config.direct = &direct;
        config.output = DSound_141297120();
    }
    else if (Check("-rme"))
    {
        if (!rate)
            rate = 48000;
        if (!channels)
            channels = 6;
        config.output = XAudio_1412970D0();
    }

    int allowed[] = {0, 1, 2, 4, 6, 8};
    auto* it = allowed;
    while (it != allowed + 6 && s64(*it) != channels)
        ++it;
    if (it == allowed + 6)
        channels = 0;
    config.channels = channels;
    config.rate = rate;
    Driver_1655B96F0 = Create_141297270(&config);
    if (!Driver_1655B96F0)
    {
        // Scan the complete Miles diagnostic before reporting initialization failure.
        auto* end = Error_165600B60;
        while (*end)
            ++end;
        Report_1401EAF50(5, "Couldn't initialize sound.\nPlease make sure you have a sound playback device that is enabled and properly configured.\nFailed in: %s\nMiles output follows:\n%s\n", "MilesDriverCreate", Error_165600B60);
    }
    int sampleRate = GetRate_141297108(Driver_1655B96F0);
    int count = GetChannels_141297168(Driver_1655B96F0, 0);
    Call<0x80, void>(Rate_1423377B8, sampleRate);
    Call<0x80, void>(Channels_142336B58, count);
}
