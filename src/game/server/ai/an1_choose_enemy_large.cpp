// Server AI choose enemy.
#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(Entity*);
    }* methods;
    byte pad[0x499 - 8];
    byte lifeState;
};
struct Memory
{
    byte pad[0x51];
    bool lost;
    byte pad2[0x64 - 0x52];
    bool seen;
};
struct Node
{
    void* links;
    void* key;
    Memory* value;
};
struct Enemies
{
    byte pad[0x18];
    void* compare;
    Node* nodes;
    byte pad2[0x64 - 0x28];
    int serial;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
    }* methods;
    byte pad[0x5a34 - 8];
    unsigned conditions;
    byte pad2[0x5bec - 0x5a38];
    int serial;
    byte pad3[0x5bfc - 0x5bf0];
    unsigned flags;
    byte pad4[0x5cd0 - 0x5c00];
    Enemies* enemies;
    unsigned memory;
};
extern "C" byte Find_140F35900(void*, Entity**);
extern "C" bool ShouldForget_140EA4420(NPC*, Entity*);
extern "C" void Forget_140F02E80(Enemies*, Entity*);
extern "C" bool ShouldChoose_140EA4A90(NPC*);
extern "C" Entity* BestEnemy_140E9A890(NPC*);
extern "C" void EnemyDead_140EA4D80(NPC*, Entity*);
extern "C" void SetEnemy_140EA3E40(NPC*, Entity*, bool);
extern "C" void Stop_140EDD280(NPC*);

FORCEINLINE Memory* Lookup(Enemies* enemies, Entity* enemy)
{
    Entity* key = enemy == reinterpret_cast<Entity*>(1) ? nullptr : enemy;
    byte index = Find_140F35900(&enemies->compare, &key);
    return index == 0xff ? nullptr : enemies->nodes[index].value;
}

FORCEINLINE bool IsLost(NPC* npc, Entity* enemy)
{
    if (!enemy)
        return false;
    Memory* memory = Lookup(npc->enemies, enemy);
    return memory && memory->lost;
}
}

// @decomp va=0x140ea4e20 symbol=ChooseEnemy_140EA4E20 status=cleaned name=ChooseEnemy subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ChooseEnemy_140EA4E20(NPC* npc)
{
    Entity* oldEnemy = npc->methods->GetEnemy(npc);
    Entity* enemy = oldEnemy;
    unsigned hadEnemy = npc->memory & 0x18000;
    bool removed = hadEnemy && !oldEnemy;
    bool lost = removed || IsLost(npc, oldEnemy);
    if (ShouldForget_140EA4420(npc, oldEnemy))
    {
        Enemies* enemies = npc->enemies;
        Forget_140F02E80(enemies, npc->methods->GetEnemy(npc));
        enemy = nullptr;
    }
    if (npc->flags & 0x200000)
        enemy = nullptr;
    else if (ShouldChoose_140EA4A90(npc))
    {
        enemy = BestEnemy_140E9A890(npc);
        npc->serial = npc->enemies->serial;
    }
    if (enemy != oldEnemy || removed)
    {
        if (oldEnemy && oldEnemy->lifeState)
            EnemyDead_140EA4D80(npc, oldEnemy);
        if (Memory* memory = Lookup(npc->enemies, oldEnemy))
            memory->seen = false;
        SetEnemy_140EA3E40(npc, enemy, true);
        if (hadEnemy)
        {
            Stop_140EDD280(npc);
            npc->memory &= ~0x20000u;
        }
        if (!enemy)
        {
            if (lost)
                npc->conditions |= 0x200;
        }
        else
            npc->memory |= enemy->methods->IsPlayer(enemy) ? 0x10000 : 0x8000;
    }
    return enemy != nullptr;
}
