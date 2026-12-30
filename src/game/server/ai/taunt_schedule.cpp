#include "tier0/pointer_bits.h"
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "game/server/entity_handle_lookup.h"
#include <intrin.h>

namespace
{
struct Globals
{
    byte pad[16];
    float time;
};
struct Settings
{
    byte pad[0x18b4];
    float tauntDelay;
    byte reserved[0x1e10 - 0x18b8];
};
struct Weapon
{
    byte pad[0x123a];
    bool ready;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
static FORCEINLINE Weapon* Resolve(unsigned handle)
{
    if (handle != ~0u)
    {
        unsigned index = static_cast<u16>(handle);
        if (ServerHandles::g_EntInfoList_14241F1A8[index].serial == handle >> 16)
            return reinterpret_cast<Weapon*>(ServerHandles::g_EntInfoList_14241F1A8[index].entity);
    }
    return nullptr;
}

struct Target
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(Target*);
    }* methods;
    byte pad[0x16cc - 8];
    unsigned weapons[2];
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Target* (*GetTarget)(NPC*);
    }* methods;
    byte pad0[0x5a34 - 8];
    unsigned conditions[2];
    byte pad1[0x5b40 - 0x5a3c];
    int settings;
    byte pad2[0x5bfc - 0x5b44];
    byte flags;
    byte pad3[0x6488 - 0x5bfd];
    float lastTaunt;
};
}

// @decomp va=0x140edbbb0 symbol=SelectSchedule_Taunt_140EDBBB0 status=cleaned name=SelectSchedule_Taunt subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_Taunt_140EDBBB0(NPC* npc)
{
    if (!(npc->flags & 8))
        return 0;
    if (npc->lastTaunt + g_Settings_165E4B850[npc->settings].tauntDelay > gpGlobals_14D4EC368->time)
        return 0;
    if (!(_mm_cvtsi128_si32(_mm_cvtsi32_si128(npc->conditions[0] >> 6)) & 1))
        return 0;
    if (!(npc->conditions[1] & 1))
        return 0;

    Target* target = npc->methods->GetTarget(npc);
    if (!target || !target->methods->IsPlayer(target))
        return 0;

    {
        bool ready = true;
        for (size_t i = 0; i < 2; ++i)
        {
            Weapon* weapon = Resolve(target->weapons[int(i)]);
            ready &= !weapon || PointerOps::ThroughSimd(weapon)->ready;
        }
        if (ready)
        {
            npc->lastTaunt = gpGlobals_14D4EC368->time;
            return 99;
        }
    }
    return 0;
}
