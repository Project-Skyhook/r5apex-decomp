// Server AI get max enemy distance.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct NPC
{
    byte pad[0x5b40];
    int settings;
    byte pad2[0x5eb4 - 0x5b44];
    float maxEnemyDist, maxEnemyDistHeavy;
};
struct Entity
{
    struct Methods
    {
        void* slots[142];
        int (*Armor)(Entity*);
    }* methods;
};
struct Settings
{
    byte pad[0x1924];
    float normal, heavy, recent, recentHeavy;
    byte pad2[0x1e10 - 0x1934];
};
struct Memory
{
    byte pad[0x40];
    float lastTime;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct ConVar
{
    byte pad[0x68];
    float value;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" ConVar* g_RecentEnemyTime_1427BEF38;
}

// @decomp va=0x140e9a690 symbol=GetMaxEnemyDistance_140E9A690 status=cleaned name=GetMaxEnemyDistance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool GetMaxEnemyDistance_140E9A690(NPC* npc, Entity* enemy, Memory* memory, float* range)
{
    const Settings& settings = g_Settings_165E4B850[npc->settings];
    bool normal = enemy->methods->Armor(enemy) == 0;
    if (memory && gpGlobals_14D4EC368->curtime - memory->lastTime < g_RecentEnemyTime_1427BEF38->value)
    {
        if (normal)
            *range = npc->maxEnemyDist >= 0 ? npc->maxEnemyDist : settings.recent;
        else
            *range = npc->maxEnemyDistHeavy >= 0 ? npc->maxEnemyDistHeavy : settings.recentHeavy;
        return true;
    }

    if (normal)
        *range = npc->maxEnemyDist >= 0 ? npc->maxEnemyDist : g_Settings_165E4B850[npc->settings].normal;
    else
        *range = npc->maxEnemyDistHeavy >= 0 ? npc->maxEnemyDistHeavy : g_Settings_165E4B850[npc->settings].heavy;
    return false;
}
