// Server AI movement condition check helper.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace AIMovementConditions
{
struct Route
{
    byte pad[0x5c];
    int activity;
};
struct Navigator
{
    void* methods;
    struct NPC* owner;
    byte pad[0x30];
    Route* route;
    byte pad2[0x158 - 0x48];
    byte flags;
};
struct NPC
{
    byte pad[0x5a34];
    u32 states, conditions;
    byte pad2[0x5b40 - 0x5a3c];
    int type;
    byte pad3[0x5ba0 - 0x5b44];
    float value;
    byte pad4[0x5bf8 - 0x5ba4];
    u32 capabilities;
    byte pad5[0x5c28 - 0x5bfc];
    Navigator* navigator;
    byte pad6[0x5dfe - 0x5c30];
    bool active;
    byte pad7[0x63f3 - 0x5dff];
    bool enabled;
};
struct Settings
{
    byte pad[0x18a4];
    float threshold;
    byte pad2[0x1e10 - 0x18a8];
};
extern Settings* settings_165E4B850;
extern void* Query_140B54880(NPC*);
}
using namespace AIMovementConditions;

// @decomp va=0x140f0b620 symbol=AI_CheckMovementConditions_140F0B620 status=cleaned name=AI_CheckMovementConditions subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CheckMovementConditions_140F0B620(Navigator* self, bool checkState)
{
    NPC* npc = self->owner;
    if (!(npc->capabilities & 0x1800) || !npc->enabled || !Query_140B54880(npc))
        return false;
    if ((byte(npc->conditions >> 11) & 1) || npc->value > settings_165E4B850[npc->type].threshold)
        return false;
    if (!npc->active)
    {
        switch (npc->navigator->route->activity)
        {
        case 37: case 38: case 39:
        case 40: case 41: case 42:
            return false;
        }
    }
    if (byte(npc->states >> 14) & 1)
        return true;
    if ((npc->navigator->flags & 0x40) || !checkState)
        return true;
    if (!(byte(npc->states >> 13) & 1) || (byte(npc->conditions >> 15) & 1))
        return false;
    return true;
}
