#include "tier0/platform.h"

namespace
{
struct ServerGlobals
{
    byte pad[0x10];
    float curtime;
};

struct TimedEntity
{
    byte pad[0x38];
    void (*think)(TimedEntity*);
    byte gap[0xb10 - 0x40];
    bool active;
    byte gap2[0xb58 - 0xb11];
    float startTime;
};

extern "C" ServerGlobals* g_pGlobals_14D4EC368;
extern "C" void TimedThink_140FBFB40(TimedEntity*);
extern "C" void SetNextThink_140B5CEC0(void*, float time, int context);
}

// @decomp va=0x140fc1910 size=50 symbol=RestartActiveThink_140FC1910 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestartActiveThink_140FC1910(TimedEntity* self)
{
    if (!self->active)
        return;
    ServerGlobals* globals = g_pGlobals_14D4EC368;
    self->startTime = globals->curtime;
    self->think = TimedThink_140FBFB40;
    SetNextThink_140B5CEC0(self, globals->curtime, 0);
}
