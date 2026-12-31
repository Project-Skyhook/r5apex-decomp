#include "tier0/pointer_bits.h"
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Globals
{
    byte pad[16];
    float time;
};
struct Settings
{
    byte pad[0x19b0];
    float minDelay, maxDelay, minRange, maxRange;
    byte reserved[0x1e10 - 0x19c0];
};
struct Random
{
    struct Methods
    {
        void* slots[2];
        float (*Uniform)(Random*, float, float);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        void* (*GetTarget)(NPC*);
    }* methods;
    byte pad0[0x5b40 - 8];
    int settings;
    byte pad1[0x5ba0 - 0x5b44];
    float distance;
    byte pad2[0x5c58 - 0x5ba4];
    float nextCheck;
    byte pad3[0x5d38 - 0x5c5c];
    float deadline;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Random g_Random_14241D000;
extern "C" int SelectSchedule_140ED71F0(NPC*, void*, bool);
}

// @decomp va=0x140ed8990 symbol=CheckRangeSchedule_140ED8990 status=cleaned name=CheckRangeSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CheckRangeSchedule_140ED8990(NPC* npc)
{
    if (npc->nextCheck > gpGlobals_14D4EC368->time)
        return 0;
    void* target = npc->methods->GetTarget(npc);
    if (!target)
        return 0;
    const Settings& settings = g_Settings_165E4B850[PointerOps::ThroughSimd(npc)->settings];
    if (settings.maxRange <= 0.0f)
        return 0;
    if (npc->distance < settings.minRange || npc->distance > settings.maxRange)
        return 0;
    const float deadline = npc->deadline;
    const float threshold = gpGlobals_14D4EC368->time + 0.5f;
    if (deadline > threshold)
        return 0;
    npc->nextCheck = g_Random_14241D000.methods->Uniform(
        &g_Random_14241D000, settings.minDelay, settings.maxDelay) + gpGlobals_14D4EC368->time;
    return SelectSchedule_140ED71F0(npc, target, false);
}
