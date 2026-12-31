// @decomp-flags /fp:precise
#include "game/server/player_lookup.h"

namespace
{
struct Settings
{
    byte pad[0x1914];
    bool enabled;
    byte reserved[0x1e10 - 0x1915];
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        void* (*GetTarget)(NPC*);
    }* methods;
    byte pad0[0x5a34 - 8];
    unsigned conditions;
    byte pad1[0x5b40 - 0x5a38];
    int settings;
    byte pad2[0x5d38 - 0x5b44];
    float deadline;
    byte pad3[16];
    bool active;

    FORCEINLINE bool Has(int bit) const
    {
        return static_cast<int>(conditions >> bit) & 1;
    }
};
static_assert(sizeof(Settings) == 0x1e10, "Schedule settings size");
static_assert(offsetof(NPC, conditions) == 0x5a34, "Conditions offset");
static_assert(offsetof(NPC, deadline) == 0x5d38, "Deadline offset");
static_assert(offsetof(NPC, active) == 0x5d4c, "Schedule activity offset");

extern "C" Settings* g_Settings_165E4B850;
}

static FORCEINLINE bool TimedOut(NPC* npc)
{
    return npc->active ? ((npc->deadline - ServerPlayers::gpGlobals_14D4EC368->curtime) * -1.0f >= 5.0f) : false;
}

// @decomp va=0x140ed9e90 symbol=CheckTimedSchedule_140ED9E90 status=cleaned name=CheckTimedSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CheckTimedSchedule_140ED9E90(NPC* npc)
{
    const bool ready = npc->Has(12);
    if (npc->active && npc->deadline > ServerPlayers::gpGlobals_14D4EC368->curtime)
    {
        if (g_Settings_165E4B850[npc->settings].enabled)
            return ready ? 12 : 50;
        return 0;
    }
    if (ready && static_cast<u8>(TimedOut(npc)))
    {
        if (npc->methods->GetTarget(npc))
            return g_Settings_165E4B850[npc->settings].enabled ? 12 : 0;
    }
    if (npc->Has(20))
        return 52;
    return npc->Has(14) ? 52 : 0;
}
