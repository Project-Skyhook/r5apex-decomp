// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <math.h>
#include <cmath>
#include <intrin.h>

// --- Merged from an2_turn_activity_large.cpp ---
namespace src_u0 {
// Server AI select turn activity.

namespace
{
struct Settings
{
    byte pad[0x1a51];
    bool useIdleTurns;
    bool idleOnly;
    bool useShortTurns;
    byte reserved[0x1e10 - 0x1a54];
};
struct NPC
{
    byte pad0[0x5a6c];
    int state;
    byte pad1[0x5b40 - 0x5a70];
    int settings;
    byte pad2[0x63fd - 0x5b44];
    bool alternate;
};
extern "C" Settings* g_Settings_165E4B850;
}

// @decomp va=0x140ed5920 symbol=SelectTurnActivity_140ED5920 status=cleaned name=SelectTurnActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectTurnActivity_140ED5920(NPC* npc, float yaw)
{
    float distance = float(fabs(double(yaw)));
    Settings& settings = g_Settings_165E4B850[npc->settings];
    int activity;
    if (distance > 135.0f)
        activity = 196;
    else if (settings.useShortTurns)
    {
        if (distance > 67.5f)
            activity = 194;
        else if (distance > 30.0f)
            activity = 192;
        else
            return -1;
    }
    else if (distance > 50.0f)
        activity = 194;
    else
        return -1;

    if (yaw < 0)
        ++activity;
    if (npc->alternate)
        activity += 6;
    else if (settings.useIdleTurns && npc->state <= (settings.idleOnly ? 1 : 2))
        activity += 12;
    return activity;
}
} // namespace src_u0

// --- Merged from an3_motor_actor_update.cpp ---
namespace src_u1 {
// Server AI update motor actor value.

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
} // namespace src_u1

// --- Merged from an3_navigation_passable.cpp ---
namespace src_u2 {
// Server AI is navigation position passable.


namespace
{
struct Vector
{
    float x;
    float y;
    float z;
};
struct Actor
{
    byte pad[0x15f4];
    int hull;
    byte tail[0x5bf8 - 0x15f8];
    unsigned capabilities;
};
struct Movement
{
    void* methods;
    Actor* actor;
    byte pad[4];
    Vector position;
    float time;
    bool passable;
};
struct Clock
{
    byte pad[0x10];
    float time;
};
struct Setting
{
    byte pad[0x6c];
    int enabled;
};
extern "C" Clock* g_globals_14D4EC368;
extern "C" Setting* g_navigationOverride_1427C2E28;
extern "C" int TestNavigationPosition_140EF9AC0(int, int, const Vector&, int, Vector*);
}

// @decomp va=0x140f0afb0 symbol=IsNavigationPositionPassable_140F0AFB0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsNavigationPositionPassable_140F0AFB0(const Movement* movement, const Vector& position, int flags)
{
    Actor* actor = movement->actor;
    if (actor->capabilities & 0x100)
        return true;
    if (movement->time == g_globals_14D4EC368->time &&
        movement->position.x == position.x &&
        movement->position.y == position.y)
        return movement->passable;
    if (g_navigationOverride_1427C2E28->enabled != 0)
        return true;

    Vector output;
    return TestNavigationPosition_140EF9AC0(actor->hull, flags, position, 0, &output) == 0;
}
} // namespace src_u2
