#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SoundManager
{
    struct Methods
    {
        void* reserved[15];
        void (*SetVolume)(SoundManager*, float);
    }* methods;
};

struct MovieAudio
{
    struct Methods
    {
        void* reserved[10];
        void (*Release)(MovieAudio*, u32);
    }* methods;
};

extern "C" byte g_MovieActive_141809670;
extern "C" SoundManager* g_MovieSoundManager_14173D908;
extern "C" float g_MovieSavedVolume_14B3CB768;
extern "C" MovieAudio* g_MovieAudio_14C119A60;
extern "C" u16 g_MovieAudioHandle_14171A088;
extern "C" u32 g_MovieState_141809770;
extern "C" u32 g_MovieFlags_141809774;
extern "C" u32 g_MovieCounter_141809778;

static FORCEINLINE bool HasFlag(u32 value, int shift)
{
    return (_mm_cvtsi128_si32(_mm_cvtsi32_si128(value >> shift)) & 1) != 0;
}
}

// @decomp va=0x1402c03d0 symbol=CL_EndMovie status=cleaned name=CL_EndMovie subsys=network
extern "C" DECOMP_NOINLINE void CL_EndMovie()
{
    if (!g_MovieActive_141809670)
        return;

    auto* sound = g_MovieSoundManager_14173D908;
    sound->methods->SetVolume(sound, g_MovieSavedVolume_14B3CB768);
    const u32 flags = g_MovieFlags_141809774;
    g_MovieSavedVolume_14B3CB768 = 0.0f;
    if (HasFlag(flags, 1) || HasFlag(flags, 3))
    {
        auto* audio = g_MovieAudio_14C119A60;
        audio->methods->Release(audio, g_MovieAudioHandle_14171A088);
        g_MovieAudioHandle_14171A088 = 0xffff;
    }
    g_MovieActive_141809670 = 0;
    g_MovieState_141809770 = 0;
    g_MovieFlags_141809774 = 5;
    g_MovieCounter_141809778 = 0x32;
}
