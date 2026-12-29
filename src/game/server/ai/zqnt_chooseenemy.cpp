// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[72];
        Entity* (*MyNPCPointer)(Entity*);
    }* methods;
    byte pad[0x499 - 8];
    byte lifeState;
    byte pad2[0x167c - 0x49a];
    int state;
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
__forceinline Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    int index = static_cast<unsigned short>(handle);
    unsigned serial = handle >> 16;
    if (g_Entities_14241F1A8[index].serial != serial)
        return nullptr;
    return g_Entities_14241F1A8[index].entity;
}
struct EnemyInfo
{
    byte pad[0x3c];
    float timeValidEnemy;
    byte pad2[0x51 - 0x40];
    bool eluded;
};
struct Node
{
    byte pad[16];
    EnemyInfo* info;
};
struct Map
{
    void* root;
    Node* nodes;
};
extern "C" byte Find_140F35900(Map*, Entity**);
struct Enemies
{
    byte pad[24];
    Map map;
    byte pad2[0x64 - 0x28];
    int serial;

    __forceinline EnemyInfo* Find(Entity* enemy)
    {
        Entity* key = enemy == reinterpret_cast<Entity*>(1) ? nullptr : enemy;
        byte index = Find_140F35900(&map, &key);
        return index != 255 ? map.nodes[index].info : nullptr;
    }
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
        void* other[428 - 128];
        bool (*IsValidEnemy)(NPC*, Entity*);
    }* methods;
    byte pad[0x5980 - 8];
    int* schedule;
    byte pad2[0x5998 - 0x5988];
    float scheduleStart;
    byte pad3[0x5a34 - 0x599c];
    unsigned conditions;
    byte pad4[0x5bd8 - 0x5a38];
    float deathTime;
    bool waiting;
    float delayMin, delayMax;
    float nextCheck;
    int enemySerial;
    byte pad5[0x5cd0 - 0x5bf0];
    Enemies* enemies;
    byte pad6[8];
    unsigned forcedEnemy;
};
struct Globals { byte pad[16]; float curtime; };
struct ConVar { byte pad[0x68]; float value; };
struct Random
{
    struct Methods
    {
        void* slots[2];
        float (*RandomFloat)(Random*, float, float);
    }* methods;
};
extern "C" Random g_Random_14241D000;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" ConVar* g_CheckInterval_1427C0F78;
extern "C" int IRelationType_140CDB7F0(NPC*, Entity*);
extern "C" void Forget_140F02E80(Enemies*, Entity*);
}

// @decomp va=0x140ea4a90 symbol=ShouldChooseNewEnemy_140EA4A90 status=cleaned name=ShouldChooseNewEnemy subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ShouldChooseNewEnemy_140EA4A90(NPC* npc)
{
    Entity* enemy = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(npc->methods->GetEnemy(npc)))));
    Entity* forced = Resolve(npc->forcedEnemy);
    if (forced)
    {
        if (npc->enemies->Find(forced))
        {
            if (enemy == forced)
                return false;
            goto choose;
        }
        npc->forcedEnemy = ~0u;
    }

    if (enemy)
    {
        if (npc->schedule && *npc->schedule == 32 && gpGlobals_14D4EC368->curtime - npc->scheduleStart < 3.0f)
            return false;
        if (gpGlobals_14D4EC368->curtime - npc->nextCheck > -0.001)
            goto choose;
        if (npc->enemies->serial != npc->enemySerial)
            goto choose;
        Enemies* enemies = npc->enemies;
        EnemyInfo* current = enemies->Find(npc->methods->GetEnemy(npc));
        if ((current && current->eluded) || IRelationType_140CDB7F0(npc, enemy) != 1 ||
            !npc->methods->IsValidEnemy(npc, enemy))
            goto choose;
        Entity* other = enemy->methods->MyNPCPointer(enemy);
        if ((other && other->state == -1) || (static_cast<byte>(npc->conditions >> 5) & 1))
            goto choose;
        if (enemy->lifeState)
        {
            if (npc->waiting)
            {
                if (gpGlobals_14D4EC368->curtime - npc->deathTime > -0.001)
                {
                    Forget_140F02E80(npc->enemies, enemy);
                    goto choose;
                }
            }
            else
            {
                npc->waiting = true;
                float minimum = npc->delayMin;
                if (npc->delayMax == 0.0f)
                    npc->deathTime = minimum + gpGlobals_14D4EC368->curtime;
                else
                    npc->deathTime = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, minimum, npc->delayMax) + gpGlobals_14D4EC368->curtime;
            }
        }
        EnemyInfo* info = npc->enemies->Find(enemy);
        if (info && info->timeValidEnemy < gpGlobals_14D4EC368->curtime)
            return false;
    }
choose:
    npc->nextCheck = g_CheckInterval_1427C0F78->value + gpGlobals_14D4EC368->curtime;
    return true;
}
