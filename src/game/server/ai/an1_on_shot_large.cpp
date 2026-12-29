// Server AI on shot.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[65536];
};
struct Globals
{
    byte pad[0x10];
    float curtime;
    byte pad2[0x78 - 0x14];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct Entity;
struct Memory
{
    byte pad[0x34];
    float suppressionTime;
    byte pad2[0x44 - 0x38];
    float firstShot;
    byte pad3[0x64 - 0x48];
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
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
        void* pad[449 - 128];
        void (*Update)(NPC*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x15bc - 0x5a];
    float endTime;
    byte pad3[0x5a34 - 0x15c0];
    unsigned conditions;
    byte pad4[0x5cd0 - 0x5a38];
    Enemies* enemies;
    byte pad5[0x5d08 - 0x5cd8];
    float lastAttackTime;
    byte pad6[0x5d28 - 0x5d0c];
    byte regulator[16];
    float nextShot;
    byte pad7[0x5d4c - 0x5d3c];
    bool resting;
    byte pad8[0x5d60 - 0x5d4d];
    bool burst;
    byte pad9[0x6470 - 0x5d61];
    float lastSuppressionTime;
};
extern "C" byte Find_140F35900(void*, Entity**);
extern "C" void UpdateShot_140E995D0(NPC*, Entity*);
extern "C" void OnShot_140CB73D0(void*);

FORCEINLINE Memory* Lookup(Enemies* enemies, Entity* enemy)
{
    Entity* key = enemy == reinterpret_cast<Entity*>(1) ? nullptr : enemy;
    byte index = Find_140F35900(&enemies->compare, &key);
    if (index == 0xff)
    {
        Entity* fallback = nullptr;
        index = Find_140F35900(&enemies->compare, &fallback);
    }
    return index == 0xff ? nullptr : enemies->nodes[index].value;
}
}

// @decomp va=0x140e997a0 symbol=OnShot_140E997A0 status=cleaned name=OnShot subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnShot_140E997A0(NPC* npc)
{
    npc->lastAttackTime = gpGlobals_14D4EC368->curtime;
    Entity* enemy = npc->methods->GetEnemy(npc);
    if (enemy)
    {
        if (Memory* memory = Lookup(npc->enemies, enemy))
        {
            Globals* globals = gpGlobals_14D4EC368;
            if (static_cast<byte>(npc->conditions >> 14) & 1)
            {
                memory->suppressionTime = globals->curtime;
                npc->lastSuppressionTime = globals->curtime;
            }
            if (!memory->firstShot)
                memory->firstShot = globals->curtime;
            if (!memory->seen && (static_cast<byte>(npc->conditions >> 6) & 1))
                memory->seen = true;
        }
    }
    if (!npc->burst)
        UpdateShot_140E995D0(npc, enemy);
    OnShot_140CB73D0(npc->regulator);
    if (npc->resting && npc->nextShot > gpGlobals_14D4EC368->curtime)
        npc->methods->Update(npc);
    float next = npc->nextShot;
    if (npc->endTime != next)
    {
        if (npc->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[npc->index], 0x200);
        npc->endTime = next;
    }
}
