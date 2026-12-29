// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine particles: CheckTeamVisibility implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Player
{
    byte reserved[0x499];
    bool suppress;
    byte pad[0x594 - 0x49a];
    unsigned team;
    byte reserved2[0xae8 - 0x598];
    u64 groups;
    byte pad2[0x15b4 - 0xaf0];
    float startTime;
    volatile float endTime;
    byte reserved3[0x5b40 - 0x15bc];
    int index;
    byte pad3[0x63f4 - 0x5b44];
    bool matchMode;
};
struct Settings
{
    byte reserved[0x23f8];
    bool sameTeam;
    bool otherTeam;
    bool unassigned;
    bool outsideGroup;
};
struct Server
{
    byte reserved[0x28];
    float time;
};
struct Client
{
    byte reserved[0x10e8];
    int mode;
    byte padding[0x1e10 - 0x10ec];
};
extern "C" Server* g_Server_14D4EC368;
extern "C" Client* g_Clients_165E4B850;
}

// @decomp va=0x140b3d7e0 symbol=CheckTeamVisibility_140B3D7E0 status=cleaned name=CheckTeamVisibility subsys=particles
extern "C" DECOMP_NOINLINE bool CheckTeamVisibility_140B3D7E0(
    const Player* source, const Player* viewer, const Settings* settings, int mode)
{
    if (source->team <= 1)
    {
        if (!settings->unassigned)
            return false;
    }
    else if (viewer->team == source->team)
    {
        if (settings->sameTeam)
            goto checkGroups;
        return false;
    }
    else if (!settings->otherTeam)
    {
        return false;
    }

checkGroups:
    const u64 viewerGroups = static_cast<const volatile Player*>(viewer)->groups;
    if (!(viewerGroups & source->groups))
    {
        if (source->suppress)
            return false;
        const float time = g_Server_14D4EC368->time;
        if (!(time >= source->startTime))
            return false;
        if (!(source->endTime >= time))
            return false;
        if (settings->outsideGroup)
            goto allow;
        return false;
    }

    {
        const int sourceMode = g_Clients_165E4B850[source->index].mode;
        if (sourceMode == 3)
        {
            if (mode != sourceMode)
                return false;
        }
        else if (sourceMode == 4)
        {
            goto allow;
        }
        _ReadWriteBarrier();
        if (mode == 4)
            goto allow;
        if (!source->matchMode)
            return false;
        return sourceMode == mode;
    }
allow:
    return true;
}
