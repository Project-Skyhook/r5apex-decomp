// Server AI clear primary behavior, flinch, and can flinch.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Settings
{
    byte pad[0x18d8];
    float lightPainInterval;
    byte pad2[0x1e10 - 0x18dc];
};
struct DamageInfo
{
    byte pad[0x38];
    float damage;
};
struct Behavior
{
    struct Methods
    {
        void* slots[12];
        bool (*IsRunning)(Behavior*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[470];
        bool (*ShouldFlinch)(NPC*, const DamageInfo*);
    }* methods;
    byte pad[0x5a08 - 8];
    Behavior* primary;
    byte pad2[0x5a34 - 0x5a10];
    unsigned conditions[3];
    byte pad3[0x5b40 - 0x5a40];
    int settings;
    byte pad4[0x5cf4 - 0x5b44];
    float lastLightPainTime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" void Flinch_140EDC250(NPC*, bool);

}

// @decomp va=0x140e86070 symbol=ClearPrimaryBehavior_140E86070 status=cleaned name=ClearPrimaryBehavior subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ClearPrimaryBehavior_140E86070(NPC* npc, Behavior* behavior, bool keep)
{
    if (behavior != npc->primary || behavior->methods->IsRunning(behavior) || keep)
        return false;
    if (npc->primary)
        npc->primary = nullptr;
    return true;
}

// @decomp va=0x140e87200 symbol=Flinch_140E87200 status=cleaned name=Flinch subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int Flinch_140E87200(NPC* npc, const DamageInfo* damage)
{
    if (gpGlobals_14D4EC368->curtime - npc->lastLightPainTime >= g_Settings_165E4B850[npc->settings].lightPainInterval)
        Flinch_140EDC250(npc, npc->methods->ShouldFlinch(npc, damage));
    return 1;
}

// @decomp va=0x140e87450 symbol=CanFlinch_140E87450 status=cleaned name=CanFlinch subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanFlinch_140E87450(NPC* npc, const DamageInfo* damage)
{
    if (gpGlobals_14D4EC368->curtime - npc->lastLightPainTime < g_Settings_165E4B850[npc->settings].lightPainInterval)
        return false;
    return damage->damage > 0.0f;
}
