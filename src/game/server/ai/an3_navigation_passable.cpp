// Server AI is navigation position passable.
#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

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
