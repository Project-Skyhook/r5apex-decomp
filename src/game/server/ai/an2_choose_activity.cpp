// Server AI choose navigation activity.
#include "tier0/platform.h"

namespace
{
struct Path
{
    byte base[0x5c];
    int mode;
};
struct Navigator
{
    byte pad[0x40];
    Path* path;
};
struct NPC
{
    byte base[0x5a6c];
    int state;
    byte settingsPad[0x5b40 - 0x5a70];
    int settings;
    byte navigationState[0x5c28 - 0x5b44];
    Navigator* navigation;
    byte activityState[0x63fd - 0x5c30];
    bool activityOverride;
};
struct Settings
{
    byte pad[0x1a4c];
    bool useAlternateActivity;
    byte rest[0x1e10 - 0x1a4d];
};
}
extern "C" Settings* g_AI_NavigationAnimSettings;

// @decomp va=0x140ec57a0 symbol=ChooseNavigationActivity status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int ChooseNavigationActivity(NPC* self)
{
    if (self->activityOverride)
        return 323;

    switch (self->navigation->path->mode)
    {
    case 10:
        if (self->state == 1 && g_AI_NavigationAnimSettings[self->settings].useAlternateActivity)
            return 308;
        return 299;
    case 11:
    case 272:
    case 273:
        return 299;
    default:
        return 290;
    }
}
