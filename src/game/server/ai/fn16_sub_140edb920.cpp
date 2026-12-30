// @decomp-flags /fp:precise
// @decomp-ltcg
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

struct ConVarFloat
{
    u8 pad0[0x68];
    float flValue;
};

struct MemoryEntry
{
    u8 pad0[0x68];
    int m_nState;         // +0x68
};

struct EnemiesData
{
    u8 pad0[0x18];
    u8 m_dict[0x8];       // +0x18
    u8* m_pEntries;       // +0x20
};

struct SquadTimer
{
    u32 m_nSlot;
    float m_flExpire;
};

struct SquadData
{
    u8 pad0[0x50];
    int m_nMembers;       // +0x50
    u8 pad54[0xAC];
    SquadTimer m_timers[2]; // +0x100
};

struct CombatNPC
{
    void** vtable;
    u8 pad8[0x5A2C];
    u32 m_afFlags;        // +0x5A34
    u8 pad5A38[0x1C4];
    u8 m_bCaps;           // +0x5BFC
    u8 pad5BFD[0xD3];
    EnemiesData* m_pEnemies; // +0x5CD0
    u8 pad5CD8[0x28];
    float m_flLastEnemyTime; // +0x5D00
    u8 pad5D04[0xCC];
    SquadData* m_pSquad;  // +0x5DD0
};

extern "C" const Vector* sub_140B38600(void* ent);
extern "C" bool sub_140F031B0(EnemiesData* enemies, void* enemy, float* outTime);
extern "C" u8 sub_140F35900(void* dict, void** key);

extern "C" ConVarFloat* g_Global_1427C0D98;
extern "C" u8* g_Global_14D4EC368;

extern "C" DECOMP_NOINLINE void TimedSlotTable_Assign(SquadData* self, s32 id, f32 duration)
{
    float curtime = *(float*)(g_Global_14D4EC368 + 0x10);
    for (s32 i = 0; i < 2; ++i)
    {
        if (curtime > self->m_timers[i].m_flExpire)
        {
            self->m_timers[i].m_nSlot = (u32)id;
            self->m_timers[i].m_flExpire = duration + curtime;
            return;
        }
    }
}

extern "C" __declspec(dllexport) void Keep_140EDB920_Assign(SquadData* s, s32 id, f32 d)
{
    TimedSlotTable_Assign(s, id, d);
}

static inline bool HasSeenRecently(CombatNPC* self, void* enemy, float maxAge)
{
    float lastSeen;
    if (sub_140F031B0(self->m_pEnemies, enemy, &lastSeen))
    {
        float age = *(float*)(g_Global_14D4EC368 + 0x10) - lastSeen;
        return maxAge > age;
    }
    return false;
}

// @decomp va=0x140edb920 symbol=Func_140EDB920 status=cleaned name=sub_140edb920 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int Func_140EDB920(CombatNPC* self)
{
    if (!(self->m_bCaps & 8))
        return 0;

    typedef void* (*Slot127Fn)(CombatNPC*);
    void* enemy = ((Slot127Fn)self->vtable[127])(self);
    if (!enemy)
        return 0;

    if (HasSeenRecently(self, enemy, 3.0f))
    {
        EnemiesData* enemies = self->m_pEnemies;
        void* key = (enemy == (void*)1) ? nullptr : enemy;
        u8 idx = sub_140F35900(enemies->m_dict, &key);
        MemoryEntry* entry = nullptr;
        if (idx != 0xFF)
            entry = *(MemoryEntry**)(enemies->m_pEntries + idx * 24 + 0x10);
        if (entry->m_nState != 4)
            return 0;
        if (static_cast<u8>(self->m_afFlags >> 6) & 1)
        {
            float range = g_Global_1427C0D98->flValue;
            const Vector* enemyPos = sub_140B38600(enemy);
            const Vector* myPos = sub_140B38600(self);
            float dx = enemyPos->x - myPos->x;
            float dy = enemyPos->y - myPos->y;
            float dz = enemyPos->z - myPos->z;
            if (!(dy * dy + dx * dx + dz * dz > range * range))
                return 0;
        }
        return 0x60;
    }

    if (self->m_pSquad)
    {
        float curTime = *(float*)(g_Global_14D4EC368 + 0x10);
        for (s64 i = 0; i < 2; ++i)
        {
            if (self->m_pSquad->m_timers[i].m_flExpire > curTime && self->m_pSquad->m_timers[i].m_nSlot == 6)
                goto ret_zero;
        }
    }

    void* curEnemy = ((Slot127Fn)self->vtable[127])(self);
    float dt = *(float*)(g_Global_14D4EC368 + 0x10) - self->m_flLastEnemyTime;
    if (!(dt > 0.3f) || !self->m_pSquad || self->m_pSquad->m_nMembers <= 1)
        goto check_34;
    {
        float range = g_Global_1427C0D98->flValue;
        const Vector* enemyPos = sub_140B38600(curEnemy);
        const Vector* myPos = sub_140B38600(self);
        float dx = enemyPos->x - myPos->x;
        float dy = enemyPos->y - myPos->y;
        float dz = enemyPos->z - myPos->z;
        if (dy * dy + dx * dx + dz * dz > range * range)
        {
            TimedSlotTable_Assign(self->m_pSquad, 6, 15.0f);
            return 0x62;
        }
    }
check_34:
    if (static_cast<u8>(self->m_afFlags >> 20) & 1)
        return 0x34;
ret_zero:
    return 0;
}
