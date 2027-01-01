#include "tier0/pointer_bits.h"
// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Globals
{
    byte pad[0x10];
    float curtime;
};
struct Area { unsigned handle; };
struct Entry
{
    void* entity;
    unsigned serial;
    byte pad[0x30 - 12];
};
struct Path
{
    byte pad[0xf8];
    int type;
};
struct Navigator
{
    byte pad[0x40];
    Path* path;
    byte pad2[0x7c - 0x48];
    int mode;
    byte pad3[0x158 - 0x80];
    unsigned flags;
};
struct NPCSettings
{
    byte pad[0x18c4];
    float dodgeThreshold;
    byte pad2[0x1a4b - 0x18c8];
    bool restrictDodge;
    byte pad3[0x1e10 - 0x1a4c];
};
struct State
{
    byte pad[8];
    unsigned flags;
    byte pad2[40 - 12];

    byte AllowDodge() const
    {
        byte result;
        _addcarry_u8(0, byte(flags >> 1) & 1, 0, &result);
        return result;
    }
};
struct Entity
{
    struct Methods
    {
        void* slots[94];
        bool (*IsPlayer)(Entity*);
        void* slots2[127 - 95];
        Entity* (*GetEnemy)(Entity*);
        void* slots3[144 - 128];
        Entity* (*GetShieldOwner)(Entity*);
    }* methods;
    byte pad[0x364 - 8];
    float lastDamage;
    byte pad2[0xab8 - 0x368];
    int shieldHealth;
};
struct NPC : Entity
{
    byte pad[0xdc0 - sizeof(Entity)];
    bool canDodge;
    byte pad2[0x5a38 - 0xdc1];
    unsigned conditions;
    byte pad3[0x5a74 - 0x5a3c];
    int lastSchedSelectorState;
    byte pad4[0x5b40 - 0x5a78];
    int settings;
    byte pad5[0x5bfc - 0x5b44];
    unsigned capabilities;
    byte pad6[0x5c28 - 0x5c00];
    Navigator* navigator;
    byte pad7[0x5cf0 - 0x5c30];
    float strafeDodgeDamage;
    byte pad8[0x6430 - 0x5cf4];
    int behaviorSelectorID;
    byte pad9[0x6498 - 0x6434];
    int prevShieldHealth;
    byte pad10[0x65f0 - 0x649c];
    Area* dangerousArea;
    float dangerousAreaDebounceExpireTime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" NPCSettings* g_Settings_165E4B850;
extern "C" State** g_Selectors_165C54E00;
extern "C" Entry g_Entities_14241F1A8[];
extern "C" bool CanMeleeTarget_140EA3C50(NPC*);
extern "C" bool CanPerformSpecial_140E91650(NPC*);
extern "C" Area* FindDangerousArea_140CB8510(NPC*);
}

// @decomp va=0x140e89290 symbol=GatherDodgeConditions_140E89290 status=cleaned name=GatherDodgeConditions subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void GatherDodgeConditions_140E89290(NPC* npc)
{
    Entity* enemy = npc->methods->GetEnemy(npc);
    if (enemy && enemy->methods->IsPlayer(enemy) && (npc->capabilities & 4) &&
        CanMeleeTarget_140EA3C50(npc) && enemy->lastDamage > npc->lastDamage)
        npc->conditions |= 0x40;

    Entity* owner = npc->methods->GetShieldOwner(npc);
    int shield = !owner ? npc->shieldHealth : owner->shieldHealth;
    int damage = npc->prevShieldHealth - shield;
    if (damage > 0)
        npc->strafeDodgeDamage += damage;
    npc->prevShieldHealth = shield;

    NPCSettings& settings = g_Settings_165E4B850[npc->settings];
    if (settings.dodgeThreshold > 0 && npc->strafeDodgeDamage > settings.dodgeThreshold &&
        npc->behaviorSelectorID != -1 &&
        g_Selectors_165C54E00[npc->behaviorSelectorID][npc->lastSchedSelectorState].AllowDodge() &&
        CanPerformSpecial_140E91650(npc))
    {
        npc->conditions |= 0x40;
        _ReadWriteBarrier();
        npc->conditions |= 0x440000;
    }
    Globals* globals = gpGlobals_14D4EC368;
    npc->dangerousArea = nullptr;
    if (globals->curtime > npc->dangerousAreaDebounceExpireTime &&
        !(npc->navigator->flags & 0x800))
    {
        if (settings.restrictDodge && npc->navigator->path->type && !npc->navigator->mode && !npc->canDodge)
            return;
        Area* area = FindDangerousArea_140CB8510(npc);
        if (area && area->handle != ~0u)
        {
            Entry& entry = g_Entities_14241F1A8[area->handle & 65535];
            if (entry.serial == area->handle >> 16 && entry.entity)
            {
                npc->dangerousArea = area;
                _ReadWriteBarrier();
                npc->conditions |= 0x200000;
            }
        }
    }
    npc = PointerOps::ThroughCarry(npc);
}
