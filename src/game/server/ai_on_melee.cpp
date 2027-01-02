// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct Settings
{
    byte pad[0xbd4];
    float delay, altDelay;
    byte pad2[0xd98 - 0xbdc];
    int comboLimit;
    byte pad3[0x1e10 - 0xd9c];
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct NPC
{
    byte pad[0x5b40];
    int settings;
    byte pad3[0x5d14 - 0x5b44];
    float nextMelee, nextMeleeAlt;
    int comboCount;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" void AI_ChangeActivity_140E99090(NPC*, bool);
}

// @decomp va=0x140e98fe0 symbol=OnMelee_140E98FE0 status=cleaned name=sub_140e98fe0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnMelee_140E98FE0(NPC* npc, bool hit)
{
    const int index = npc->settings;
    const auto* table = g_Settings_165E4B850;
    const auto& setting = table[index];
    const int count = npc->comboCount + 1;
    npc->comboCount = count;
    if (hit)
    {
        if (count >= setting.comboLimit)
            goto advance;
        npc->nextMelee = npc->nextMeleeAlt = 0.0f;
        return AI_ChangeActivity_140E99090(npc, hit);
    }
    if (count < setting.comboLimit)
        goto finish;
advance:
    {
        const auto* globals = gpGlobals_14D4EC368;
        npc->nextMelee = g_Settings_165E4B850[index].delay + globals->curtime;
        npc->nextMeleeAlt = g_Settings_165E4B850[index].altDelay + globals->curtime;
    }
finish:
    npc->comboCount = 0;
    return AI_ChangeActivity_140E99090(npc, hit);
}
