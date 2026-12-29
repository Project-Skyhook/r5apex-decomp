// Source Engine tier1: CCvar::CallGlobalChangeCallbacks dispatches global ConVar change listeners.
#include "tier0/platform.h"

namespace
{
struct Callbacks { void** items; u8 storage[16]; int count; };
struct Registry { void* methods; Callbacks changes; Callbacks display; u8 padding[0x10]; u8 commands[8]; };
}

// @decomp va=0x140598680 symbol=ConVarSystem_CallGlobalChangeCallbacks status=cleaned name=CCvar::CallGlobalChangeCallbacks subsys=physics
extern "C" DECOMP_NOINLINE void ConVarSystem_CallGlobalChangeCallbacks(Registry* self, u8* variable, const char* previous, float number)
{
    int count = self->changes.count;
    for (int i = 0; i < count; ++i)
    {
        using Callback = void (*)(void*, const char*, float);
        Callback callback = reinterpret_cast<Callback>(self->changes.items[i]);
        callback(variable ? variable + 0x40 : nullptr, previous, number);
    }
}
