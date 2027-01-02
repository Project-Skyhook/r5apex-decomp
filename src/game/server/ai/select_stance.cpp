#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct Globals { byte pad[16]; float curtime; };
struct Settings
{
    byte pad[0x1898];
    float radius;
    byte pad2[0x1960 - 0x189c];
    float standDist, crouchDist;
    byte pad3[0x1a4d - 0x1968];
    bool canCrouch;
    byte pad4[0x1e10 - 0x1a4e];
};
struct Surface { void* name; int props, flags; };
struct Trace
{
    byte pad[0x30];
    float fraction;
    byte pad2[12];
    Surface surface;
    int contents;
    byte pad3[0x180 - 0x54];
};
static_assert(sizeof(Trace) == 0x180, "Weapon LOS trace size");
struct Weapon;
struct Cover { byte pad[0xb90]; int type; };
struct Entry { Weapon* entity; unsigned serial; byte pad[36]; };
extern "C" Entry g_Entities_14241F1A8[];
struct Equipment
{
    byte pad[0x44];
    unsigned active;
    Weapon* GetWeapon()
    {
        unsigned h = active;
        if (h != ~0u)
        {
            Entry& slot = g_Entities_14241F1A8[u16(h)];
            if (slot.serial == (h >> 16))
                return slot.entity;
        }
        return nullptr;
    }
};
struct NPC
{
    struct Methods
    {
        void* pad[85];
        bool (*IsMoving)(NPC*);
        void* pad2[94 - 86];
        bool (*IsTitan)(NPC*);
        void* pad3[127 - 95];
        NPC* (*GetEnemy)(NPC*);
        void* pad4[331 - 128];
        Equipment* (*GetEquipment)(NPC*);
        void* pad5[456 - 332];
        bool (*TestShot)(NPC*, Vector*, Vector*, bool*);
    }* methods;
    byte pad[0x5a34 - 8];
    unsigned conditions[2];
    byte pad2[0x5b40 - 0x5a3c];
    int settings;
    byte pad3[0x5bfc - 0x5b44];
    unsigned capabilities;
    byte pad4[0x5cd0 - 0x5c00];
    void* enemies;
    unsigned memory;
    byte pad5[0x5f30 - 0x5cdc];
    Cover* shootingCover;
    byte pad6[0x63fd - 0x5f38];
    bool crouching;
    float standOverrideExpireTime;
    byte pad7[0x65fc - 0x6404];
    bool falling, grappled;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" bool AI_GetContactTime_140F031B0(void*, NPC*, float*);
extern "C" const Vector* GetPosition_140B38600(NPC*);
extern "C" void GetEnemyAimPoint_140EA1FD0(NPC*, NPC*, unsigned, Vector*);
extern "C" bool WeaponLOS_140FFF370(Weapon*, Vector*, Vector*, bool, bool, Trace*, Vector*);
extern "C" float LastSeenTime_140EA47B0(NPC*);
extern "C" bool CheckRadius_140E89F60(NPC*, Vector*, float);
}

// @decomp va=0x140ebc130 symbol=SelectStance_140EBC130 status=cleaned name=SelectStance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectStance_140EBC130(NPC* npc, int stance)
{
    if (!g_Settings_165E4B850[npc->settings].canCrouch)
        return 2;
    if (npc->grappled)
        return 2;
    if (npc->falling)
        return stance;
    if ((static_cast<byte>(npc->conditions[0] >> 26) & 1) || npc->standOverrideExpireTime > gpGlobals_14D4EC368->curtime)
        return 2;

    NPC* enemy = npc->methods->GetEnemy(npc);
    if (npc->capabilities & 0x2000000)
    {
        if (npc->shootingCover)
            return npc->shootingCover->type == 4 ? 1 : 2;
        float time;
        if (enemy && AI_GetContactTime_140F031B0(npc->enemies, enemy, &time) && gpGlobals_14D4EC368->curtime - time < 3)
            return 2;
    }

    int result;
    Vector origin = *GetPosition_140B38600(npc);
    Weapon* weapon = npc->methods->GetEquipment(npc)->GetWeapon();
    bool useRange = (npc->capabilities >> 23) & 1;
    if (enemy && weapon)
    {
        Vector aim;
        bool blocked;
        GetEnemyAimPoint_140EA1FD0(npc, enemy, 0, &aim);
        Vector delta;
        delta.x = aim.x - origin.x;
        delta.y = aim.y - origin.y;
        delta.z = aim.z - origin.z;
        float dist = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        Settings& settings = g_Settings_165E4B850[npc->settings];
        if (useRange && (dist < settings.standDist * settings.standDist || enemy->methods->IsTitan(enemy)))
            return 2;
        if (!npc->methods->IsMoving(npc))
        {
            if (static_cast<byte>(npc->conditions[1] >> 12) & 1)
            {
                const float* limit = &settings.crouchDist;
                if (!(*limit > settings.standDist)) limit = &settings.standDist;
                if (useRange)
                {
                    if (dist > *limit * *limit)
                    {
                        if (static_cast<byte>(npc->conditions[0] >> 14) & 1)
                            return 1;
                        Trace trace;
                        if (IndexOps::ThroughSimd(stance) == 2 && WeaponLOS_140FFF370(weapon, &origin, &aim, true, false, &trace, nullptr))
                            return IndexOps::ThroughCarry(stance) - 1;
                    }
                }
                else if (stance == 1)
                {
                    if (npc->methods->TestShot(npc, &origin, &aim, &blocked))
                    {
                        result = 2;
                        if (!blocked)
                            goto done;
                    }
                }
            }
            else if (npc->memory & 512)
            {
                npc->memory &= ~512u;
                return 1;
            }
            else if (npc->crouching && gpGlobals_14D4EC368->curtime - LastSeenTime_140EA47B0(npc) < 3 &&
                     CheckRadius_140E89F60(npc, &aim, PointerOps::ThroughSimd(g_Settings_165E4B850 + npc->settings)->radius))
            {
                if (npc->methods->TestShot(npc, &origin, &aim, &blocked))
                {
                    result = 2;
                    if (!blocked)
                        goto done;
                }
            }
        }
    }
    result = stance;
done:
    return result;
}
