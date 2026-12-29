// Server AI get burst scale, get spread scale, get enemy memory, and related helpers.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct Memory
{
    byte pad[0x5c];
    float time, burstScale;
};
struct Node
{
    void* links;
    void* key;
    Memory* value;
};
struct Enemies
{
    byte pad[0x10];
    int serial;
    void* compare;
    Node* nodes;
};
struct Settings
{
    byte pad[0x7b0];
    float burstScale;
    byte pad2[0x1e10 - 0x7b4];
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct CombatCharacter
{
    byte pad[0x1678];
    float accuracy;
};
struct Entity
{
    struct Methods
    {
        void* slots[72];
        CombatCharacter* (*AsCombatCharacter)(Entity*);
        void* pad[93 - 73];
        bool (*IsPlayer)(Entity*);
        void* pad2[127 - 94];
        Entity* (*GetEnemy)(Entity*);
    }* methods;
};
struct Path
{
    byte pad[16];
    void* goal;
    byte pad2[0x9c - 24];
    int activity;
};
struct Navigator
{
    byte pad[64];
    Path* path;
};
struct NPC : Entity
{
    byte pad[0x5aac - 8];
    int translated;
    byte pad2[0x5b40 - 0x5ab0];
    int settings;
    byte pad3[0x5c28 - 0x5b44];
    Navigator* navigator;
    byte pad4[0x5cd0 - 0x5c30];
    Enemies* enemies;
    byte pad5[0x63fd - 0x5cd8];
    bool crouching;
    byte pad6[0x6464 - 0x63fe];
    float accuracy, enemyAccuracy;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" byte Find_140F35900(void*, Entity**);
extern "C" int GetSerial_140BE20A0(Entity*);
extern "C" int Translate_140E96610(NPC*, int, bool);
extern "C" void SetIdealActivity_140E96F40(NPC*, int);

__forceinline Memory* Lookup(Enemies* enemies, Entity* enemy)
{
    Entity* key = enemy == reinterpret_cast<Entity*>(1) ? nullptr : enemy;
    byte index = Find_140F35900(&enemies->compare, &key);
    return index == 0xff ? nullptr : enemies->nodes[index].value;
}
}

// @decomp va=0x140ea2ac0 symbol=GetBurstScale_140EA2AC0 status=cleaned name=GetBurstScale subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float GetBurstScale_140EA2AC0(NPC* npc, Entity* enemy)
{
    Memory* memory = Lookup(npc->enemies, enemy);
    return memory ? memory->burstScale : g_Settings_165E4B850[npc->settings].burstScale;
}

// @decomp va=0x140ea2b60 symbol=GetSpreadScale_140EA2B60 status=cleaned name=GetSpreadScale subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float GetSpreadScale_140EA2B60(NPC* npc)
{
    float scale = npc->accuracy * npc->enemyAccuracy;
    Entity* enemy = npc->methods->GetEnemy(npc);
    if (enemy)
    {
        CombatCharacter* target = enemy->methods->AsCombatCharacter(enemy);
        if (target)
            scale *= target->accuracy;
    }
    return 1.0f / (0.00001f > scale ? 0.00001f : scale);
}

// @decomp va=0x140ea3dd0 symbol=GetEnemyMemory_140EA3DD0 status=cleaned name=GetEnemyMemory subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Memory* GetEnemyMemory_140EA3DD0(NPC* npc)
{
    Entity* enemy = npc->methods->GetEnemy(npc);
    if (!enemy)
        return nullptr;
    return Lookup(npc->enemies, enemy);
}

// @decomp va=0x140ea4420 symbol=EnemySerialChanged_140EA4420 status=cleaned name=EnemySerialChanged subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool EnemySerialChanged_140EA4420(NPC* npc, Entity* target)
{
    Entity* enemy = npc->methods->GetEnemy(npc);
    if (enemy && enemy == target && enemy->methods->IsPlayer(enemy))
        return GetSerial_140BE20A0(target) != npc->enemies->serial;
    return false;
}

// @decomp va=0x140ea4a20 symbol=EnemyMemoryExpired_140EA4A20 status=cleaned name=EnemyMemoryExpired subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int EnemyMemoryExpired_140EA4A20(NPC* npc, float interval)
{
    Memory* memory = GetEnemyMemory_140EA3DD0(npc);
    if (!memory)
        return 2;
    if (memory->time == FLT_MAX)
        return 0;
    return gpGlobals_14D4EC368->curtime - memory->time > interval;
}

// @decomp va=0x140ea5050 symbol=UpdateMovementActivity_140EA5050 status=cleaned name=UpdateMovementActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateMovementActivity_140EA5050(NPC* npc)
{
    Path* path = npc->navigator->path;
    int translated = path->goal ? path->activity : 0;
    if (translated <= 0)
        translated = Translate_140E96610(npc, npc->crouching ? 74 : 2, false);
    if (translated != npc->translated)
        SetIdealActivity_140E96F40(npc, translated);
}

// @decomp va=0x140ea5420 symbol=GetEnemyCombatCharacter_140EA5420 status=cleaned name=GetEnemyCombatCharacter subsys=ai_and_nav
extern "C" DECOMP_NOINLINE CombatCharacter* GetEnemyCombatCharacter_140EA5420(NPC* npc)
{
    if (!npc->methods->GetEnemy(npc))
        return nullptr;
    Entity* enemy = npc->methods->GetEnemy(npc);
    return enemy->methods->AsCombatCharacter(enemy);
}
