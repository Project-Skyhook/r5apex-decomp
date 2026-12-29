// Server AI stop actor behavior.
#include "tier0/platform.h"
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

namespace
{
struct Timer
{
    byte pad[0x10];
    float deadline;
    byte tail[0x24 - 0x14];
    bool started;
};
struct Actor
{
    byte pad[0x5b40];
    int slot;
    byte tail[0x5d28 - 0x5b44];
    Timer timer;
};
struct ActorRecord
{
    byte pad[0x1915];
    bool active;
    byte tail[0x1e10 - 0x1916];
};
struct Globals
{
    byte pad[0x10];
    float time;
};
struct Behavior
{
    void* methods;
    Actor* actor;
    void* auxiliaryMethods;
    bool active;
};
extern "C" ActorRecord* g_actorRecords_165E4B850;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void ResetTimer_140CB7110(Timer*, int, bool);
extern "C" void ClearActorBehavior_140ED2B20(Actor*);
}

// @decomp va=0x140f0c730 symbol=StopActorBehavior_140F0C730 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void StopActorBehavior_140F0C730(Behavior* behavior)
{
    if (!behavior->active)
        return;

    Actor* actor = behavior->actor;
    if (g_actorRecords_165E4B850[actor->slot].active)
    {
        Timer* timer = &actor->timer;
        if (!timer->started || !(timer->deadline > g_globals_14D4EC368->time))
            ResetTimer_140CB7110(timer, 0, false);
    }
    behavior->active = false;
    ClearActorBehavior_140ED2B20(actor);
}

