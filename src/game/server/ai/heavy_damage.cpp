// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct NPC
{
    struct Methods
    {
        void* pad[356];
        bool (*CanFlinch)(NPC*);
    }* methods;
    byte pad[0x5b40 - 8];
    int settings;
    byte pad2[0x5cf8 - 0x5b44];
    float lastHeavyPainTime, sumDamage;
};
struct DamageInfo
{
    byte pad[0x38];
    float damage;
};
struct Globals
{
    byte pad[0x10];
    float curtime;
};
struct Settings
{
    byte pad[0x18c8];
    float damageThreshold, totalThreshold;
    byte pad2[12];
    float cooldown;
    byte reserved;
    bool cumulative;
    byte pad3[0x1e10 - 0x18e2];
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;

static FORCEINLINE const Settings& At(const byte* table, intptr_t offset)
{
    return *reinterpret_cast<const Settings*>(table + offset);
}
}

// @decomp va=0x140e874a0 symbol=IsHeavyDamage_140E874A0 status=cleaned name=shared_vfunc_e874a0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsHeavyDamage_140E874A0(NPC* npc, const DamageInfo& info)
{
    intptr_t offset = static_cast<intptr_t>(npc->settings) * sizeof(Settings);
    const byte* table = reinterpret_cast<const byte*>(g_Settings_165E4B850);
    // Keep the scaled index separate from the table base across CanFlinch.
    u64 bits;
    _addcarry_u64(0, 0, offset, &bits);
    offset = bits;
    if (!(gpGlobals_14D4EC368->curtime - npc->lastHeavyPainTime >= At(table, offset).cooldown))
        return false;
    if (At(table, offset).cumulative && At(table, offset).totalThreshold > 0
        && npc->sumDamage > At(table, offset).totalThreshold
        && npc->methods->CanFlinch(npc))
        return true;
    if (At(table, offset).damageThreshold <= 0)
        return false;
    return info.damage >= At(table, offset).damageThreshold;
}
