// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>

static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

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
        void* slots[70];
        bool (*IsNPC)(Entity*);
        void* pad[93-71];
        bool (*IsPlayer)(Entity*);
        void* pad2[109-94];
        bool (*IsProjectile)(Entity*);
    }* methods;
    byte pad[0x234 - 8];
    unsigned flags;
};
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
extern "C" Entry g_Entities_14241F1A8[];

__forceinline Entity* Resolve(unsigned h, Entry* entries)
{
    if (h == ~0u)
        return nullptr;
    int index = static_cast<unsigned short>(h);
    unsigned serial = h >> 16;
    if (entries[index].serial != serial)
        return nullptr;
    return reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(ByteOffset(u64(entries)))))[index].entity;
}

struct DamageInfo
{
    byte pad[0x28];
    unsigned inflictor, attacker;
    byte pad2[8];
    float damage;
};
struct EnemyInfo
{
    byte pad[0x40];
    float lastDamage;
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
        if (enemy == reinterpret_cast<Entity*>(1))
            enemy = nullptr;
        byte index = Find_140F35900(&map, &enemy);
        if (fallback && index == 255)
        {
            enemy = nullptr;
            index = Find_140F35900(&map, &enemy);
        }
        return index == 255 ? nullptr : map.nodes[index].info;
    }
};
struct Senses { byte pad[0x538]; byte lock[40]; };
struct NPC
{
    struct Methods
    {
        void* pad[127];
        Entity* (*GetEnemy)(NPC*);
        void* pad2[162 - 128];
        bool (*Visible)(NPC*, Entity*, int, Entity**);
        void* pad3[308 - 163];
        bool (*InViewCone)(NPC*, Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x5a34 - 0x234];
    unsigned conditions;
    byte pad3[0x5a6c - 0x5a38];
    int state;
    byte pad4[0x5b40 - 0x5a70];
    int settings;
    Senses* senses;
    byte pad5[0x5cd0 - 0x5b50];
    Enemies* enemies;
    byte pad6[0x5d0c - 0x5cd8];
    float lastAlert;
};
struct Settings { byte pad[0x1922]; bool alert; byte pad2[0x1e10 - 0x1923]; };
struct Globals { byte pad[16]; float curtime; };
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" Vector* WorldSpaceCenter_140B38600(Entity*);
extern "C" __declspec(noalias) Vector* EstimatePosition_140E91540(Vector*, Entity*, Vector*);
extern "C" __declspec(noalias) void UpdateEnemyMemory_140E94180(NPC*, Entity*, Vector*, int, Entity*);
extern "C" __declspec(noalias) void Remember_140F02880(Enemies*, Entity*, Vector*, float, int, bool);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
}

// @decomp va=0x140e945e0 symbol=UpdateEnemyMemoryFromDamage_140E945E0 status=cleaned name=UpdateEnemyMemoryFromDamage subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateEnemyMemoryFromDamage_140E945E0(NPC* npc, DamageInfo* damage)
{
    Entity* attacker = Resolve(damage->attacker, g_Entities_14241F1A8);
    if (!attacker || !(attacker->flags & 0x2040))
        return;
    Enemies* enemies = npc->enemies;
    EnemyInfo* record = enemies->Find(attacker, true);
    if (record)
        record->lastDamage = gpGlobals_14D4EC368->curtime;
    if (npc->methods->InViewCone(npc, attacker) && npc->methods->Visible(npc, attacker, 0x84081, nullptr))
        return;
    Vector pos;
    Entity* inflictor = Resolve(damage->inflictor, reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(g_Entities_14241F1A8)))));
    if (inflictor)
    {
        pos.Copy(*WorldSpaceCenter_140B38600(inflictor));
        if (inflictor->methods->IsProjectile(inflictor))
        {
            Vector estimate;
            pos.Copy(*EstimatePosition_140E91540(&estimate, attacker, &pos));
        }
    }
    else
        pos.Copy(*WorldSpaceCenter_140B38600(attacker));

    int reason = static_cast<float>(fabs(static_cast<double>(damage->damage - 0.0f))) <= 0.001f ? 3 : 2;
    if (npc->methods->GetEnemy(npc) && !npc->enemies->Find(attacker) &&
        !(static_cast<byte>(npc->conditions >> 6) & 1) &&
        (attacker->methods->IsPlayer(attacker) || attacker->methods->IsNPC(attacker)))
    {
        UpdateEnemyMemory_140E94180(npc, npc->methods->GetEnemy(npc), &pos, reason, npc->methods->GetEnemy(npc));
    }
    else if (!npc->enemies->Find(attacker) && npc->state < 2)
    {
        EnterCriticalSection(npc->senses->lock);
        if (static_cast<byte>(npc->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(npc);
        if (g_Settings_165E4B850[npc->settings].alert)
            npc->lastAlert = gpGlobals_14D4EC368->curtime;
        Remember_140F02880(npc->enemies, nullptr, &pos, 0.0f, reason, true);
        LeaveCriticalSection(npc->senses->lock);
    }
    else
        UpdateEnemyMemory_140E94180(npc, attacker, &pos, reason, nullptr);
}
