// Server AI navigation: runs pathfinding and records failure callbacks.
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct NPC
{
    byte pad[0x5994];
    int taskStatus;
    byte pad2[0x5cd8 - 0x5998];
    int memory;
    byte pad3[0x5e20 - 0x5cdc];
    byte task[1];
};
struct Navigator
{
    void* methods;
    NPC* owner;
    byte pad[0xcc - 0x10];
    float rebuildMax, rebuildDelay, rebuildFail, rebuildNext;
    byte reserved[0x154 - 0xdc];
    float lastAttempt;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void OnNavFailed_140F11370(Navigator*, int);
extern "C" void OnNavFailed_140F11330(Navigator*);
extern "C" bool DoFindPath_140F19430(Navigator*);
extern "C" void ResetTask_140F0C730(void*);

static FORCEINLINE void TaskComplete(NPC* owner)
{
    ResetTask_140F0C730(owner->task);
    if (owner->taskStatus != 4)
        owner->taskStatus = 3;
}
}

// @decomp va=0x140f172e0 symbol=FindPath_140F172E0 status=cleaned name=FindPath subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FindPath_140F172E0(Navigator* nav, bool signal)
{
    bool retrying = (nav->owner->memory & 0x20) && nav->rebuildMax != 0;
    if (retrying)
    {
        if (nav->rebuildFail < gpGlobals_14D4EC368->curtime)
        {
            if (signal)
                OnNavFailed_140F11370(nav, 12);
            else
                OnNavFailed_140F11330(nav);
            return false;
        }
        if (nav->rebuildNext > gpGlobals_14D4EC368->curtime)
            return false;
    }
    nav->lastAttempt = gpGlobals_14D4EC368->curtime;
    if (DoFindPath_140F19430(nav))
    {
        nav->owner->memory &= ~0x20;
        if (signal)
            TaskComplete(nav->owner);
        return true;
    }
    if (nav->rebuildMax == 0)
    {
        if (signal)
            OnNavFailed_140F11370(nav, 12);
        else
            OnNavFailed_140F11330(nav);
        return false;
    }
    if (!retrying)
    {
        nav->owner->memory |= 0x20;
        nav->rebuildFail = gpGlobals_14D4EC368->curtime + nav->rebuildMax;
    }
    nav->rebuildNext = gpGlobals_14D4EC368->curtime + nav->rebuildDelay;
    return false;
}
