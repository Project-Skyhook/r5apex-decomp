// Server AI update motor actor value.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <cmath>
#include <intrin.h>

namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[1];
};
struct Globals
{
    byte pad[0x78];
    ChangeList* changes;
};
struct Actor
{
    byte header[0x58];
    short index;
    byte pad[0xff4 - 0x5a];
    float value;
};
struct Motor
{
    byte header[8];
    Actor* actor;
};
extern "C" Globals* g_globals_14D4EC368;
extern "C" void RefreshActorMotion_140CCCCA0(Actor*);
extern "C" void InvalidateActorMotion_140B4E700(Actor*);
}

// @decomp va=0x140f05560 symbol=UpdateMotorActorValue_140F05560 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateMotorActorValue_140F05560(Motor* motor, float value)
{
    Actor* actor = motor->actor;
    float current = actor->value;
    if (static_cast<float>(fabs(static_cast<double>(current - value))) <= 0.001f)
        return;

    if (current != value)
    {
        if (actor->index != -1)
            _InterlockedOr16(&g_globals_14D4EC368->changes->flags[actor->index], 0x200);
        actor->value = value;
    }
    RefreshActorMotion_140CCCCA0(actor);
    InvalidateActorMotion_140B4E700(motor->actor);
}
