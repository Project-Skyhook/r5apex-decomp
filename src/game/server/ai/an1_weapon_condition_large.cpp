// Server AI check weapon condition.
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
    byte pad[0x1b18];
    float moveSpeed;
    byte pad2[0x1e10 - 0x1b1c];
};
struct WeaponData
{
    byte pad[0x328];
    int targetType;
    int reserved;
    int condition;
    int reserved2;
    float distance;
};
struct Weapon
{
    byte pad[0x1580];
    int activity;
    byte pad2[0x15a8 - 0x1584];
    WeaponData* data;
    byte pad3[0x23e0 - 0x15b0];
    int mode;
    byte pad4[0x29fc - 0x23e4];
    float lastDistance;
};
struct Path
{
    byte pad[0xf8];
    int goalType;
};
struct Navigator
{
    byte pad[0x40];
    Path* path;
};
struct NPC
{
    struct Methods
    {
        void* pad[127];
        NPC* (*GetEnemy)(NPC*);
        void* pad2[142 - 128];
        int (*GetTargetType)(NPC*);
    }* methods;
    byte pad[0x5a34 - 8];
    unsigned conditions[2];
    byte pad2[0x5a74 - 0x5a3c];
    int lastSchedSelectorState;
    byte pad3[0x5b40 - 0x5a78];
    int settings;
    byte pad4[0x5ba0 - 0x5b44];
    float distToEnemyLKP;
    byte pad5[0x5c28 - 0x5ba4];
    Navigator* nav;
    byte pad6[0x64a0 - 0x5c30];
    float aiMovementSpeed;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" int WeaponMode_140FBB8D0(Weapon*, NPC*);
extern "C" const int* CurrentTask_140ED65C0(NPC*);
extern "C" float LastEnemyTime_140EA47B0(NPC*);
extern "C" bool HasActivity_140B58FA0(NPC*, int);
}

// @decomp va=0x140e9bb90 symbol=CheckWeaponCondition_140E9BB90 status=cleaned name=CheckWeaponCondition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CheckWeaponCondition_140E9BB90(NPC* npc, Weapon* weapon)
{
    WeaponData* data = weapon->data;
    if (data->targetType != 2)
    {
        NPC* enemy = npc->methods->GetEnemy(npc);
        if (enemy && enemy->methods->GetTargetType(enemy) != data->targetType)
            return 0;
    }
    switch (data->condition)
    {
    case 1:
    {
        NPC* enemy = npc->methods->GetEnemy(npc);
        if (enemy && WeaponMode_140FBB8D0(weapon, enemy) == weapon->mode)
            return 1;
        return 0;
    }
    case 3:
    {
        if (static_cast<byte>(npc->conditions[1] >> 21) & 1)
            return 1;
        if (npc->nav->path->goalType && npc->aiMovementSpeed > g_Settings_165E4B850[npc->settings].moveSpeed * 0.75f)
            return 1;
        const int* task = CurrentTask_140ED65C0(npc);
        if (task && (*task == 118 || *task == 120))
            return 1;
        return 0;
    }
    case 4:
        if (npc->lastSchedSelectorState != 5)
            return 0;
        if (gpGlobals_14D4EC368->curtime - LastEnemyTime_140EA47B0(npc) < 0.5f)
            return 1;
        break;
    case 5:
        if (npc->lastSchedSelectorState == 5 && (static_cast<byte>(npc->conditions[0] >> 6) & 1))
            return 1;
        return npc->distToEnemyLKP < 500.0f;
    case 7:
        if (!HasActivity_140B58FA0(npc, weapon->activity))
            return 0;
        break;
    case 9:
    {
        float threshold = weapon->data->distance;
        if ((weapon->lastDistance < threshold && npc->distToEnemyLKP > threshold) ||
            (weapon->lastDistance > threshold && npc->distToEnemyLKP < threshold))
        {
            weapon->lastDistance = npc->distToEnemyLKP;
            return 1;
        }
        return 0;
    }
    }
    return 2;
}
