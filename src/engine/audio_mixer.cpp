#include <string.h>
// @decomp-flags /O2 /Os
#include "tier0/platform.h"
#include "tier0/sized_delete.h"

namespace
{
struct Mixer
{
    void** methods;
    void* handle;
    byte reserved[16];
    void* lines;
    void* controls;
    void* values;
    void* details;
    int count;
};
static_assert(sizeof(Mixer) == 0x48, "Mixer size");

extern "C" void* g_AudioMixer_14133C1F0[];
extern "C" void* g_BaseMixer_14133C1C8[];
extern "C" __declspec(dllimport) u32 __stdcall mixerClose(void*);
}

// @decomp va=0x1402a37a0 symbol=AudioMixer_Destroy status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE Mixer* AudioMixer_Destroy(Mixer* self, unsigned flags)
{
    self->methods = g_AudioMixer_14133C1F0;
    void* handle = self->handle;
    if (handle)
    {
        mixerClose(handle);
        static_cast<void* volatile&>(self->handle) = nullptr;
    }
    static_cast<void* volatile&>(self->handle) = nullptr;
    memset(&self->lines, 0, sizeof(self->lines));
    static_cast<void* volatile&>(self->controls) = nullptr;
    static_cast<void* volatile&>(self->values) = nullptr;
    static_cast<void* volatile&>(self->details) = nullptr;
    static_cast<volatile int&>(self->count) = 0;
    self->methods = g_BaseMixer_14133C1C8;
    if (flags & 1)
        operator_delete_sized(self, sizeof(Mixer));
    return self;
}
