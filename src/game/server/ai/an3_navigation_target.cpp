// Server AI get navigation target.
#include "tier0/platform.h"

namespace
{
struct EntityEntry
{
    void* entity;
    unsigned serial;
    byte reserved[36];
};
extern "C" EntityEntry g_EntityList_14241F1A8[];
struct Path
{
    byte pad[0x68];
    unsigned target;
    byte tail[0xf8 - 0x6c];
    int goal;
};
struct Navigator;
struct Actor
{
    byte pad[0x5b94];
    unsigned target;
    byte tail[0x5c28 - 0x5b98];
    Navigator* navigator;
};
struct Navigator
{
    void* methods;
    Actor* actor;
    byte pad[0x40 - 0x10];
    Path* path;
};
}

// @decomp va=0x140f0de90 symbol=GetNavigationTarget_140F0DE90 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* GetNavigationTarget_140F0DE90(const Navigator* navigator)
{
    const Path* path = navigator->path;
    unsigned target;
    if (path->goal == 2)
    {
        Actor* actor = navigator->actor;
        if (actor->navigator->path->goal != 2)
            return nullptr;
        target = actor->target;
    }
    else
        target = path->target;

    if (target != ~0u)
    {
        const EntityEntry& entry = g_EntityList_14241F1A8[static_cast<unsigned short>(target)];
        if (entry.serial == (target >> 16))
            return entry.entity;
    }
    return nullptr;
}

