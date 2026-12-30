#include "game/server/entity_output_variant.h"
#include "game/server/entity_slot_handle.h"

namespace
{
using EntityOutput::Variant;
using Think = void (*)(byte*);
struct Globals
{
    byte pad[0x10];
    float current;
    byte gap[0x30];
    float interval;
};
extern "C" Globals* globals_14D4EC368;
extern "C" void Fire_140D0D140(void*, Variant, byte*, byte*, float);
extern "C" void ResetTrigger_140E29A60(byte*);
extern "C" void RemoveEntity_140E0FF80(byte*);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);
}

// @decomp va=0x140e29900 size=338 symbol=ActivateTrigger_140E29900 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ActivateTrigger_140E29900(byte* self, byte* activator)
{
    int tick = *reinterpret_cast<int*>(self + 0xc4);
    float time = tick == -1 ? -1.f : float(tick) * globals_14D4EC368->interval;
    if (time > globals_14D4EC368->current)
        return;
    auto& handle = *reinterpret_cast<ServerHandles::SlotHandle*>(self + 0xb60);
    handle.index = activator ? *reinterpret_cast<u32*>(activator + 8) : ~0u;
    byte* source = handle.Resolve();
    Variant value;
    Fire_140D0D140(self + 0xce0, value, source, self, 0.f);
    float wait = *reinterpret_cast<float*>(self + 0xb18);
    if (wait > 0.f)
    {
        *reinterpret_cast<Think*>(self + 0x38) = ResetTrigger_140E29A60;
        SetNextThink_140B5CEC0(self, wait + globals_14D4EC368->current, nullptr);
    }
    else
    {
        Globals* g = globals_14D4EC368;
        *reinterpret_cast<Think*>(self + 0x490) = nullptr;
        SetNextThink_140B5CEC0(self, g->current + 0.1f, nullptr);
        *reinterpret_cast<Think*>(self + 0x38) = RemoveEntity_140E0FF80;
    }
}
