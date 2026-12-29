// Server AI CAI_Navigator helper: set path activity.
#include "tier0/platform.h"

namespace
{
struct Path
{
    byte reserved[0x10];
    void* waypoint;
    byte pad[0x9c - 0x18];
    int activity;
};
struct Navigator
{
    byte reserved[0x40];
    Path* path;
};
struct Actor
{
    struct Methods
    {
        void* reserved[0xd30 / sizeof(void*)];
        void (*SetActivity)(Actor*, int);
    }* methods;
    byte pad[0x5c28 - 8];
    Navigator* navigator;
    byte tail[0x63fd - 0x5c30];
    bool useAlternateActivity;
};
extern "C" int TranslateActivity_140E96610(Actor*, int, void*);
}

// @decomp va=0x140f145e0 symbol=SetPathActivity_140F145E0 status=cleaned name=CAI_Navigator::vfunc_3 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SetPathActivity_140F145E0(void** secondary)
{
    Actor* actor = static_cast<Actor*>(secondary[-1]);
    Path* path = actor->navigator->path;
    int activity;
    if (!path->waypoint || (activity = path->activity) <= 0)
    {
        activity = TranslateActivity_140E96610(actor, actor->useAlternateActivity ? 0x4a : 2, nullptr);
        actor = static_cast<Actor*>(secondary[-1]);
    }
    actor->methods->SetActivity(actor, activity);
    return true;
}

