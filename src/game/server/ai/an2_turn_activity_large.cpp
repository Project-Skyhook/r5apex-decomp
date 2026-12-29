// Server AI select turn activity.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>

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
