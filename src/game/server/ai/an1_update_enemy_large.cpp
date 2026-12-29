// Server AI update enemy memory.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct Vector
{
    float x, y, z;
    __forceinline void Copy(const Vector& src) { x = src.x; y = src.y; z = src.z; }
};
struct Entity
{
    struct Methods
    {
        void* slots[142];
        int (*GetTargetType)(Entity*);
    }* methods;
};
struct EnemyInfo
{
    byte pad[0x28];
    float lastSeen;
    byte pad2[0x60 - 0x2c];
    float duration;
    bool alerted;
};
struct Node { byte pad[16]; EnemyInfo* info; };
struct Map { void* root; Node* nodes; };
extern "C" byte Find_140F35900(Map*, Entity**);
struct Enemies
{
    byte pad[24];
    Map map;

    __forceinline EnemyInfo* Find(Entity* enemy, bool fallback = false)
    {
        Entity* key = enemy;
        if (key == reinterpret_cast<Entity*>(1))
            key = nullptr;
        Map* lookup = &map;
        byte index = Find_140F35900(lookup, &key);
        if (fallback && index == 255)
        {
            key = nullptr;
            index = Find_140F35900(lookup, &key);
        }
        return index == 255 ? nullptr : map.nodes[index].info;
    }
};
struct Senses { byte pad[0x538]; byte lock[40]; };
struct NPC
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte pad3[0x5a6c - 0x45c];
    int state;
    byte pad4[0x5a88 - 0x5a70];
    int desiredState;
    int unused;
    int pendingState;
    byte pad5[0x5b40 - 0x5a94];
    int settings;
    Senses* senses;
    byte pad6[0x5bc8 - 0x5b50];
    float alertTime;
    bool alertPending;
    byte pad7[0x5bfc - 0x5bcd];
    int memory;
    byte pad8[0x5cd0 - 0x5c00];
    Enemies* enemies;
    byte pad9[0x5d0c - 0x5cd8];
    float lastAlert;
    byte pad10[0x5dd0 - 0x5d10];
    void* squad;
    byte pad11[0x5eb4 - 0x5dd8];
    float alertDist, alertDistAlt, unusedDist, combatDist;
};
struct Settings
{
    byte pad[0x7b0];
    float duration;
    byte pad2[0x1922 - 0x7b4];
    bool alert;
    float alertDist, alertDistAlt;
    byte pad3[0x1e10 - 0x192c];
};
struct ConVar { byte pad[0x68]; float value; };
struct Globals { byte pad[16]; float curtime; };
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" ConVar* g_AlertDelay_1427C2268;
extern "C" void AlertSquad_140E93FC0(NPC*, Entity*, Vector*, bool);
extern "C" void GetAlertRange_140E9A690(NPC*, Entity*, EnemyInfo*, float*);
extern "C" bool Remember_140F02880(Enemies*, Entity*, Vector*, float, int, bool);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
}

// @decomp va=0x140e94180 symbol=UpdateEnemyMemory_140E94180 status=cleaned name=UpdateEnemyMemory subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool UpdateEnemyMemory_140E94180(NPC* npc, Entity* enemy, Vector* pos, int reason, void* informer)
{
    EnterCriticalSection(npc->senses->lock);
    bool firsthand = !informer || informer == npc;
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(npc);
    float x = pos->x - npc->origin.x;
    float y = pos->y - npc->origin.y;
    float z = pos->z - npc->origin.z;
    float distance = y*y + x*x + z*z;

    if (g_Settings_165E4B850[npc->settings].alert)
        npc->lastAlert = gpGlobals_14D4EC368->curtime;
    else if (enemy)
    {
        EnemyInfo* info = npc->enemies->Find(enemy);
        float range = FLT_MAX;
        GetAlertRange_140E9A690(npc, enemy, info, &range);
        if (distance < range*range)
            npc->lastAlert = gpGlobals_14D4EC368->curtime;
    }
    if (reason == 6 && enemy)
    {
        Enemies* list = npc->enemies;
        EnemyInfo* info = list->Find(enemy, true);
        float lastSeen = info ? info->lastSeen : -FLT_MAX;
        if (lastSeen > gpGlobals_14D4EC368->curtime - 5.0f)
        {
            LeaveCriticalSection(npc->senses->lock);
            return false;
        }
    }

    bool added = Remember_140F02880(npc->enemies, enemy, pos, 0, reason, firsthand);
    if (!firsthand)
    {
        if (enemy && added && npc->state == 1)
        {
            npc->pendingState = 0;
            npc->desiredState = 1;
        }
    }
    else if (enemy && npc->squad && !(npc->memory & 0x2000))
    {
        float range;
        if (!enemy->methods->GetTargetType(enemy))
            range = npc->alertDist >= 0.0f ? npc->alertDist : g_Settings_165E4B850[npc->settings].alertDist;
        else
            range = npc->alertDistAlt >= 0.0f ? npc->alertDistAlt : g_Settings_165E4B850[npc->settings].alertDistAlt;
        if (npc->combatDist > 0 && npc->state == 3)
            range = npc->combatDist;
        if (distance < range*range)
        {
            if (!npc->alertPending)
            {
                float delay = g_AlertDelay_1427C2268->value;
                Globals* globals = gpGlobals_14D4EC368;
                npc->alertPending = true;
                npc->alertTime = delay + globals->curtime;
            }
            else if (gpGlobals_14D4EC368->curtime - npc->alertTime > -0.001)
                AlertSquad_140E93FC0(npc, enemy, pos, reason == 0);
        }
    }
    if (enemy && added)
    {
        EnemyInfo* info = npc->enemies->Find(enemy);
        if (info)
        {
            info->duration = g_Settings_165E4B850[npc->settings].duration;
            info->alerted = false;
        }
    }
    LeaveCriticalSection(npc->senses->lock);
    return added;
}
