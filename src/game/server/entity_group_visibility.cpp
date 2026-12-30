// @decomp-flags /fp:precise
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
    byte reserved3[0x5f08 - 0x15bc];
    byte* data;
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
extern "C" Server* g_Server_14D4EC368;
extern "C" u32 g_ModeOffset_142386418;
}

// @decomp va=0x140be0420 symbol=CheckGroupVisibility_140BE0420 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE bool CheckGroupVisibility_140BE0420(
    const Player* source, const Player* viewer, const Settings* settings, int mode)
{
    const auto groups = static_cast<const volatile Player*>(viewer)->groups;
    const auto team = source->team;
    if (!(source->groups & groups))
        return false;
    if (team <= 1)
    {
        if (!settings->unassigned)
            return false;
    }
    else if (viewer->team == team)
    {
        if (settings->sameTeam)
            goto checkTime;
        return false;
    }
    else if (!settings->otherTeam)
        return false;
checkTime:
    if (!source->suppress)
    {
        const float time = g_Server_14D4EC368->time;
        if (time >= source->startTime && source->endTime >= time && !settings->outsideGroup)
            return false;
    }
    const int actual = *reinterpret_cast<int*>(source->data + g_ModeOffset_142386418);
    if (actual == 3)
    {
        if (mode == actual)
            goto compare;
        return false;
    }
    else if (actual == 4)
        return true;
compare:
    if (mode != 4 && actual != mode)
        return false;
    return true;
}
