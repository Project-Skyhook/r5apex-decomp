// Server AI get walk activity, get movement activity, and get team name.
#include "tier0/platform.h"

namespace
{
struct Settings
{
    byte pad[0x52];
    char name[80], team2[80], team3[80];
    byte pad2[0x818 - 0x142];
    char label[80], label2[80], label3[80];
    byte pad3[0x1a4c - 0x908];
    bool walkIdle;
    byte reserved;
    bool allowWalk;
    byte pad4[0x1e10 - 0x1a4f];
};
struct Navigator
{
    byte pad[0x158];
    unsigned flags;
};
struct NPC
{
    byte pad[0x594];
    int team;
    byte pad2[0x5a6c - 0x598];
    int state;
    byte pad3[0x5b40 - 0x5a70];
    int settings;
    byte pad4[0x5c28 - 0x5b44];
    Navigator* navigator;
};
extern "C" Settings* g_Settings_165E4B850;

__forceinline int WalkActivity(NPC* npc)
{
    if (npc->state == 1 && g_Settings_165E4B850[npc->settings].walkIdle)
        return 10;
    return 11;
}
}

// @decomp va=0x140ebc540 symbol=GetWalkActivity_140EBC540 status=cleaned name=GetWalkActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetWalkActivity_140EBC540(NPC* npc)
{
    return WalkActivity(npc);
}

// @decomp va=0x140ebc580 symbol=GetMovementActivity_140EBC580 status=cleaned name=GetMovementActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int GetMovementActivity_140EBC580(NPC* npc)
{
    if (g_Settings_165E4B850[npc->settings].allowWalk)
    {
        unsigned flags = npc->navigator->flags;
        if ((flags & 8) || ((flags & 16) && npc->state != 3))
            return WalkActivity(npc);
    }
    return 20;
}

// @decomp va=0x140eb65a0 symbol=GetTeamName_140EB65A0 status=cleaned name=GetTeamName subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char** GetTeamName_140EB65A0(NPC* npc, const char** result)
{
    const Settings& settings = g_Settings_165E4B850[npc->settings];
    const char* name = nullptr;
    if (npc->team == 2)
        name = settings.team2;
    else if (npc->team == 3)
        name = settings.team3;
    *result = name && *name ? name : settings.name;
    return result;
}
