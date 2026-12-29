// Source Engine: Stops audio voice capture and tears down channel buffers.
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace
{
struct VoiceDevice
{
    struct Methods
    {
        void* reserved;
        void (*stop)(VoiceDevice*);
        void (*release)(VoiceDevice*);
    }* methods;
};
struct VoiceChannel
{
    int channel;
    u8 pad[0xac7c];
    VoiceDevice* decoder;
    u8 reserved[0x35da0];
    int source;
    u8 tail[4];
};
static_assert(sizeof(VoiceChannel) == 0x40a30, "Voice channel stride");
}
extern "C" VoiceChannel g_channels_16069FD40[2];
extern "C" bool g_initialized_14B383392;
extern "C" VoiceDevice* g_device_14B383698;
extern "C" VoiceDevice* g_input_14B383678;
extern "C" HMODULE g_module_14B383680;
extern "C" void ResetVoice_1402A2940();

// @decomp va=0x1402a2320 symbol=ShutdownVoice_1402A2320 status=cleaned name=ShutdownVoice subsys=engine_core
extern "C" DECOMP_NOINLINE void ShutdownVoice_1402A2320()
{
    if (!g_initialized_14B383392)
        return;
    for (int i = 0; i < 2; ++i)
    {
        if (g_channels_16069FD40[i].channel != -1)
        {
            g_channels_16069FD40[i].channel = -1;
            g_channels_16069FD40[i].source = -1;
        }
    }
    ResetVoice_1402A2940();
    constexpr int stride = sizeof(VoiceChannel);
    for (int i = 0; i < 2 * stride; i += stride)
    {
        auto* base = reinterpret_cast<u8*>(g_channels_16069FD40);
        auto& decoder = reinterpret_cast<VoiceChannel*>(base + i)->decoder;
        if (decoder)
        {
            decoder->methods->release(decoder);
            decoder = nullptr;
        }
    }
    if (g_device_14B383698)
    {
        g_device_14B383698->methods->release(g_device_14B383698);
        g_device_14B383698 = nullptr;
    }
    if (g_module_14B383680)
    {
        FreeLibrary(g_module_14B383680);
        g_module_14B383680 = nullptr;
    }
    if (g_input_14B383678)
    {
        g_input_14B383678->methods->stop(g_input_14B383678);
        g_input_14B383678 = nullptr;
    }
    g_initialized_14B383392 = false;
}
