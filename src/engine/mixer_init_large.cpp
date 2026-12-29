// Source Engine: Creates and initializes the engine audio mixer device.
#include "tier0/platform.h"
#include <string.h>

struct MixerControlItem
{
    unsigned id, count;
    bool enabled;
    u8 pad[3];
};
struct MixerDevice
{
    void* methods;
    void* handle;
    unsigned id, count, type, microphone;
    MixerControlItem controls[3];
};
struct MixerAllocator
{
    virtual void unused() = 0;
    virtual void* alloc(size_t bytes) = 0;
};
extern "C" MixerAllocator* g_allocator_14D40B538;
extern "C" MixerAllocator* CreateGlobalMemAlloc_140462930();
extern "C" void* g_mixerMethods_14133C1F0[];
extern "C" MixerDevice* g_mixer_14B3836B8;
extern "C" void InitMixer_1402A3820(MixerDevice*);

// @decomp va=0x1402a4250 symbol=CreateMixer_1402A4250 status=cleaned name=CreateMixer subsys=engine_core
extern "C" DECOMP_NOINLINE void CreateMixer_1402A4250()
{
    if (g_mixer_14B3836B8)
        return;
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    auto* mixer = static_cast<MixerDevice*>(g_allocator_14D40B538->alloc(sizeof(MixerDevice)));
    if (mixer)
    {
        mixer->methods = g_mixerMethods_14133C1F0;
        mixer->id = ~0u;
        mixer->handle = nullptr;
        memset(mixer->controls, 0, sizeof(mixer->controls));
        InitMixer_1402A3820(mixer);
    }
    else
        mixer = nullptr;
    g_mixer_14B3836B8 = mixer;
}
